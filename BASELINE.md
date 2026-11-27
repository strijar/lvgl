# Lacon: базовая реализация, этап 1

Дата проверки: 2026-11-27. Это сокращённая конфигурация **оригинальной LVGL на C**, а не уже перенесённая на C++ библиотека. Объектная модель, публичный C API и алгоритмы графического конвейера сохранены.

## Происхождение и неизменяемый эталон

LVGL 9.5.0: `85aa60d18b3d5e5588d7b247abf90198f07c8a63`, `chore: release v9.5.0 (#9753)`. Полный hash хранится в [baseline/UPSTREAM_COMMIT](baseline/UPSTREAM_COMMIT). Эталон определяется этим Git object, не HEAD, именем ветки или текущими исходниками. История и лицензии сохранены; дополнительная копия LVGL внутри репозитория не создавалась.

Требования получены из Brass `42bafc864885eef05156ea8cdd1dc5c32efb338d`, с оговорками исследовательского снимка в REQUIREMENTS.md. Brass не изменялся. Новые сценарии и рисунок checker написаны для Playground.

Изменения этапа: `baseline/`, `playground/`, `docs/baseline/` и корневая документация. `src/`, исходные CMakeLists.txt/env_support, конфигурационный шаблон LVGL, лицензии не менялись. Физически подсистемы не удалялись.

## Конфигурация и зависимости

Один файл [lv_conf.h.in](baseline/lv_conf.h.in), стандартный `configure_file` CMake и существующий `LV_BUILD_CONF_PATH`. Исходная CMake-сборка LVGL подключается через `add_subdirectory`. Она по-прежнему проходит по всем исходникам: отключённые `#if` дают пустые object files. Это намеренное отключение функциональности, не сокращение физического дерева. CMake включает CXX/ASM по требованиям upstream, но активная библиотека остаётся C; minimal дополнительно слинкован обычным `cc` без libstdc++.

Сохранены Object, Label, Button, Dropdown, Slider, Bar, Switch, Spinbox, Textarea, Keyboard, Buttonmatrix, Table, Image. Замыкание зависимостей: Slider → Bar, Spinbox → Textarea → Label, Keyboard → Buttonmatrix; Dropdown создаёт Label/list-object. Default theme оставлена, её ветви отключённых виджетов закрыты штатными `#if`.

Сохранены events, states/parts/styles, scrolling, focus groups, Flex/Grid, timers, animation, async, primitives, draw tasks/layers, software renderer, bitmap font Montserrat 14, binary image decoder, PNG через встроенный LodePNG, snapshot. FreeType включается опционально. Все исходные SW pixel formats и style properties сохранены. 32-bit display, stride alignment 1, buffer alignment 4, один SW draw unit, `LV_OS_NONE`, UI в одном потоке. `malloc/string` — libc, форматирование строк — builtin LVGL, image/header cache capacities 0, gradient stops 5. Null/malloc asserts завершают приложение через abort: отказ памяти на этом этапе не превращён в новый контракт.

**Выявленная зависимость:** `LV_BIN_DECODER_RAM_LOAD=1` необходим для правильного stretch binary image в проверяемом сценарии. При построчной загрузке рисунок искажался. Включена существующая опция, алгоритм не правился; PNG и binary-снимки теперь сравниваются попиксельно в self-test. Цена — полный буфер декодированного binary image в RAM.

| Профиль | Драйверы и renderer | Внешние зависимости |
|---|---|---|
| sdl | SDL window/mouse/keyboard, SW scalar, DIRECT, один buffer, SDL acceleration выключена | libc, libm, SDL2; PNG встроен |
| fbdev | Linux fbdev, PARTIAL, буфер 60 строк, mmap; Cortex-A9 NEON blend | ARM hard-float libc/libm, framebuffer device |
| minimal | Нет SDL, fbdev, evdev и POSIX FS; SW scalar | C runtime/libm; нет desktop библиотек |

Minimal сохраняет PNG и image API для RAM-источников/пользовательского FS; это не готовый порт конкретного MCU. NEON выбирает исходный `LV_DRAW_SW_ASM_NEON`, не GPU renderer. ARM flags: `-mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard`.

