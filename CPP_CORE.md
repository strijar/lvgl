# Lacon: эксперимент с нативным C++ ядром

Этап 2 завершён, 2026-11-27. Подтверждена узкая граница Object → draw pipeline; итоговые результаты — в последнем разделе и docs/cpp-core/final/. Эксперимент подтверждает рабочую границу: нативное дерево C++ создаёт исходные draw descriptors/tasks/layers, а сохранённый C software renderer рисует их. Это ограниченное экспериментальное API, не перенос всех возможностей LVGL.

## Исходная точка

Локальный аннотированный тег `lacon-baseline-c` указывает на `9f5a681c9` — принятый переносимый C baseline. Исходный LVGL для сравнения алгоритмов: `85aa60d18b3d5e5588d7b247abf90198f07c8a63`. История, лицензии и авторские уведомления сохранены. Код Brass не изменялся и не переносился. Push не выполнялся.

Контрольная SDL-сборка C baseline до изменения и после адаптации проходит CTest. Оригинальный стенд воспроизводится через `git archive lacon-baseline-c` во внешнем каталоге; исходная LVGL — через commit из baseline/UPSTREAM_COMMIT. Дополнительной копии дерева LVGL в репозитории нет.

## Реализованные сущности

[lacon.h](cpp_core/lacon.h) содержит Object, Label, Button, Image, минимальные Display/Style/Event. Object имеет настоящий vptr C++, виртуальные draw/drawTaskAdded/event/covers и защищённый виртуальный деструктор. Label и Image хранят только собственные дополнительные данные. Button наследует от Object; обычный callback обрабатывает Click. Пользовательский Custom в playground.cpp наследуется непосредственно от Object и рисует прямоугольник и линию.

Внутри Object нет lv_obj_t, lv_obj_class_t, C-таблиц методов, вторых деревьев или преобразования адреса C++ объекта в lv_obj_t. В нативном executable отсутствуют символы исходного object/class dispatch. Проверка входит в compare.py. Исходные C object/widget/layout/display/indev/theme translation units исключены из экспериментальной сборки, а не просто оставлены параллельно работающими.

Компиляция: C++17, `-fno-exceptions -fno-rtti`. Собственных шаблонов, STL-контейнеров, std::function, умных указателей и RTTI нет. Callback — function pointer + context, один на объект. События минимальны: синхронный Click, без bubbling, focus, клавиатурной навигации, gesture capture и списков подписчиков. SDL обеспечивает окно, software texture upload и мышь; объекты рисует LVGL SW. Display не зависит от SDL.

## Дерево: сравнение и выбор

Проверка индексного доступа по исходникам:

- `src/core/lv_refr.c`: прямой `spec_attr->children[i]` в обходах clipping/слоёв, обратном поиске покрывающего объекта и рисовании следующих siblings.
- `src/layouts/flex/lv_flex.c:335,398,406,475,626,631`: индекс первого/текущего элемента строки, прямой доступ и изменение направления обхода.
- `src/layouts/grid/lv_grid.c:209,233,318,408`: перечисление детей и получение элемента по индексу.

Замена всех таких вызовов на линейный child(index) поверх списка могла бы сделать обход широкого контейнера квадратичным. Layout на этапе 2 отключён; анализ нужен для выбора представления, а не служит утверждением, что Flex/Grid уже перенесены.

Самостоятельный [tree_experiment.cpp](cpp_core/tree_experiment.cpp) создаёт два дерева по 1024 узла: с массивами и с пятью intrusive pointers. Одинаковые остальные поля и virtual destructor моделируют layout рабочего Object; вариантов в runtime одновременно нет. Измеряются реальные malloc_usable_size и realloc calls. Временные массивы указателей испытательной программы не входят в footprint дерева. Это Linux/glibc x86-64, без sanitizers.

| Форма | sizeof узла: массив / список | Heap usable: массив / список, bytes | realloc: массив / список | Шаги при запросе каждого child(index): массив / список |
|---|---:|---:|---:|---:|
| Звезда | 80 / 104 | 98408 / 106544 | 1023 / 0 | 1023 / 523776 |
| Бинарное дерево | 80 / 104 | 102528 / 106496 | 1023 / 0 | 1023 / 1534 |
| Цепочка | 80 / 104 | 114664 / 106496 | 1023 / 0 | 1023 / 1023 |

