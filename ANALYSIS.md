# Исследование архитектуры LVGL 9.5.0

## 1. Исходная точка и смысл решений

Исследован текущий репозиторий, commit `85aa60d18b3d5e5588d7b247abf90198f07c8a63`, release 9.5.0. Он совпадает с checkout LVGL в brass_gui. Точный commit приложения и конфигурация приведены в [REQUIREMENTS.md](REQUIREMENTS.md). Ни исходники, ни сборка не изменялись. Здесь пути без уточнения относятся к LVGL.

**Факт** обозначает наблюдение в исходном коде. **Предложение** — будущую архитектуру. KEEP означает сохранить алгоритм и основной код, но не обещает буквально неизменные include/имена/allocator hooks. ADAPT — сохранить алгоритм, заменить связь с объектами/платформой. REWRITE — заменить архитектурный механизм. REMOVE — исключить из будущего профиля после замыкания зависимостей, не удалить сейчас.

## 2. Карта зависимостей

Стрелка означает «использует»; это не порядок линковки. Циклы существенны.

```mermaid
flowchart TD
    Widget[Виджеты] --> Object[Object: дерево и геометрия]
    Widget --> Style[Styles и selectors]
    Widget --> Event[Events]
    Object --> Event
    Event --> Object
    Object --> Display[Display и screens]
    Display --> Object
    Theme[Theme] --> Style
    Theme --> Widget
    Object --> Theme
    Style --> Object
    Style --> Layout[Flex / Grid]
    Layout --> Object
    Layout --> Style
    Input[Input и focus groups] --> Object
    Input --> Event
    Input --> Timer[Timers / tick]
    Display --> Timer
    Anim[Animations] --> Timer
    Style --> Anim
    Refresh[Refresh / invalidation] --> Object
    Refresh --> Style
    Refresh --> Display
    Refresh --> Draw[Descriptors / layers / tasks]
    Object --> Refresh
    Widget --> Draw
    Draw --> Event
    Draw --> Object
    Draw --> Display
    Draw --> SW[Software draw unit]
    SW --> Pixel[Raster / blend / NEON]
    SW --> Font[Fonts / glyphs]
    SW --> Image[Image decoder / cache]
    Image --> FS[FS adapters]
    Draw --> Memory[Allocator / lists / global / OSAL]
    Object --> Memory
    Timer --> Memory
    Display --> Driver[Flush driver]
```

### Подтверждение нетривиальных рёбер

| Ребро | Источник / причина |
|---|---|
| Object ↔ Display | `src/core/lv_obj_class.c:46`: parent=NULL добавляет screen в display; `src/display/lv_display.c` создаёт screens/layers, хранит active screen, refresh timer и draw buffers |
| Object → Theme → Widget types | `lv_obj_class_init_obj`, `src/themes/lv_theme.c:145`, `src/themes/default/lv_theme_default.c`: theme применяет стили по типам и учитывает наследуемость темы |
| Styles → Layout / Refresh / Layers | `src/core/lv_obj_style.c:247`: property flags вызывают layout dirty, ext draw size, layer type и invalidation; это не отдельный словарь значений |
| Layout → private Object | `src/layouts/grid/lv_grid.c`, `src/layouts/flex/lv_flex.c` включают lv_obj_private.h и обходят детей, геометрию и layout flags |
| Refresh → private Object / Display | `src/core/lv_refr.c`: coords, child array, ext_draw_size, layers, screen loading, dirty areas |
| Draw → Object / Event | `src/draw/lv_draw.c:134`: DRAW_TASK_ADDED по base_dsc->obj; `src/draw/lv_draw_label.c:238`: объектный флаг влияет на создание текстовых задач |
| Draw → Display | `src/draw/lv_draw.c:214`: текущий refreshing display и layer_head; `lv_draw_layer_alloc_buf` и cleanup освобождают связанные buffers |
| SW → Global / OSAL | `src/draw/sw/lv_draw_sw.c`: регистрация draw unit, worker state, global caches и dispatch |
| Deletion → Input / Group / Anim / Events | `src/core/lv_obj_tree.c:649`, `src/core/lv_obj.c:602`: reset active input, remove group, cancel animations/async, mark events deleted |
| Snapshot → Refresh / Draw | `src/draw/snapshot/lv_snapshot.c`: временный draw buffer/layer и рисование дерева; не независимый encoder изображений |