### Отключено

- Animimg, Arc, Arclabel, Calendar, Canvas, Chart, Checkbox, Imagebutton, LED, Line-виджет, List, Lottie, Menu, Msgbox, Roller, Scale, Span, Spinner, Tabview, Tileview, Win, 3Dtexture. Графический примитив line сохранён.
- Simple/Mono themes; Observer, Gridnav; object property/name/ID reflection. Внутренний `LV_USE_OBJ_ID_BUILTIN=1` не активен, поскольку `LV_USE_OBJ_ID=0`.
- GPU/SDL draw engine, ThorVG, vector graphics, OpenGL/Vulkan, аппаратные draw engines и прочие платформенные драйверы.
- FreeType по умолчанию; libpng, JPEG, GIF, BMP, WebP, FFmpeg, SVG, Rlottie и другие необязательные codecs/fonts; bidi/Arabic shaping по штатным default settings. Из bitmap fonts включён Montserrat 14, остальные не добавлены.
- Sysmon/perf monitor, profiler, Monkey, XML, demos/examples, многопоточное рисование и OS adapters. Evdev пока отключён: ARM Playground демонстрирует вывод, устройства target-ввода не проверены.

Полный результат препроцессора, включая вложенные default macros, сохранён для каждого профиля в `docs/baseline/*/effective-lv.macros`; точные lv_conf.h и build options — рядом в manifest.json. Это точнее, чем считать каждый нулевой или единичный macro независимой функцией.

## Сборка и запуск

Из корня репозитория, CMake ≥ 3.20, Ninja, C/C++ compiler. Новая корневая система конфигурации не вводится.

```sh
cmake -S baseline -B build/sdl -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/sdl -j8
build/sdl/playground/lacon_playground
# Вариант размеров (сцены допускают scrolling на небольшом экране):
build/sdl/playground/lacon_playground --width 1024 --height 600
# Или при конфигурации: -DLACON_WIDTH=1024 -DLACON_HEIGHT=600
ctest --test-dir build/sdl --output-on-failure

cmake -S baseline -B build/minimal -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DLACON_PLATFORM=minimal
cmake --build build/minimal -j8
cc -I. -DLV_CONF_PATH='"build/minimal/lv_conf.h"' baseline/minimal_smoke.c \
  build/minimal/lvgl/lib/liblvgl.a -lm -o build/minimal/smoke
build/minimal/smoke
```

SDL2 development files и pkg-config нужны только SDL-профилю. `-DLACON_FREETYPE=ON` требует найденный CMake FreeType package; обязательной зависимости ядра нет. В минимальном профиле создаётся только библиотека.

ARMv7 с установленным GCC toolchain:

```sh
cmake -S baseline -B build/armv7 -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DLACON_PLATFORM=fbdev -DLACON_NEON=ON \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/baseline/toolchains/armv7.cmake" \
  -DLACON_CROSS_PREFIX=/path/to/bin/arm-linux-gnueabihf
cmake --build build/armv7 -j8
# На целевой плате, после установки бинарника и ресурсов:
/path/to/lacon_playground --fbdev /dev/fb0 --all --frames 300
```

Проверен Buildroot GCC 12.3.0, EABI5 hard-float, sysroot toolchain. Локальный prefix задаётся `-DLACON_CROSS_PREFIX`, не хранится в конфигурации проекта. Cross-build успешен, ELF проверен; исполнение на Zynq не проверено. В fbdev размеры задаёт kernel framebuffer, не `--width/height`; HDMI требует настроенного Linux framebuffer. Target-ввод пока не проверен.

Playground ищет `assets/checker.png` и `assets/checker.bin` рядом с исполняемым файлом, независимо от текущего каталога. CMake копирует оба ресурса в build/playground/assets. Для переноса достаточно скопировать бинарник и assets вместе. Альтернативы: `--assets DIR` (имеет приоритет) или переменная окружения `LACON_ASSET_DIR`. Linux `/proc/self/exe` нужен только для автоматического поиска; при явном пути не используется. Зависимости от исходного дерева во время запуска больше нет.

## Playground и проверки