У обоих вариантов 1024 выделения узлов. Realloc(NULL) для первого ребёнка учитывается именно как realloc. Requested storage для массивов при создании: `1024×80 + 1023×8 = 90104` bytes; для списка `1024×104 = 106496`. Фактический usable heap зависит от округления allocator, особенно при одном ребёнке. Число шагов — проверенный счётчик обхода, не CPU benchmark.

| Операция | Массив | Intrusive список |
|---|---|---|
| Добавление | realloc; возможное перемещение O(n) | O(1), отдельного children storage нет |
| Удаление | поиск позиции и сдвиг O(n) | O(1) при известном узле |
| Z-order | сдвиг указателей O(n) | переподключение O(1) |
| Прямой/обратный обход | O(n), плотные указатели | O(n), pointer chasing |
| Child(index) | O(1) | O(n) |
| Адаптация refresh/layout | Сохраняет существующую индексную семантику | Требует переписать индексные обходы в cursors |

**Выбран массив.** Рабочий Object содержит parent, children и count; списка siblings в нём нет. Это сохраняет простой индексный доступ и меньше размер каждого leaf. Для глубокой цепочки список действительно дешевле по heap, что не скрывается. Массив увеличивается при attach, сдвигается при detach; при удалении последнего ребёнка освобождается, при иных удалениях не уменьшается. Пулы, резервирование и универсальные контейнеры не добавлены.

## Создание, владение, удаление

1. Статический create() вызывает обычный C++ new с class-specific non-throwing allocator, использующим lv_malloc. Возвращаемый nullptr проверяется.
2. Завершаются все constructors base → derived; родитель ещё не видит объект. Label до публикации копирует UTF-8 текст.
3. Защищённый finish(parent) проверяет Display/parent и выделяет массив детей. Только после успешного realloc публикует объект. При отказе create уничтожает неприкреплённый объект обычным delete; частичного attach нет.
4. Геометрия, style и callback задаются после create. Начальный прямоугольник пуст, поэтому объект не рисуется до frame(). Theme hooks пока отсутствуют. Дополнительной lifecycle framework нет.

Display владеет единственным экраном, родитель — детьми. Возвращаемые указатели borrowed. Копирование/перемещение живых объектов запрещено. Stack-owned children и прямой delete из прикладного кода запрещены; деструкторы Object и штатных виджетов защищены. Пользовательский наследник должен сохранять этот контракт и вызывать finish только из create после полного construction.

`destroy()` синхронно инвалидирует старую область, рекурсивно вызывает виртуальные деструкторы детей, отсоединяет себя и освобождает память. Повторный вызов через уже освобождённый pointer недопустим. Деструкторы не отправляют callbacks и не вызывают виртуальное рисование. Проверка Custom::~Custom подтверждает разрушение производной части при удалении родителя.

**Удаление во время callback/render запрещено:** destroy возвращает false, объект остаётся жив. Создание внутри callback тоже отвергается; повторный click/refresh при активном callback возвращает false. Необходимо повторить операцию после возвращения обработчика. Отложенная очередь удаления не реализована и не имитируется. Геометрия/текст могут меняться в click callback, но не во время draw. Мутации Style во время render также отвергаются. Уничтожение самого Display в callback/draw — нарушение контракта с безусловным abort, включая Release; это не допускается как способ продолжить работу с уничтоженным runtime.

Один UI-поток, один активный Display/runtime. Попытка создать второй Display даёт valid()==false. Display должен жить дольше объектов и всех их операций. Для полной реентерабельности и lifecycle-уведомлений потребуется отдельный этап.

## Стили и ресурсы

Style владеет исходным lv_style_t и использует lv_style_init/set_prop/get_prop/reset и исходные default values. Object хранит borrowed const Style*. Style должен жить дольше всех его применений; после изменения shared Style вызывается stylesChanged() на соответствующих объектах либо их общем предке. Автоматического registry подписчиков нет.

Поддержаны BG_COLOR/BG_OPA, BORDER_COLOR/WIDTH/OPA, RADIUS, TEXT_COLOR/FONT/OPA, OPA и OPA_LAYERED. Текстовые свойства наследуются от parent. Неподдерживаемый property возвращает false. Тип union value в set должен соответствовать property; помощники color/number/font упрощают обычные вызовы. Координаты и размер задаёт frame, а не полный style/layout resolver. Это сохранение C storage/default algorithms с минимальным разрешением shared/inherited значений; полный алгоритм selectors/state/local overrides не заявляется перенесённым.