Include сам по себе не доказывает runtime-зависимость. Например, `lv_draw_sw_blend_to_rgb888.c` включает display/refr headers, но арифметические циклы работают с blend descriptors. Поэтому отделять чистые пиксельные ядра от их верхних обвязок нужно по обращениям, а не по имени каталога.

## 3. Объектная модель и жизненный цикл

### Подтверждённые факты

`src/core/lv_obj_private.h` хранит class_p, parent, spec_attr, styles, user_data, coords, flags/state и bitfields. Редкие атрибуты вынесены в отдельно выделяемую `lv_obj_spec_attr_t`: массив children, group, event list, scrolling, ext draw size и layer type. Это экономит часть размера пустого объекта ценой дополнительной аллокации. Размер экземпляра нельзя честно назвать без ABI и config: часть полей условная.

`src/core/lv_obj_class_private.h` содержит base_class, constructor_cb/destructor_cb/event_cb, instance_size, default geometry, editable/group defaults, theme_inheritable, а при USE_OBJ_PROPERTY — таблицы свойств. Виджеты в C встраивают базовую структуру первым полем и приводят указатель к расширенной структуре.

Последовательность `src/core/lv_obj_class.c`:

1. `lv_obj_class_create_obj` находит instance_size, делает zeroed allocation и задаёт class_p/parent.
2. Сразу присоединяет объект к children родителя либо screens дисплея; массивы расширяются realloc.
3. `lv_obj_class_init_obj` помечает layout, отключает style refresh, применяет тему **перед** вызовом цепочки конструкторов.
4. Конструирует базу, затем производные уровни; class_p временно меняется, чтобы эмулировать поведение типов при конструировании.
5. Возвращает refresh стилей, self size, default group, уведомляет родителя CHILD_CHANGED/CHILD_CREATED и инвалидирует объект.

`src/core/lv_obj_tree.c`, `obj_delete_core`: защита is_deleting → DELETE event → удаление event callbacks → рекурсивное удаление детей → сброс ссылок input → отмена pending async delete → цепочка деструкторов → удаление из parent/screens → free. `lv_obj_destruct` идёт от производного к базовому классу. Базовый деструктор (`src/core/lv_obj.c:602`) помечает активные события удалёнными, удаляет стили/анимации/группу и дополнительные атрибуты.

Обработка неуспешных выделений неоднородна: например, child array в create_obj увеличивается через прямое присваивание realloc без симметричного rollback всей операции. Проверки/assert нельзя автоматически принять за надёжную политику OOM.

### Решение

**REWRITE:** ручные описатели классов и вызовы конструкторов заменить C++ механизмами. **ADAPT:** tree ownership, ordering children, geometry, state/flags, invalidate и group integration. Не накладывать постоянную C++ оболочку поверх lv_obj_t: это оставит два жизненных цикла и не решит исходную задачу.

C++ меняет порядок виртуальной диспетчеризации при construction/destruction. Нельзя вызвать virtual applyTheme из Object constructor и ожидать метод конечного виджета. Нельзя отправить DELETE из базового C++ destructor и ожидать живые поля производного класса. Нужны отдельные строго ограниченные фазы публикации и удаления, описанные в ARCHITECTURE.md.

## 4. События

`src/core/lv_obj_event.c:46` создаёт event на стеке и помещает в связанную цепочку текущих событий (`src/misc/lv_event.c:67`). Это позволяет пометить внешние вложенные события deleted, если target уничтожен глубже по стеку.