Список сцен в верхнем Dropdown; `Esc` или закрытие SDL-окна завершает цикл. Интерактивно используются реальные ticks; `--frames N` включает фиксированные ticks по 20 ms без ожидания реального времени. `--all` перебирает десять сцен, `--scene 0..9` выбирает одну.

| № | Сценарий | Проверка |
|---|---|---|
| 0 | Все основные input widgets | SDL injected click, dropdown open/select, slider/bar/switch/spinbox, textarea/keyboard/matrix values |
| 1 | Shared styles, checked/disabled, indicator/knob | Снимок и значение slider |
| 2 | Flex и Grid | Снимок и относительные координаты grid cells |
| 3 | Events, timer, async, opacity animation | Callback counters, async ровно один раз, active animation |
| 4 | Динамическое создание/удаление | Delete из click, удаление parent+child, отмена async |
| 5 | Rect/line/text, PNG и binary | Decoder metadata и равенство RGB пикселей двух масштабированных image snapshots |
| 6 | Синтетический spectrum | Инвалидация и рисование линий; время refresh |
| 7 | Синтетический waterfall | RAM XRGB image, memmove строки, cache flush/drop, ненулевой output |
| 8 | Table draw descriptors | DRAW_TASK_ADDED меняет цвет текста по строкам; снимок |
| 9 | Layered opacity | Перекрывающиеся дети, opacity=128 всей группы, снимок |

Spectrum и Waterfall — код приложения, без Brass/GNU Radio/LiquidDSP/IIO. Waterfall намеренно прост: memmove, а не оптимизированный ring. Его нижняя полоса после 300 ticks ещё не заполнена: высота изображения 335 строк. Это ожидаемо.

Проверено:

- Release SDL CTest: PASS, все 10 сцен, 40 ticks/scene. Ввод проходит через SDL event queue и LVGL pointer driver.
- Дополнительный запуск self-test 1024×600: PASS.
- Release minimal: сборка и link/run маленького C-приложения с init/display/label/deinit, без SDL и libstdc++: PASS.
- ARMv7/NEON/fbdev: сборка библиотеки и Playground: PASS, hardware execution не проводилось.
- Debug `-fsanitize=address,undefined -fno-omit-frame-pointer`: self-test вместе с capture всех сцен, `ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1`: PASS. LeakSanitizer запускался вне sandbox, где ему разрешён ptrace. Без этого среда мешала самому анализатору, а не сообщала утечку приложения.
- После `lv_deinit`: allocator live=0, allocation failures=0, в том числе после snapshot.
- 10/10 PNG совпали байт-в-байт с внешней сборкой исходного commit. Одинаковый encoder без timestamps, поэтому равны и RGBA pixels. Подробности: [reference-comparison.json](docs/baseline/reference-comparison.json).

Upstream `lv_snapshot_take` оставляет SW radius-mask cache до обычного refresh; `lv_draw_sw_mask_deinit` сам его не освобождает. Playground после capture вызывает `lv_refr_now`, чтобы пройти штатный cleanup, в том числе перед последним deinit. Это изменение последовательности вызовов приложения, не исправление renderer.

## Воспроизведение измерений и сравнения

```sh
python3 baseline/measure.py build/sdl /tmp/lacon-results --run
python3 baseline/measure.py build/minimal /tmp/lacon-minimal-results
python3 baseline/measure.py build/armv7 /tmp/lacon-arm-results
# Отдельная проверка ресурсов под sanitizers:
cmake -S baseline -B build/asan -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug -DLACON_SANITIZE=ON
cmake --build build/asan -j8
SDL_VIDEODRIVER=dummy ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 \
  build/asan/playground/lacon_playground --self-test --frames 40 --output /tmp/lacon-asan
```

Скрипт не является benchmark framework: снимает size, manifest, CSV и PNG. `--run` разрешён только native SDL. В archive-sections.txt — сырой GNU size; размер `.a` включает symbol table, ELF headers и пустые objects отключённых компонентов, а не равен flash footprint приложения.

Эталон без дополнительной копии в репозитории:

```sh
mkdir -p /tmp/lacon-lvgl95
 git archive 85aa60d18b3d5e5588d7b247abf90198f07c8a63 | tar -x -C /tmp/lacon-lvgl95
cmake -S baseline -B build/reference -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DLACON_LVGL_SOURCE=/tmp/lacon-lvgl95
cmake --build build/reference -j8
python3 baseline/measure.py build/reference /tmp/lacon-reference --run
# PNG без метаданных времени: побайтовое равенство достаточно для этого стенда.
for n in 00 01 02 03 04 05 06 07 08 09; do
  cmp /tmp/lacon-results/scene-$n.png /tmp/lacon-reference/scene-$n.png || exit 1
done
```

Допустим внешний `git worktree --detach` на том же commit. Эталонная LVGL и меняющееся дерево Lacon собираются с одинаковыми config/fonts/assets/ticks; на следующем этапе, когда API изменится, тестовые данные сохраняются, а создание UI адаптируется отдельно.

## Первые измерения

Host: AMD Ryzen 7 3800X, Linux 5.15.0-139-generic, x86-64; GCC 9.4.0, CMake 4.2.2, SDL 2.0.10. Release `-O3 -DNDEBUG`, без LTO, один SW unit. У ARM GCC 12.3.0; сравнивать размеры разных ABI как выигрыш Lacon нельзя. Частота CPU/governor и фоновая нагрузка не фиксировались. Это начальные наблюдения, не статистический benchmark и не результаты ARM rendering.

| Профиль | Размер .a, bytes | GNU size text | data | bss |
|---|---:|---:|---:|---:|
| x86-64 | 2458970 | 997746 | 3552 | 22 |
| minimal | 2411374 | 983068 | 3512 | 13 |
| armv7 | 1918548 | 986718 | 1836 | 581 |

`text` GNU size включает read-only data. Все значения относятся к archive members до выбора линкером; `.bss` архива не является полным RAM процесса. [Размеры структур x86-64](docs/baseline/x86-64/structures.csv): Object/Button 72 bytes, Label 136, Dropdown 128, Slider 224, Bar 168, Switch 80, Spinbox 192, Textarea 168, Keyboard 128, Buttonmatrix/Table 112, Image 128. Это sizeof, **без** дочерних объектов, style/event arrays, текста и буферов. ARM sizeof и RAM пока не измерялись.

300 ticks/scene, 800×480, headless SDL dummy; сцены без изменений рисуются один раз. `render_mean_us` — интервал LVGL RENDER_START → RENDER_READY, **включая** выполнение draw tasks и синхронный SDL flush/copy, но без layout до RENDER_START. Это wall-clock, не чистое CPU время растеризации. `update_mean_us` — только генерация/перемещение synthetic data и invalidate; спектр вычисляет точки во время draw callback, поэтому его вычисления входят в render, не update. Ниже сырые результаты одного прогона:

| Сцена | Refresh count | Render mean, µs | Render max, µs | Update mean, µs | malloc / realloc / free за цикл |
|---|---:|---:|---:|---:|---|
| 0 | 1 | 2981.188 | 2981.188 | 0.022 | 365 / 0 / 365 |
| 1 | 1 | 1413.583 | 1413.583 | 0.022 | 73 / 0 / 73 |
| 2 | 1 | 1674.684 | 1674.684 | 0.022 | 164 / 0 / 164 |
| 3 | 300 | 1221.669 | 1428.094 | 0.896 | 35606 / 600 / 35608 |
| 4 | 30 | 1093.389 | 1285.324 | 0.797 | 998 / 510 / 1073 |
| 5 | 1 | 1516.034 | 1516.034 | 0.022 | 76 / 2 / 77 |
| 6 | 300 | 1295.917 | 1580.114 | 0.472 | 137690 / 0 / 137690 |
| 7 | 300 | 1023.015 | 1228.533 | 20.807 | 3016 / 0 / 3016 |
| 8 | 1 | 1421.874 | 1421.874 | 0.022 | 113 / 0 / 113 |
| 9 | 1 | 1532.744 | 1532.744 | 0.022 | 247 / 0 / 247 |