Label владеет копией текста; text() сначала выделяет новую копию, потом заменяет старую. Image заимствует descriptor и RAM pixels; они должны жить до последнего refresh и удаления Image, не меняться во время draw. Рисование 1:1, без пользовательского API transforms/scale. Память: create — Object и возможный realloc children; Label дополнительно текст; Style setters могут выделять C property storage; renderer выделяет tasks/layers. Отказ выделения узла/attach проверен с rollback. Весь OOM внутри исходного renderer/styles не перепроектирован: его malloc asserts могут abort.

## Граница C++ → C

```text
Object / Label / Button / Image (нативные C++ объекты)
  → адаптированный refresh: dirty areas, cover, clipping, child traversal, layers
  → исходные lv_draw_* descriptors и draw tasks (base.obj = NULL)
  → исходный scheduler / software raster / blend / font / image decoders
  → draw buffer → SDL texture upload
```

[runtime.c](cpp_core/runtime.c) инициализирует только необходимое глобальное render/cache/fs state. Единственный сохранённый lv_display_t — внутренний record для C scheduler; его screen/object поля остаются NULL. Он не создаёт ни одного lv_obj_t и не дублирует C++ дерево. Четыре внутренние C query-функции дают текущий render display, width, height и color format. Это не публичный C API совместимости Lacon и не adapter framework.

Исходные алгоритмы dirty-region intersection/containment/overflow → full screen и экономичного объединения областей адаптированы из lv_inv_area/lv_refr_join_area. Из lv_refr_get_top_obj/lv_obj_redraw/lv_obj_refr перенесены обратный cover search, прямой child traversal, рисование следующих siblings, сохранение/восстановление clip/opacity, разделение simple layers на строки и выбор RGB/ARGB по покрытию. Ext draw size равен 0, overflow выключен; эти ветви достаточны для доступных свойств. При отсутствии покрывающего объекта рисуется фиксированная белая нижняя поверхность, без дополнительного UI-объекта. Условие завершения subdivision сохранено из LVGL; одно-строчные промежуточные области не исправлялись отдельным новым алгоритмом.

В трёх исходных файлах добавлены только условные границы для экспериментального профиля:

- `src/draw/lv_draw.c`: вместо старого lv_obj_send_event вызывается scoped native task hook под исходным task_running guard.
- `src/draw/lv_draw_mask.c`: отключена аналогичная связь mask task с C object event.
- `src/draw/lv_draw_label.c`: отключён доступ к флагу C-объекта; при отсутствии object context используется существующая ветвь вычисления размера текста.

Rasterization, blend, NEON, font raster, image decoders и task dispatch/dependencies не переписаны. В baseline без LACON_CPP_CORE работают исходные ветви. Новый API поддерживает узкий drawTaskAdded для задач из Object::draw; snapshot, transforms, rounded-child clipping, scrolling и layout не экспортируются. Скругление самой фигуры работает; clipping детей прямоугольный. Адаптация refresh ограничена этим подмножеством, а не объявлена полной заменой всего lv_refr.c.

Сохранённый lv_style.c содержит также unused transition initializer со ссылкой на animation path. Для узкой сборки используются function/data sections и `--gc-sections`: неиспользуемые animation/vsync entrypoints исключаются без фиктивных implementations. Link requirement передаётся через CMake target lacon. Это ограничение текущего выделения C renderer; legacy animation API в эксперименте не поддерживается.

## Состав экспериментальной сборки

Отключены все C-виджеты, темы, core object model, input, layouts, Linux drivers и original snapshot/refresh/display implementation. Dropdown/Slider/Bar/Switch/Spinbox/Textarea/Keyboard/Buttonmatrix/Table не перенесены. C baseline остаётся отдельным профилем, с его исходным Playground. В нативном профиле остаются C draw/stdlib/misc/font/decoder algorithms, bitmap Montserrat 14, binary/PNG decoder; FreeType и FS-драйверы пока выключены. Pixel formats не сокращены.

SDL — только зависимость экспериментального executable. `LACON_CPP_PLAYGROUND=OFF` собирает ядро без SDL. `LACON_NEON=ON` использует исходный ARMv7 NEON blend. Символы C runtime глобальны: C baseline и native эксперимент нужно сравнивать разными executables, не линковать обе библиотеки в один процесс.