Порядок `event_send_core`: preprocess callbacks → handler класса → обычные callbacks → разрешённый bubbling → разрешённый trickle. Class handler вызывает базовый через `lv_obj_event_base`; не все события автоматически bubble. Например, CHILD_CREATED/CHILD_DELETED имеют особое поведение, draw/lifecycle не распространяются как обычный click.

`src/misc/lv_event.c:110` защищает обход списка: descriptors удаляются с пометкой, очищаются после обхода, перед callback сохраняется header массива на случай удаления владельца. Фильтр, user_data и остановка распространения — отдельные семантики. Эти механизмы решают реальные reentrancy cases, не являются лишним C boilerplate.

**ADAPT:** алгоритм обхода callbacks и вложенных event frames; **REWRITE:** dispatch класса на virtual method. Простое `for(callback : callbacks)` без поддержки изменения списка неверно. Для первого Lacon не обязательно сохранять весь перечень LVGL events и trickle, но before/after ordering, cancellation и deleted target должны быть определены и протестированы. UI callback остаётся обычным function pointer плюс context.

## 5. Стили, properties, layout и темы

`src/misc/lv_style.c` реализует хранение style property/value, таблицу flags свойств и выделение памяти. `src/core/lv_obj_style.c` решает селекторы part/state, приоритет local/transition/shared styles, fallback, наследование от родителя, обновление geometry/extra draw/layers, анимацию переходов. Сгенерированные getter/setter в `lv_obj_style_gen.*` дают типизированный доступ поверх этой модели.

**ADAPT**, не тотальная переработка: Style может владеть существующим хранилищем через RAII; resolver остаётся близким к исходному. Замена style engine полями фиксированного большого struct способна увеличить каждый объект и потерять shared styles/parts. Выбор packed arrays, limits и capacity следует измерить; «всё constexpr» не заменяет динамические styles приложения.

Отдельный `src/core/lv_obj_property.c` — универсальный property API через таблицы класса и optional имена. Он отключён Brass, Python его не использует. **REMOVE** из начального состава. Это не повод удалить свойства стилей: механизмы разные. Генератор bindings работает на build time и не нуждается в runtime property reflection.

`lv_obj_update_layout` и dirty flags связывают размеры по content/percent, scrolling и style changes. Flex/Grid читают стили, перебирают children, рассчитывают размеры и позиции. **ADAPT:** сохранить вычислительные алгоритмы; заменить доступ к private fields/обходу на новый Object. Отдельная иерархия LayoutManager/ConstraintSolver не нужна.

Default theme завязана на типы стандартных виджетов. **ADAPT/сокращение:** сохранить необходимые default styles для эквивалентного baseline, затем давать виджету простую виртуальную точку применения стандартного набора стилей. Без dynamic_cast и без собственного общего RTTI. Simple/mono **REMOVE** из первой версии. Их включённые config flags не доказывают применение.

## 6. Invalidation и refresh

`src/core/lv_obj_pos.c` и `lv_obj_draw.c` вычисляют область объекта с extra draw size, transforms, scrolling и clipping. Старую и новую области нужно инвалидировать при перемещении/смене стиля. В `src/core/lv_refr.c:269` dirty area пересекается с экраном, отправляется display event, исключается вложенная область; переполнение списка превращает запрос в full-screen invalidation. Далее области объединяются, refresh обходит видимые объекты с учётом покрывающих областей и z-order.

`lv_obj_refr` напрямую обращается к coords/spec_attr/children, создаёт intermediate layers для opacity/transforms/rounded clipping, выдаёт draw events. Partial/direct/full — разные режимы работы буферов, а не взаимозаменяемые параметры производительности.

**ADAPT:** сохранить алгоритмы объединения, отсечения и обхода, переподключить дерево и Display. Это большой участок перехода; замена только widget create/delete оставит старую модель в центре render path. Отдельно тестировать invalidation старого положения, скрытие/удаление, scroll и layered opacity. В исходнике стоит assert против invalidation во время rendering: callbacks рисования не должны менять styles/дерево.