Allocator instrumentation находится только в Playground: GNU ld `--wrap=lv_malloc_core/lv_realloc_core/lv_free_core`, размеры через `malloc_usable_size`. Wrapper не меняет LVGL allocator. Считает память на этой границе; direct libc/SDL allocation, SDL display buffer, libc metadata и host PNG staging RGBA сюда не входят. Их часть отражает process max RSS. FreeType как внешняя библиотека потребовал бы отдельного учёта. Snapshot/PNG encoding выполняется после строки метрик: его allocations не входят в delta сцены, но влияют на последующий cumulative peak и max RSS. Создание сцены также происходит до начала delta; live на конец сцены включает её постоянные ресурсы. Это ещё не полный разбитый по фазам allocation trace.

Максимальный наблюдаемый cumulative LVGL usable heap: 3863064 bytes; process max RSS: 16924 KiB. Для waterfall live на конец сцены: 994000 bytes. Нельзя складывать heap и RSS: heap уже часть RSS. Итоговый live после deinit — 0.

Артефакты: [метрики](docs/baseline/x86-64/metrics.csv), [manifest](docs/baseline/x86-64/manifest.json), [снимки 0–9](docs/baseline/x86-64/scene-00.png), [minimal](docs/baseline/minimal/manifest.json), [ARM cross-build](docs/baseline/armv7/manifest.json). Снимки нормализуют неиспользуемый XRGB byte в alpha=255; RGB пиксели не меняются.

## Ограничения и дальнейшая работа

- Запуск Linux проверен с SDL dummy; настоящее desktop-окно, реальные mouse/keyboard и vsync не проверялись. Воспроизводимый SDL input test проверяет pointer click, не весь keyboard/IM/scroll набор.
- ARM/fbdev/NEON собраны, но не запускались. HDMI backend/stride/vsync, ABI установленной системы, права на fbdev и устройства ввода нужно проверить на плате. Host timing не является ARM timing.
- FreeType-профиль предусмотрен, но не собран: host development package отсутствует. Все текущие снимки используют bitmap Montserrat 14.
- Self-test — начальное покрытие. OOM injection, все nested event случаи, все pixel formats, state transitions, произвольные resolutions и совместная multithread-нагрузка не проверены. Тайминги не дают FPS реального дисплея; фиксированные ticks не ждут wall clock.
- Механизм подсчёта usable memory привязан к Linux libc и GNU ld; в ядро он не входит. Полный allocator trace, p95/p99, target RAM budgets — будущая отдельная работа.
- Попиксельная эквивалентность обязательна для сохранённых алгоритмов при равных входах. Для будущих виджетов, тем и событий необходима функциональная корректность. Текущие screenshots фиксируют C baseline, не замораживают весь будущий UI/API.

Этап 1 завершён. C++ объектная модель, генератор bindings, перенос виджетов и оптимизация renderer не начаты. Дальнейшая реализация требует отдельного задания.

## Передача работы между рабочими местами

Оперативное состояние — [STATUS.md](STATUS.md); правила — AGENTS.md. Проверенные версии: CMake 4.2.2 (минимум 3.20), Ninja 1.10.0, Python 3.8+ для вспомогательных скриптов, GCC 9.4.0 host / 12.3.0 ARM, SDL2 2.0.10. Python не нужен ядру. Для измерений также нужен GNU size; FreeType development package нужен только при включении опции.

Исторические измерения выше сохранены. В отчётах `docs/baseline` и новых manifests локальные пути заменены `${SOURCE}`, `${BUILD}`, `${OUTPUT}`, `${LVGL_SOURCE}`, `${CROSS_PREFIX}`; это обозначения происхождения, не CMake-конфигурации для загрузки. Hash lv_conf и изображения не изменены. Исторический размер executable относится к первоначальному стенду, до изменения поиска ресурсов.

Проверка переноса: чистая сборка SDL и minimal из отдельного checkout, запуск CTest и перенос только Playground+assets в другой каталог, сравнение всех десяти снимков с эталоном. Это проверка независимости от путей на том же Linux host; другой физический компьютер/дистрибутив ещё не проверен. Никакие существующие файлы /tmp не требуются: каталоги в командах выше создаются заново из Git.