## Новый API: пример

```cpp
lacon::Display display(800, 480);
if(!display.valid()) return 1;
lacon::Style background;
background.color(LV_STYLE_BG_COLOR, 0xffffff);
background.number(LV_STYLE_BG_OPA, 255);
auto *screen = lacon::Object::create(display);
if(!screen) return 1;
screen->frame(0, 0, 800, 480);
screen->style(&background);
auto *button = lacon::Button::create(display, screen);
if(!button) { screen->destroy(); return 1; }
button->frame(40, 30, 180, 60);
auto *label = lacon::Label::create(display, button, "Hello");
if(!label) { screen->destroy(); return 1; }
label->frame(10, 15, 160, 30);
display.refresh();
screen->destroy(); // before borrowed background goes out of scope
```

Координаты дочернего frame отсчитываются от внешней границы parent; C LVGL учитывает border/padding. В сравнительном C fixture смещение Label внутри Button скорректировано на border=2, чтобы абсолютные descriptor inputs совпали. Совместимость UI API/тем не требуется.

## Команды и проверки

CMake ≥ 3.20, C/C++ compiler, Ninja, SDL2 development files/pkg-config; Python 3.8+ и nm для comparison script. Проверены GCC 9.4.0, CMake 4.2.2, SDL2 2.0.10 на Linux x86-64.

```sh
cmake -S cpp_core -B build/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/cpp -j8
ctest --test-dir build/cpp --output-on-failure
build/cpp/lacon_cpp_playground
SDL_VIDEODRIVER=dummy build/cpp/lacon_cpp_playground --test --output build/cpp/images
build/cpp/tree_experiment

mkdir -p /tmp/lacon-reference
 git archive 85aa60d18b3d5e5588d7b247abf90198f07c8a63 | tar -x -C /tmp/lacon-reference
cmake -S cpp_core/reference -B build/cpp-reference -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DLACON_LVGL_SOURCE=/tmp/lacon-reference
cmake --build build/cpp-reference -j8
python3 cpp_core/compare.py build/cpp build/cpp-reference build/cpp-comparison

cmake -S cpp_core -B build/cpp-asan -G Ninja -DCMAKE_BUILD_TYPE=Debug -DLACON_SANITIZE=ON
cmake --build build/cpp-asan -j8
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 \
  ctest --test-dir build/cpp-asan --output-on-failure
SDL_VIDEODRIVER=dummy ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 \
  build/cpp-asan/lacon_cpp_playground --test --output build/cpp-asan/images
```

Исторический завершённый прогон до WIP: Release CTest 3/3 PASS (renderer without objects, tree alternatives, native UI); ASan/UBSan/LeakSanitizer PASS, включая capture. Для LSan нужен host без ptrace-ограничения sandbox. Проверены отказ Object allocation и realloc при attach без изменения дерева/утечки; виртуальный деструктор пользовательского ребёнка; запрет destroy в click/draw; запрет geometry/style mutation в draw; SDL mouse down/up → callback; move/resize/z-order/visibility/text; равенство incremental и full redraw. Не все варианты вложенных событий и OOM проверены.

Comparison: **3/3 PNG совпадают точно**, включая clipping, текст, RAM image, пользовательские primitives, RGB/ARGB group layer и динамические изменения. XRGB unused byte нормализован в alpha=255; RGB не изменяется. [Сырые результаты](docs/cpp-core/comparison.json), [изображения](docs/cpp-core/scene-0.png). Проверка symbol table подтверждает отсутствие исходного Object/class model.

ARM cross-build:

```sh
cmake -S cpp_core -B build/cpp-armv7 -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DLACON_CPP_PLAYGROUND=OFF -DLACON_NEON=ON \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/baseline/toolchains/armv7.cmake" \
  -DLACON_CROSS_PREFIX=/path/to/bin/arm-linux-gnueabihf
cmake --build build/cpp-armv7 -j8
```

GCC Buildroot 12.3.0: сборка C++ ядра и retained NEON C renderer PASS; ARM execution/HDMI и NEON pixel comparison не проводились. Видимое SDL-окно не проверено: Linux launch выполнен через dummy driver.

## Измерения и выводы