## 7. Графический конвейер и draw tasks

### Фактический путь

```text
изменение объекта → dirty region → display refresh timer
→ layout/обход дерева → draw events виджетов
→ draw descriptors → task + snapshot clip/area/opacity
→ DRAW_TASK_ADDED → evaluate draw units → dispatch
→ SW primitive raster → blend / NEON → draw buffer
→ flush display driver → flush_ready → освобождение task/layer ресурсов
```

`src/draw/lv_draw.c:100` выделяет task и descriptor одним блоком, сохраняет clip (текущий clip слоя впоследствии меняется), создаёт WAITING task и добавляет в список. `lv_draw_finalize_task_creation` устанавливает layer в base descriptor, вызывает object DRAW_TASK_ADDED, предотвращает рекурсивный dispatch через task_running, затем спрашивает evaluate callbacks. Выбор unit задаётся preference score/id.

Планировщик сохраняет порядок перекрывающихся задач. `get_first_available_task`, `lv_draw_get_next_available_task`, `is_independent` проверяют состояния/области; layer task остаётся BLOCKED до завершения дочернего слоя. Cleanup освобождает descriptor-specific resources, включая текст/изображения/слои. Даже при единственном SW unit эту структуру нельзя заменить немедленным draw без проверки callbacks и временных буферов.

`src/draw/lv_draw.h` / `lv_draw_private.h` содержат layer/task/unit, а `lv_draw_dsc_base_t` связывает descriptor с объектом. `lv_draw_label.c` учитывает SEND_DRAW_TASK_EVENTS; text_local/text_static определяют срок жизни текста. `lv_draw_image.c`, decoder и cache управляют ресурсами изображений независимо от пользовательского C++ владельца.

### Можно ли сохранить при новых C++ объектах?

**Вывод по исходникам: да, алгоритмическое ядро сохраняемо; неизменным весь pipeline оставить нельзя.** Реальная граница проходит ниже построения объектных descriptors и выше SW raster kernels, с несколькими явными переходами:

| Узел | Что заменить | Что сохранить |
|---|---|---|
| `lv_obj_init_draw_*_dsc` в `lv_obj_draw.c` | Чтение Object/Style и объектную ссылку | Правила заполнения descriptor, opacity, части |
| `lv_obj_refr` | Доступ к дереву и virtual draw | Clip/occlusion/layer алгоритмы |
| `lv_draw_finalize_task_creation` | Доставку события владельцу через ограниченный внутренний bridge | Guard reentrancy, evaluate/dispatch и порядок |
| `lv_draw_label.c` | Проверку object flag | Text measurement, glyph tasks, copy semantics |
| Display/current refreshing/global state | Ссылку на новый Display и storage | Очереди слоя, завершение flush, memory accounting |
| Snapshot | Привязку к Object traversal | Рисование в offscreen draw buffer |
| SW draw unit | Инициализацию/global/OSAL hooks | Primitive dispatch и исполнение |

Для сохранённых C-файлов возможны несколько внутренних `extern "C"` функций и opaque object pointer. Это узкая граница, не второй публичный C API LVGL, не универсальная система адаптеров. Нельзя reinterpret_cast нового polymorphic Object в lv_obj_t: расположение vptr/полей не совместимо.

Проверка границы должна начинаться с label/rect/image, затем layered opacity и Brass table hook. Именно table hook доказывает необходимость сохранения семантики task creation, а не только одинаковых пикселей простого прямоугольника.

## 8. Software renderer и NEON

`src/draw/sw/lv_draw_sw.c` регистрирует unit, оценивает task types и dispatch-ит SW исполнение; при OS и нескольких workers появляется threading. Части raster: fill, border, box shadow, line, arc, mask, triangle, image transform, glyph. Lower blend принимает области, указатели, strides, pixel formats, mask/opacity и смешивает в output.

**KEEP:** проверенные пиксельные циклы, маски, цветовая арифметика, математические функции. **ADAPT:** их global caches, allocator hooks, format config и init/deinit. Не нужен класс для каждой линии или пиксельного формата.

NEON здесь — ускоренные ветви SW blend/convert, а не отдельная объектная сцена или универсальный второй renderer:

- `src/draw/sw/blend/neon/lv_draw_sw_blend_neon_to_rgb565.*`;
- `src/draw/sw/blend/neon/lv_draw_sw_blend_neon_to_rgb888.*` (destination pixel size 3 или 4);
- `src/draw/convert/neon/lv_draw_buf_convert_neon.*`;
- переключение через `LV_USE_DRAW_SW_ASM == LV_DRAW_SW_ASM_NEON` и headers/hooks в blend.

Исходники используют arm_neon.h. В rgb888 реализации есть `#ifdef __aarch64__` вокруг отдельных операций (например L8 shuffle); наличие NEON не гарантирует одинаковый набор ускорений на ARMv7 и AArch64. Cortex-A9 требует ARMv7 toolchain и согласованных CPU/FPU/float-ABI flags. Config Brass выбирает NEON, но точные flags внешней toolchain не восстановлены.

Сохранить scalar fallback; на x86 не включать NEON-конфигурацию Brass без изменения профиля. Сравнивать scalar и NEON для масок, непрозрачности, границ вектора, odd width, невыровненных строк, clipping и alpha. Сохранение исходного кода ещё не доказывает отсутствие регрессии на новой границе.

## 9. Display и InputDevice

`src/display/lv_display_private.h` содержит больше, чем framebuffer: screen lists, active/previous screens, layers, refresh timer, render mode, invalidation, sync/flush state, events, offsets, buffers и theme. `src/display/lv_display.c` связывает их жизненные циклы. **ADAPT** в Display, не переносить целиком в универсальный platform service.

fbdev получает режим через ioctl, mmap-ит framebuffer, настраивает draw buffers/format/flush. Это подходящий исходный Linux-порт, но HDMI Sedna может потребовать DRM/KMS. SDL (`src/drivers/sdl`) подходит Playground; сохранить границу display flush + input read + tick. Не считать VSync и скорость копирования свойствами самого HDMI.

`src/indev/lv_indev.c`, `lv_indev_private.h` содержат read timer, display/group association и обработку pointer/keypad/encoder/button, active objects, focus, pressing/repeat/long press, scrolling. `src/core/lv_group.c` управляет фокусом и editing. **ADAPT:** новые Object/Event ссылки при сохранении проверенных state machines. При удалении объекта необходимо очистить input active/last references; один деструктор Object без этого неполон.

## 10. Память, таймеры, анимации, шрифты

| Подсистема | Факт | Решение |
|---|---|---|
| `src/stdlib/lv_mem.c`, clib backend | Обёртки malloc/realloc/free; monitor clib не измеряет полный heap | KEEP C wrappers; ADAPT учёт, ограничения и отказ |
| builtin TLSF | Отдельный существующий allocator для pool | KEEP как возможный MCU-профиль, не вводить новый allocator без задачи |
| `src/misc/lv_ll.c`, `lv_array.c`, cache | Реальные внутренние C-контейнеры с аллокациями | KEEP/ADAPT там, где нужны; запрет STL не повод писать универсальную замену |
| `src/misc/lv_timer.c:66` | Защита повторного handler, список, удаление/создание в callback перезапускает обход, tick arithmetic | KEEP алгоритм; ADAPT Timer lifetime/явное владение |
| `src/misc/lv_async.c` | Async — одноразовый timer с callback/context, есть cancel | ADAPT поверх Timer, без отдельного scheduler |
| `src/misc/lv_anim.c:123` | Start копирует descriptor в выделенный list node, есть ранний exec, callback может менять список | KEEP интерполяцию/планирование; ADAPT Animation и отмену target |
| `src/font`, `src/misc/lv_text.c` | Шрифтовый интерфейс, bitmap glyphs, UTF-8/измерение текста | KEEP алгоритмы и C representation |
| `src/libs/freetype` | Внешние font/cache resources; выбран bitmap mode | KEEP optional backend для Linux, ADAPT lifecycle |
| decoder/cache/FS/libpng | Источник RAM/file, cache handles, close/release | KEEP алгоритмы, ADAPT типы и владение |
| `src/core/lv_global.h`, `src/lv_init.c` | Общая точка состояния и init разных подсистем | ADAPT минимально; не создавать service container |