Исторический снимок до финальных уточнений WIP (GCC 9.4.0; не размеры текущего бинарника): сырые размеры/flags — [manifest.json](docs/cpp-core/manifest.json), дерево — [tree.csv](docs/cpp-core/tree.csv), timing/allocations — [native.log](docs/cpp-core/native.log) и [reference.log](docs/cpp-core/reference.log).

Host sizeof: Object=80, Label=88, Button=80, Image=88 bytes. Для сравнения исходный C baseline: lv_obj_t=72, lv_label_t=136, lv_button_t=72, lv_image_t=128. У C отдельно выделяется spec_attr; sizeof не показывает полный footprint. Нативный Object не обязан быть меньше каждого C base object.

Рабочая сцена: 9 объектов, 2 копии текста, 8 прикреплений; 944 usable heap bytes (853 requested bytes в ASan allocator), 11 malloc и 8 realloc. Shared styles и display buffer созданы до этого замера и не включены. Максимальный heap с capture около 3.86 MB; итоговый live=0. Счётчики оборачивают lv_malloc_core/realloc/free, SDL/libc allocations в них не входят. Tree alternatives отдельно измерены на 1024 узлах.

Время — среднее трёх разных изменённых кадров в каждом executable, без SDL upload и PNG encoding. Native refresh и исходный C refresh имеют разный верхний слой (в C также layout и default-theme initialization); samples мало, CPU frequency/load не фиксировались. Числа в логах — первые наблюдения, **не доказательство ускорения** и не ARM benchmark. Размеры `.a` включают inactive objects и отличаются feature closure/section flags; складывать native_objects и retained_c_renderer нужно для полного размера библиотеки, а не выдавать маленький liblacon.a за всё ядро. Для воспроизведения: `size build/cpp/liblacon.a build/cpp/lvgl/lib/liblvgl.a` и тот же GNU size для C reference.

Главная обнаруженная связь: выбор RGB/ARGB для промежуточного слоя влияет на округление. Эксперимент с always-ARGB давал отличия на 1 уровень канала. Исходный cover-based выбор восстановлен, эталоны после этого совпали. Это подтверждает необходимость сохранять алгоритмы refresh/layer formation, а не только pixel loops.

## Оставшиеся границы

Полная адаптация Flex/Grid, state selectors, local styles, темы, transforms, input groups, timers/animation, полный набор draw events, deferred destruction и Python не выполнена. Полный C++ lifecycle protocol из ARCHITECTURE.md остаётся предложением; эксперимент вместо него явно запрещает опасные моменты удаления. Корректность подтверждена перечисленными сценами, не всеми комбинациями LVGL. Измерения/изображения не замораживают будущий API.

Критерий узкой границы этапа 2 закрыт итоговыми проверками ниже. Это не полная реализация R24 для Table, всех masks/layers/форматов или lifecycle этапа 3. Следующее архитектурное задание — исследование генерации Python API до массового переноса виджетов; без отдельного задания не начинать.


## Историческая промежуточная сверка на другом рабочем месте

Исходная точка — `19bea0d5d`; hashes проверенных файлов и фактические результаты сохранены в [recheck/manifest.json](docs/cpp-core/recheck/manifest.json). Linux x86-64, GCC 12.3.0 (SUSE), glibc 2.38, CMake 3.28.3, Ninja 1.10.0, SDL2 2.28.5, Python 3.11.15. Системные `cc/c++` здесь указывают на GCC 7.5, `python3` — на 3.6.15, поэтому явно использованы `-DCMAKE_C_COMPILER=gcc-12 -DCMAKE_CXX_COMPILER=g++-12` и `python3.11`. Python 3.6 не поддерживает аргументы subprocess скрипта comparison; первый запуск с ним завершился TypeError до запуска сцен.

При чтении кода найдено противоречие контракту: `finish()` отвергает создание во время callback/render, но cleanup вызывал безусловный abort в базовом деструкторе. Guard теперь относится только к опубликованным (`attached_`) объектам. Неприкреплённый объект очищается обычной цепочкой деструкторов, не изменяя дерево. Новый `creation_rejection` сначала воспроизвёл abort, затем прошёл для Object/Label/Button/Image и пользовательского Probe в click и draw. Проверены parent/self destroy rejection, вложенные click/refresh, сохранность дерева, повторное создание после callback и нулевой остаток allocator. Новых аллокаций в библиотеку исправление не добавляет; rollback освобождает существующие временные allocations factory в том же UI-потоке.

| Проверка | Результат |
|---|---|
| Release SDL CTest | 4/4 PASS |
| Release без SDL (`LACON_CPP_PLAYGROUND=OFF`) | 3/3 PASS |
| Исходный C Playground CTest | 1/1 PASS |
| Native vs внешний исходный LVGL, Python 3.11 | 3/3 точных PNG, исходных object-model symbols нет |
| Native и ASan capture vs сохранённые PNG | Все SHA-256 совпали; эталоны не менялись |
| Ядро без SDL, ASan/UBSan/LSan | 3/3 PASS вне ptrace sandbox |
| SDL ASan/UBSan, `detect_leaks=0` | 4/4 PASS и capture PASS; это не LSan PASS |
| SDL ASan/UBSan/LSan, `detect_leaks=1` | 3/4; native_cpp FAIL: 2942 bytes / 34 allocations из SDL_Init |

Отдельная программа без Lacon воспроизвела ту же утечку. Полный stack unwinding показывает SDL_Init; динамически выгруженные frames обозначены unknown module. `LD_DEBUG=libs` показывает загрузку/выгрузку libdbus и libudev, но конкретный виновный модуль не доказан. Изменение `SDL_IM_MODULE=none` не устраняет сбой. Логи [SDL capture](docs/cpp-core/recheck/sdl-capture-lsan.log) и [SDL-only](docs/cpp-core/recheck/sdl-only-lsan.log) сохранены без локальных путей. Минимальное воспроизведение:

```c
#include <SDL.h>
int main(void) {
    if(SDL_Init(SDL_INIT_VIDEO) != 0) return 2;
    SDL_Quit();
    return 0;
}
```

Сохранить как `build/sdl_lifetime_probe.c`, собрать `gcc-12 -fsanitize=address,undefined -g build/sdl_lifetime_probe.c $(pkg-config --cflags --libs sdl2) -o build/sdl_lifetime_probe`; запустить `SDL_VIDEODRIVER=dummy ASAN_OPTIONS=detect_leaks=1:fast_unwind_on_malloc=0 build/sdl_lifetime_probe` вне ptrace. Это внешний blocker полного чистого LSan-прогона, не основание подавлять утечки в тестах проекта.

Новые [native](docs/cpp-core/recheck/native.log) и [reference](docs/cpp-core/recheck/reference.log) логи не заменяют исторические измерения: другая машина/toolchain. `sizeof` четырёх классов и весь tree.csv совпали; native scene usable heap теперь 960 bytes (ранее 944), ASan requested — 853. Числа вызовов остались 11 malloc / 8 realloc; live после deinit — 0. Config hash совпал с сохранённым; usable size зависит от allocator и истории размещения. Размеры архивов и суммы text/data/bss сохранены рядом с manifest; изменение размеров относительно GCC 9.4 не является измерением эффекта исправления. ARM и видимое окно в этой сессии не проверялись.


## Завершение этапа 2

Итоговый код проверен после `d1b4c784c`; точные SHA-256 исходников, toolchain, размеры и результаты — [final/manifest.json](docs/cpp-core/final/manifest.json). Предыдущие снимки сохранены отдельно. C++17 без RTTI/исключений; размер четырёх классов не изменился.

### Узкий task hook и ресурсный контракт

Защищённый virtual `Object::drawTaskAdded(lv_draw_task_t *)` вызывается синхронно из finalize для задач, созданных текущим `draw()`, до evaluate/dispatch. Runtime хранит только borrowed callback/context на время draw и очищает их до обхода детей. В descriptor `base.obj` остаётся NULL; C++ объект не превращается в lv_obj_t. Hook dispatch не выделяет память, работает в том же UI-потоке. Контекст не сохраняется в очереди и не увеличивает каждый Object.

Исходный `task_running` блокирует рекурсивный hook и dispatch во время добавления задач обработчиком. Task/descriptor/layer доступны только на время вызова; scalar поля можно менять. Замена ресурсов существующего descriptor должна сохранять его ownership flags и lifetime до завершения refresh. Для новой подписи с локальным текстом нужно `text_local=1`: исходный lv_draw_label копирует строку через контролируемый allocator, scheduler владеет копией и освобождает при cleanup task. Размер копии ограничен переданной длиной текста; в fixture буфер 32 bytes и строка 7 bytes с NUL. Отказ аллокации внутри retained renderer остаётся его malloc-assert политикой, не новым recoverable контрактом. Удаление объектов и изменение geometry/styles в hook запрещены тем же render guard.