Непредсказуемые по простому sizeof расходы: spec_attr, child/style/event arrays, widget strings, table cells, tasks/descriptors, layers, image decodes, glyph cache, font backend, animation copies. Они должны попасть в измерения. Пользовательский Buffer может быть borrowed; render task обязан завершиться до его изменения/освобождения либо иметь явную копию.

## 11. Сводная стратегия

| Компонент | Необходимость | Стратегия и обоснование |
|---|---|---|
| Class descriptors / lv_obj_t object model | REQUIRED | REWRITE: native single inheritance/virtual lifecycle |
| Tree, geometry, state, scrolling | REQUIRED | ADAPT: сохранить поведение и ownership |
| Class event dispatch | REQUIRED | REWRITE; ordinary callback traversal ADAPT |
| Styles / selectors / transitions | REQUIRED+DEPENDENCY | ADAPT: тесная связь с layout и слоями |
| Object property reflection / names / IDs | OPTIONAL | REMOVE: не нужны ни Brass, ни header generator |
| Flex/Grid | REQUIRED | ADAPT проверенных алгоритмов |
| Default theme | DEPENDENCY | ADAPT минимального набора; не удалять до baseline |
| Simple/mono themes | OPTIONAL | REMOVE из первого профиля |
| Refresh/invalidation/layers | DEPENDENCY | ADAPT: private object/display связи |
| Draw task planning | DEPENDENCY и R24 | ADAPT границ, KEEP ordering/dependency алгоритмов |
| SW raster/blend/NEON/math | DEPENDENCY | KEEP с узкой адаптацией инфраструктуры |
| Display/Input/Group | REQUIRED | ADAPT state machines и ссылок |
| Timers/Animations | REQUIRED | ADAPT lifetime, KEEP временных алгоритмов |
| Fonts/decoder/FS/PNG | REQUIRED Linux-профиля | KEEP+ADAPT, внешние backend отключаемы |
| Требуемые стандартные виджеты + Bar/Buttonmatrix | REQUIRED+DEPENDENCY | ADAPT поведение в C++ классы |
| Спектр/waterfall/finder/hiding/bandinfo/xmeter | REQUIRED | ADAPT функциональные алгоритмы под новые классы; данные SDR вне ядра |
| Canvas/Chart/остальные виджеты | OPTIONAL | REMOVE после проверки dependency closure |
| Observer/Gridnav/XML/fragment/translation | OPTIONAL | REMOVE для первой версии |
| Неиспользуемые GPU, platform ports, codecs, demos | OPTIONAL | REMOVE из профиля после baseline; файлы сейчас сохранены |
| Python wrappers Brass | REQUIRED новая возможность | REWRITE как независимую генерацию, не ручной порт wrappers |

## 12. Что исходники не доказывают

Не получены численные показатели размера/скорости Lacon, размер C++ экземпляров, RAM на плате, устойчивость при OOM и реальный HDMI/VSync режим. Не доказана возможность отключить все defaults без изменения изображения. Не выполнен полный compiler-level call graph с внешним ARM sysroot; лексический инвентарь не объявляется таким графом.

Ключевые проверки следующего задания: прототип границы refresh/task с C++ объектом, callback deletion semantics, сохранение table draw hooks и layered opacity, closure минимальной конфигурации, baseline scalar/NEON. До этого окончательный публичный API не фиксируется.