Общий [draw_task_probe.cpp](cpp_core/draw_task_probe.cpp) собирается с native и внешним неизменённым LVGL. Фиксированная сцена рисует фон, исходный label и перекрывающий прямоугольник. Hook меняет цвет label, читает id1/id2/layer, добавляет подпись из stack buffer и затирает буфер после копирования. Проверяется, что обе label tasks ещё WAITING внутри callback, повторного hook нет, parent object остаётся жив. Link wrappers только в тесте наблюдают реальные вызовы SW fill/label; renderer не заменён.

[Trace](docs/cpp-core/final/task-native.log) совпадает с C reference: три hook-вызова, четыре исполнения в порядке фон → исходный label → добавленная подпись → перекрывающий fill. Вызов hook следующего fill может предшествовать исполнению ожидающей подписи — это штатная очередь, не немедленное рисование. Проверен конкретный пересекающийся сценарий с одним SW unit, не все сочетания planner dependencies.

### Итоговые проверки

- Release CTest 6/6; профиль без SDL 4/4.
- ASan/UBSan/LSan: 5/5 тестов без SDL_Init и capture всех трёх UI-сцен плюс task-hook сцены; live allocator после deinit — 0. Новый `--test --headless` выполняет те же UI/render проверки, но вызывает click напрямую; это не проверка SDL event queue или видимого окна.
- Обычный SDL dummy test: ASan/UBSan PASS с `detect_leaks=0`; полный LSan этой внешней ветви не объявляется PASS.
- [Comparison](docs/cpp-core/final/comparison.json): 3/3 UI и 1/1 task-hook сцены точно совпали с C reference в PNG **и raw RGBA**. Нормализован только unused XRGB byte в alpha=255, padding строк исключён, RGB не меняется. Размер raw проверяется. Sanitizer capture совпал с Release; три исторических PNG не изменены. Новая сцена сохранена в [PNG](docs/cpp-core/final/task-hook.png) и [raw RGBA 128×64](docs/cpp-core/final/task-hook.rgba).
- C baseline CTest 1/1 и [10/10 PNG](docs/cpp-core/final/baseline-comparison.json) против внешнего upstream на тех же 40 frames/scene; C object-event ветвь не регрессировала в этих сценах.
- ARMv7 Cortex-A9/NEON, GCC Linaro 11.3.1: ядро и probe executables без SDL собраны; на ARM не запускались. Реальное окно/HDMI/NEON pixels остаются вне подтверждённой области.

### Внешняя утечка SDL/libdbus

Сохранён [sdl_lifetime_probe.c](cpp_core/sdl_lifetime_probe.c), не связанный с Lacon. На SDL2 2.28.5 обычные SDL_Init/SDL_Quit воспроизводят 2942 bytes / 34 allocations. Вариант `--dbus-cleanup` удерживает libdbus через dlopen до явного dbus_shutdown и dlclose, после чего LSan PASS. Это локализует проблему завершения libdbus во внешнем SDL-пути; suppressed leaks и workaround в ядро/Playground не добавлены. Дефект внешнего teardown остаётся известным ограничением host, а не незавершённой задачей Object → renderer. Диагностический executable Linux-only, libdbus не становится зависимостью ядра.

```sh
# После сборки build/cpp-asan по командам выше; вне ptrace sandbox:
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 \
  ctest --test-dir build/cpp-asan -E '^native_cpp$' --output-on-failure
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 \
  build/cpp-asan/lacon_cpp_playground --test --headless --output build/cpp-asan/headless-images
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 \
  build/cpp-asan/draw_task_probe build/cpp-asan/task-images
# Первый диагностический запуск FAIL (внешняя утечка), второй PASS:
SDL_VIDEODRIVER=dummy ASAN_OPTIONS=detect_leaks=1 build/cpp-asan/sdl_lifetime_probe
SDL_VIDEODRIVER=dummy ASAN_OPTIONS=detect_leaks=1 build/cpp-asan/sdl_lifetime_probe --dbus-cleanup
```

Timing в новых логах по-прежнему только среднее трёх кадров, не статистический benchmark. RAM/CPU измерены тем же способом; строгий performance budget и аппаратные измерения относятся к последующим заданиям. Этап 2 завершён; автоматического перехода к этапу 3 или генератору нет.
