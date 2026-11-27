# Требования Lacon по исходникам brass_gui

## 1. Основание и воспроизводимость

Исследование от 2026-11-27. Источник — соседний `../brass_gui`, commit `42bafc864885eef05156ea8cdd1dc5c32efb338d` (2026-10-16, `DMR python files fixed`). Это актуальное найденное локальное дерево; актуальность относительно удалённого сервера не проверялась. Архив `brass_src.zip` и другие соседние проекты не принимались за текущие исходники.

LVGL в brass_gui и текущем репозитории: `85aa60d18b3d5e5588d7b247abf90198f07c8a63` (2026-02-18, release v9.5.0). Оба `lv_version.h` задают 9.5.0. В `.gitmodules:4` brass_gui осталась ветка `release/v8.4`; это не версия checkout. Подмодуль не имеет изменений отслеживаемых файлов.

Начальный git status Lacon чистый. В brass_gui до исследования изменены `buildroot/cmake.sh` (shebang sh → bash) и `buildroot/conf.sh` (путь BUILDROOT заменён абсолютным), не отслеживаются `brass_src.zip` и `dblclockfft/`. Изменения не внесены исследованием. Анализ CMake и конфигурации относится к рабочему дереву, не к восстановленной чистой сборке commit.

Обследованы все отслеживаемые текстовые файлы C/C++/Python, заголовки, include-фрагменты, CMake и shell: 418 файлов; лексический индекс содержит 1086 различных `lv_*`/`LV_*` символов и 716 Python-вызовов. Это **не** количество необходимых функций: сюда входят константы, определения, конфигурация и старые драйверы. Полные места, строки, условия препроцессора и SHA-256 файлов: [JSON](docs/lacon/brass-inventory.json); удобный [индекс](docs/lacon/brass-inventory.md).

Воспроизведение без изменения brass_gui:

```sh
python3 scripts/lacon_inventory.py ../brass_gui /tmp/brass-inventory.json
cc -E -dM -I ../brass_gui ../brass_gui/lvgl/src/lv_conf_internal.h
```

Снимок только `LV_*` макросов второй команды находится в [brass-config.macros](docs/lacon/brass-config.macros). Препроцессор учитывает константы из lv_conf_internal.h, поэтому не путает неопределённые имена LV_OS_* с нулём. Снимок получен без дополнительных `-D` конкретной внешней toolchain; это не восстановленный compile_commands.json целевого бинарника.

Метод: полный лексический обход, AST Python для вызовов, ручная проверка CMake, ветвлений, aliases и ключевых путей исполнения. Индекс удаляет C-комментарии, но сохраняет строки; C-директивы записываются без вычисления всех ветвей. Python AST включает обе стороны `if`. Транзитивные зависимости проверены в исходниках LVGL. Это статический функциональный аудит, не доказательство достижимости каждого вызова во всех внешних конфигурациях и не проверка исполнения на плате.

В ссылках вида `src/...:N` ниже пути относятся к brass_gui, если явно не указано LVGL. Ссылки остаются привязаны к зафиксированному дереву.

## 2. Классификация

- **REQUIRED** — подтверждённая функция приложения уровня Brass либо явное требование задания.
- **DEPENDENCY** — необходимая внутренняя опора REQUIRED; не обязательно отдельный публичный API.
- **OPTIONAL** — можно исключить из первой версии, при указанном ограничении сценариев.
- **UNKNOWN** — данных недостаточно; указан способ закрыть вопрос.

Стратегии KEEP / ADAPT / REWRITE / REMOVE относятся к будущей работе. REMOVE означает исключение из будущего состава, а не удаление файлов на этом этапе. Указанная стратегия относится к реализации LVGL, а для собственных виджетов — к архитектуре аналогичного функционального компонента Lacon, без обещания копирования Brass.

## 3. Виджеты и дерево

| ID | Функциональность | Класс / стратегия | Свидетельство и требуемое поведение |
|---|---|---|---|
| R01 | Object, экран, дети, координаты, видимость, z-order | REQUIRED / REWRITE | `src/main.c:159,166`, `src/dialog.c:123,141`, `src/python/python_lv_object.c`; `rootfs/usr/share/brass/python/brass.py:15`. Родительское удаление, изменение геометрии и стилей, invalidate, foreground |
| R02 | Label, UTF-8, форматирование, длинный текст | REQUIRED / ADAPT | `src/buttons.c:212`, `src/dialog.c:235`, `src/python/python_lv_label.c`; `msg.py`, `main_freqs.py`, `clock.py`. Копируемый/static текст, выравнивание и шрифты; штатный wrap — зависимость Label, явного выбора всех long modes нет |
| R03 | Button | REQUIRED / ADAPT | `src/python/python_lv_btn.c:22` вызывает alias `lv_btn_create`; `python/buttons.py` создаёт кнопки. Не путать с buttonmatrix |
| R04 | Dropdown и список вариантов | REQUIRED / ADAPT | `src/dialog.c:178`; выбор, options, выбранный индекс, стили списка/selected |
| R05 | Slider | REQUIRED / ADAPT | `src/dialog.c:196`, `src/dialog_settings.c:532,536`; range-mode и диапазон 0..9, knob/indicator, edited. Прикладные get/set значения яркости там закомментированы |
| R06 | Switch | REQUIRED / ADAPT | `src/dialog.c:213`; checked и переключение |
| R07 | Spinbox | REQUIRED / ADAPT | `src/dialog_audio_settings.c:194,219`; число, шаг, диапазон, редактирование цифр |
| R08 | Textarea и экранная Keyboard | REQUIRED / ADAPT | `src/textarea_window.c:111,127`; курсор, placeholder, ввод, ready/cancel, переключение фокуса |
| R09 | Table | REQUIRED / ADAPT | `src/dialog_ft8.c:1161`, `src/dialog_bluetooth.c:88`; строки/колонки, выделение, значения, cell user data, изменение рисования отдельных ячеек |
| R10 | Image | REQUIRED / ADAPT | `src/dialog_sstv.c:194,206,212,227`, `src/widgets/lv_waterfall.c:136`; RAM/file источники, contain, смещение и отсечение |
| D01 | Bar | DEPENDENCY / ADAPT | LVGL `src/widgets/slider/lv_slider.c:110`: Slider наследует Bar |
| D02 | Buttonmatrix | DEPENDENCY / ADAPT | LVGL `src/widgets/keyboard/lv_keyboard.c:19,93`: compile-time requirement и базовый класс |
| D03 | Label/Textarea внутри составных виджетов | DEPENDENCY / ADAPT | LVGL `src/widgets/spinbox/lv_spinbox.c:97`: Textarea — база; Textarea/Dropdown создают Label. Сам Label также REQUIRED |
| O01 | Canvas, Chart | OPTIONAL / REMOVE | В активных исходниках приложения вызовов нет. SWR рисуется draw primitives, SSTV и waterfall используют Image. Включение LV_USE_CANVAS/CHART не доказывает необходимость |
| O02 | Animimg, Arc, Arclabel, Calendar, Checkbox, Imagebutton, LED, Line-виджет, List, Menu, Msgbox, Roller, Scale, Span, Spinner, Tabview, Tileview, Win, прочие неиспользуемые виджеты | OPTIONAL / REMOVE | Нет подтверждённых вызовов активного приложения. Draw-line обязателен независимо от отсутствия Line-виджета. Бар сохраняется как D01, а не попадает в эту группу |

## 4. Собственные виджеты

Все семь файлов включены `src/widgets/CMakeLists.txt`. Каждый использует `lv_obj_class_create_obj` / `lv_obj_class_init_obj`, описатель класса и встроенную базовую структуру. Это прямое свидетельство необходимости удобного создания пользовательских виджетов.

| ID | Виджет | Класс / стратегия | Источник и семантика |
|---|---|---|---|
| R11 | Spectrum | REQUIRED / ADAPT | `src/widgets/lv_spectrum.c:50,244,271`; `python/main_spectrum.py`, `src/dsp.c:176,272`. Линии спектра/пиков, шкала и время удержания; буферы данных, собственная часть SPECTRUM_PEAK |
| R12 | Waterfall | REQUIRED / ADAPT | `src/widgets/lv_waterfall.c:105,129,221,313`; `python/main_waterfall.py`, `src/dsp.c:177,293`. Палитра 256 цветов, диапазон dB, горизонтальный сдвиг при перестройке, кольцевой буфер с двойной копией строк, пропуск первой смешанной строки после retune |
| R13 | Finder | REQUIRED / ADAPT | `src/widgets/lv_finder.c:52,174,228`; `rx_finder.py`, `tx_finder.py`, `tx_reflex.py`; полоса фильтра, курсоры, линии/прямоугольники |
| R14 | Hiding | REQUIRED / ADAPT | `src/widgets/lv_hiding.c:32,65,104,123`; `msg.py`, `msg_tiny.py`; timeout, fade, отмена таймера и анимации при удалении |
| R15 | Bandinfo | REQUIRED / ADAPT | `src/widgets/lv_bandinfo.c:18,40,97`; `python/bandinfo.py`. Наследует Hiding, рисует подписи диапазонов и маркеры. Данные диапазонов относятся к приложению |
| R16 | Xmeter | REQUIRED / ADAPT | `src/widgets/lv_xmeter.c:60,132,151`; `smeter.py`, `mic_meter.py`, `pwr_meter.py`. Несколько цветных частей, шкала, значения |
| O03 | Spectrum3D | OPTIONAL / ADAPT при включении | `src/widgets/lv_spectrum3d.c`, `python/main_spectrum3d.py`; в `python/brass.py:25` выбран `if True` с waterfall, 3D находится в else. Код собирается и binding экспортируется, но штатный экран его не создаёт. В Playground допустим поздний дополнительный сценарий |

Спектр дополнительно имеет filled/peak/hold/speed controls (`lv_spectrum.h`, `python/main_spectrum.py`); это собственный 2D draw path, не стандартный Chart.

Для waterfall объём пиксельной памяти — `2 × height × stride`, stride учитывает ширину и XRGB8888. Дублирование — осознанный обмен RAM на отсутствие вертикального memmove. Для 3D — примерно `size × depth + size + width × sizeof(lv_coord_t)` и палитра; это формула по исходнику, не измерение пиков памяти.

### Публичная поверхность и доступ к внутренним данным

Полный пофайловый перечень функций и типов сохранён в индексе; для интерпретации различать три уровня:

| Уровень | Подтверждённые места | Требование Lacon |
|---|---|---|
| Публичные операции | `lv_obj_*`, `lv_event_*`, `lv_group_*`, widget setters/getters, timer/animation/draw/image/font/indev APIs в индексе | Сохранить нужную семантику R01–R37, не имена и ABI |
| Private object/class | Все `src/widgets/lv_*.c` включают class/private headers непосредственно или через `lv_hiding_private.h`; Finder читает `obj->coords.x1/y1` в `lv_finder.c:174–175`; Bandinfo встраивает Hiding | Нативное наследование, доступная geometry и virtual поведение без зависимости пользовательского виджета от layout базового C struct |
| Структуры графических ресурсов | `lv_waterfall.c` читает draw_buf->header/data/data_size; `python_lv_grad.c` и waterfall работают со stops/stops_count; `dialog_ft8.c:780–830` меняет label descriptor/base fields | Явные buffer/gradient/descriptors contracts; эти структуры нельзя скрыть, не предложив эквивалентную операцию |
| Internal include для image cache | `src/dialog_sstv.c:23`, `src/widgets/lv_waterfall.c:16` включают `misc/cache/instance/lv_image_cache.h` | Доступная операция оповещения об изменении/освобождении изображения; внутренний путь header сохранять не требуется |

Частичная инвалидация также используется напрямую (`lv_finder.c:203`), переупорядочивание детей — `dialog_sstv.c:231`, измерение текста — `pannel.c:101`, `dialog_swrscan.c:168`, `lv_bandinfo.c:171`, `lv_xmeter.c:226`. Static label text (`pannel.c:111,163`) требует borrowed-string lifetime; нельзя автоматически заменить все строки одинаковой политикой копирования.

## 5. Стили, состояния, части, темы и layout

**R17 REQUIRED / ADAPT:** разделяемые `lv_style_t`, local styles, добавление/удаление/полный сброс стилей, наследование текстовых свойств, селекторы part | state. Источники: `src/styles.c:69`, `src/python/python_lv_style.c`, `src/python/python_lv_object.c:272`, `rootfs/usr/share/brass/python/style.py`, `layout.py`, `src/dialog.c:158`.

Набор явно используемых семейств свойств (полные setter/getter имена и позиции — в индексе):

| Свойства | Свидетельства |
|---|---|
| x/y, width/height, max_width/max_height, размеры в процентах/content | `python_lv_style.c` set_geom/set_max; `layout.py`; `src/dialog_sstv.c` |
| pad all/hor/ver/left/right/top/bottom/row/column | `python_lv_style.c` set_pad; `src/dialog_msg_cw.c:90`; `src/dialog_sstv.c:181,593` |
| bg color/opa/image_src/image_opa; gradient descriptor/color/dir/main_stop/grad_stop | `python_lv_style.c` set_bg; `style.py:85,125,174` |
| border color/opa/width, radius | `python_lv_style.c` set_border/set_radius; `src/dialog_sstv.c:118` |
| text color/font/align | `python_lv_style.c` set_text; `src/dialog_ft8.c:774` |
| line width/color/opa | `python_lv_style.c` set_line; `python_lv_object.c:337`; Spectrum/Finder |
| opa и opa_layered | `lv_hiding.c:95`; `src/pannel.c:44`, `src/dialog_ft8.c:1080`: прозрачность с промежуточным слоем |
| Grid descriptors/cells/align, Flex flow/align | `src/dialog.c:148,172`; `src/dialog_sstv.c:186,597` |

Setter, экспортированный binding, не всегда вызывается штатными Python-скриптами. Например, поддержка всех аргументов set_bg — доступная поверхность bindings; доказательство необходимости фона-файла и многостопного градиента дано конкретными вызовами style.py. Не следует сохранять все мыслимые style properties только потому, что существует универсальный style engine.

**R18 REQUIRED / ADAPT:** состояния DEFAULT, FOCUSED, EDITED, CHECKED, DISABLED; ANY используется как селектор. `src/dialog.c:158–161,223`, `src/dialog_audio_settings.c:131`, `src/dialog_msg_cw.c:79`. PRESSED также нужен как внутреннее поведение кнопок/ввода и default theme (DEPENDENCY), даже если явная установка в приложении не найдена.

**R19 REQUIRED / ADAPT:** MAIN, INDICATOR, KNOB, ITEMS, SELECTED, CURSOR, TEXTAREA_PLACEHOLDER и расширяемые custom parts. `lv_xmeter.h:27`, `lv_spectrum.h:32`, `dialog_ft8.c:64` вводят собственные части. Python `bandinfo.py:17` использует LV_PART_TICKS; сопоставление проверено: LV_PART_TICKS и LV_PART_CUSTOM_FIRST в `lv_const.py:7,9` равны 0x080000, как LV_PART_CUSTOM_FIRST в LVGL `src/core/lv_obj_style.h:69`; `lv_bandinfo.h:28` выбирает именно её. Списки констант lv_const.py сами по себе не означают использование.

**R20 REQUIRED / ADAPT:** Grid в диалогах (`src/dialog.c:49,148,172`) и Flex column/row-wrap в SSTV gallery (`src/dialog_sstv.c:186,597`). Нужны обновление layout перед чтением геометрии, scrolling, scroll-on-focus, группы и редактирование. **O04 OPTIONAL / REMOVE:** Gridnav — включён, но вызовов нет; это не то же самое, что Grid.

**D04 DEPENDENCY / ADAPT:** default theme применяется неявно: LVGL `src/display/lv_display.c:130` выбирает её при создании display, `src/core/lv_obj_class.c:110` применяет к создаваемому объекту. Приложение не устанавливает свою тему. Его remove_style_all не позволяет доказать, что defaults отсутствуют у всех внутренних детей составных виджетов. Для эквивалентного baseline сохранить defaults и transitions (80 ms, grow=1), затем заменять явно проверенным компактным набором. **O05 OPTIONAL / REMOVE:** simple и mono темы включены, но проигрывают default в цепочке `#if/#elif`; прямого выбора нет.

## 6. События, время и рисование

| ID | Функциональность | Класс / стратегия | Источники |
|---|---|---|---|
| R21 | Callbacks, user_data, custom event IDs | REQUIRED / ADAPT | `src/events.c:36`, `src/brass_msg.c:83`, `src/buttons.c:239`; register_id/send/add/remove callbacks; callback/context и payload |
| R22 | DELETE и безопасные вложенные callbacks | REQUIRED / REWRITE интеграции | `python_lv_object.c:38,186,202`: parent deletion инвалидирует Python wrapper; timer callback может удалить владельца. `brass_msg.c` откладывает очистку подписок при dispatch |
| R23 | KEY, PRESSED, RELEASED, VALUE_CHANGED, FOCUSED, READY, CANCEL, REFRESH | REQUIRED / ADAPT | `src/dialog.c`, `buttons.c`, `textarea_window.c:91`, `queue.c:44`; внутренние size/style/child/draw события — DEPENDENCY |
| R24 | DRAW_MAIN_END и DRAW_TASK_ADDED | REQUIRED / ADAPT | `src/dialog_swrscan.c:245`, пользовательские виджеты; `src/dialog_ft8.c:780,1182`: изменение label descriptor ячейки и добавление label tasks прямо из callback |
| R25 | Таймеры | REQUIRED / ADAPT | `src/dsp.c:176` спектр 20 Hz, waterfall/meters 10 Hz; `device_monitor.c:77` hotplug 100 ms; `python/clock.py:25` 1000 ms; reset, period, repeat=1, delete, userdata |
| R26 | Анимации | REQUIRED / ADAPT | `src/pannel.c:129`, `dialog_ft8.c:1192`, `widgets/lv_hiding.c:113`: duration=250 ms, values, exec/completed callbacks, отмена по target |
| R27 | Rect/line/label draw descriptors, clip, цвет и opacity | REQUIRED / KEEP алгоритмов, ADAPT интерфейса | `widgets/lv_finder.c:263`, `lv_spectrum.c:271`, `lv_bandinfo.c:144`, `src/dialog_swrscan.c:121`; не требуется универсальная scene graph |
| D05 | Слои, masks, SW complex, glyph raster/blend, draw queue | DEPENDENCY / KEEP+ADAPT | Непрозрачность группы R26, скругления R17, текст R02, task hook R24; конкретные связи описаны в ANALYSIS.md |

У R24 критичны `base.id1/id2` (строка/колонка), `base.layer`, `text_local`, копирование временного текста и запрет рекурсивной повторной обработки добавленных подписей (`UINT32_MAX` в `dialog_ft8.c:784,810`). Нельзя заменить draw-task event простым уведомлением после рисования.

**R37 REQUIRED / ADAPT:** отложенный вызов и его отмена: `src/keyboard.c:71,101` использует `lv_async_call_cancel` / `lv_async_call` для удаления отключившегося устройства вне read callback. LVGL `src/misc/lv_async.c` реализует это одноразовым таймером и копирует callback/context перед освобождением записи. Это не потоковая задача и не основание для task framework.

Прикладная `brass_msg` — не LVGL Observer. Очередь `src/queue.c` маршрутизирует custom events и проверяет `lv_obj_is_valid`; проверка адреса не является универсальной защитой от повторного использования памяти. Будущему приложению нужны отмена ожидающих сообщений при удалении и документированные сроки жизни payload. Встраивать шину SDR в Lacon не требуется.

## 7. Изображения, шрифты, память

| ID | Функциональность | Класс / стратегия | Источник и замечание |
|---|---|---|---|
| R28 | RAM images, draw buffers, stride, обновление пикселей | REQUIRED / ADAPT | Waterfall XRGB8888; SSTV RGB888 (`dialog_sstv.c:197,452`), invalidate, cache_drop, cache_flush |
| R29 | Файловые `.bin`, PNG, POSIX FS | REQUIRED / ADAPT | `style.py:125,146,172,264`; `dialog_sstv.c:212,277`; FS letter A. PNG decode в LVGL, сохранение PNG в приложении — разные задачи |
| R30 | FreeType bitmap fonts, UTF-8, glyph metrics | REQUIRED для Brass-профиля / KEEP+ADAPT | `python_lv.c:30`, `style.py:6–25`: JetBrainsMono-*Awesome.ttf, размеры 15–50. Шрифты с символами и кириллицей; библиотека не должна зависеть от конкретного файла шрифта |
| D06 | Встроенный bitmap font backend, fallback/default font | DEPENDENCY / KEEP | `LV_FONT_DEFAULT`, Montserrat 14 и default theme. MCU-профиль может пользоваться только встроенными шрифтами, без FreeType |
| R31 | Snapshot | REQUIRED / ADAPT | `src/screenshot.c:100–105`: снимок 800×480 ARGB8888; запись PNG в отдельном pthread. Новый API может отличаться от deprecated take_to_buf |
| R32 | Явный allocator и контролируемые буферы | REQUIRED / ADAPT | `lv_waterfall.c:129`, `lv_spectrum3d.c:115`, `python_lv_object.c:239`; нужны отказ аллокации, управление кешами и освобождение при delete |
| O06 | BMP, JPEG/GIF/SVG/Lottie, vector graphics, complex radial/conical gradients | OPTIONAL / REMOVE | BMP включён, но найденные файловые пути — `.bin` и PNG; других подтверждённых сценариев нет. Обычные многостопные градиенты REQUIRED |
| O07 | Object property reflection, IDs/names, Observer, XML, translation, fragment | OPTIONAL / REMOVE | Property API отключён; включённый Observer не вызывается; Python здесь использует методы, не reflection |

Заголовки всех восьми `.bin` ресурсов проверены напрямую по формату `lv_image_header_t`: magic=0x19, cf=0x10 (ARGB8888), flags=0, длина равна 12 + height × stride. Имена/размеры: buttons 800×79, dialog 800×384, dialog_no_buttons 800×432, middle 800×82, msg 616×89, msg_tiny 430×100, pannel 800×210, top 800×79. SHA-256 и header fields записаны в `assets` JSON. Для них нужен binary image decoder; RLE/LZ4 не нужны (flags=0, конфигурация отключает их). Это дополнительное доказательство ARGB8888 наряду со слоями и snapshot.

Память исходной конфигурации не ограничена 64 KiB: `LV_USE_STDLIB_MALLOC=LV_STDLIB_CLIB`, ветвь `LV_MEM_SIZE` не активна. LVGL monitor в clib backend не даёт полноценной статистики heap. Встречаются и прямые malloc/free, strdup, PyMem, аллокации FreeType/PNG; одних счётчиков lv_malloc недостаточно для приложения. Цель предсказуемой памяти Lacon требует отдельной спецификации лимитов и политики отказа.

## 8. Дисплей, ввод и потоки

**R33 REQUIRED / ADAPT:** `src/main.c:104` создаёт `lv_linux_fbdev`, открывает `/dev/fb0`, использует refresh timer с периодом 15 ms. Конфигурация — partial, mmap, buffer count 0, size 60. В `lv_linux_fbdev_set_file` count=0 всё равно даёт один выделенный основной буфер; второй выделяется только при count=2. Size=60 в PARTIAL — число строк: размер = hor_res × bytes_per_pixel × 60 (192000 байт при 800 px и 32 bpp), не процент экрана. Размер, pixel format, stride и размеры fb берутся из ioctl; встречающиеся 800×480 в приложении не доказывают HDMI mode целевой Sedna.

**R34 REQUIRED / ADAPT:** keypad и encoder, группы фокуса, editing, long press, hotplug. `src/keyboard.c:192,210,250` создаёт indev и group; `encoder.c:57` использует ENCODER; `rotary.c:68` и `keypad.c:177` — KEYPAD. Linux input events читаются собственным кодом приложения; `lv_drivers/indev/xkb.c` входит в сборку для раскладок. Встроенный LVGL evdev включён, но вызовов его create нет: **O08 OPTIONAL / REMOVE** для текущего Brass-профиля. Pointer/mouse нужен Playground по заданию; touch конкретного Sedna — **UNKNOWN**.

**R35 REQUIRED / ADAPT:** однопоточное исполнение LVGL с внешней сериализацией. `LV_USE_OS=NONE`, один SW draw unit; `main.c:168–187` вызывает timer_handler и queue_work под brass_lv_lock, рабочие потоки DSP используют собственные mutex (`dsp.c:254–349`), некоторые пути DMR берут UI mutex. Это не доказательство отсутствия гонок во всём приложении. Lacon не должна воспроизводить возможные ошибки внешней синхронизации.

В fbdev `src/drivers/display/fb/lv_linux_fbdev.c:106` ставится tick callback; `main.c:177` дополнительно вызывает tick_inc. LVGL `src/tick/lv_tick.c` отдаёт приоритет callback. Для нового порта выбрать один источник монотонного времени, не переносить двойную настройку механически.

## 9. Python и косвенное использование

**R36 REQUIRED / REWRITE вне ядра:** автоматические bindings — явное требование Lacon. Нынешний Brass использует CPython 3.11 и ручной extension (`src/python/CMakeLists.txt`, `src/CMakeLists.txt`, `python.c:18–36`), не MicroPython, не SWIG и не генератор LVGL.

Цепочка: main → python_init → импорт `brass` → импорты style/layout и классов → python_main_screen_get → `brass.main()` → MainScreen → `lv` extension → LVGL. Поэтому обращения `self.add_style`, `self.timer_create`, `lv.style`, `lv.load_font`, `trx.connect_*` надо учитывать даже без имени lv_ в Python. `python_lv*.c` связывает методы, tp_base и native pointers, `python_trx.c` подключает виджеты к DSP; последнее относится к приложению.

Экспортированы obj, style, grad, hiding, label, btn, spectrum, spectrum3d, waterfall, finder, bandinfo, xmeter. Python наследует эти типы для композиции UI; это **не доказательство требования переопределять C++ виртуальные draw-методы из Python**. Для первого генератора достаточно конструкторов, методов и callbacks, без directors.

Существующие wrappers выявляют необходимые контракты: уведомление DELETE обнуляет native pointer; timer callback удерживает callable на время вызова; add_style удерживает Python-ссылку; font экспортируется как адрес в integer; строковый image path копируется через strdup. Эти конкретные приёмы не предлагаются как новый API. В частности, освобождение styles/fonts/строк и удерживаемых ссылок требует отдельного аудита: наличие рабочего скрипта не доказывает правильное владение.

### Неактивный код, макросы и aliases

- `src/render/` содержит старые `lv_draw_ctx_t`, `lv_disp_drv_t`, `_lv_area_intersect`, `lv_mem_buf_get`, но в `src/CMakeLists.txt` нет add_subdirectory(render). Это исторический код, OPTIONAL / REMOVE из будущего состава, а не требование поддерживать LVGL 8.
- Старые файлы `lv_drivers` не включены целиком: явно подключён xkb.c. Их условные LV_USE_* не определяют текущий backend.
- `src/cw.c:139` содержит `#if 0`; `dialog_ft8.c:743` — условие MAX_TABLE_MSG; отсутствие определения в просмотренных файлах не разрешает игнорировать возможный внешний `-D`. Ограничение длины таблицы — UNKNOWN для фактической сборки, не новая графическая подсистема.
- Python `brass.py` содержит отключённую ветвь Spectrum3D; `top.py` — константные True/False для meters. Импорт или сборка не равны созданию объекта.
- MY_CLASS, собственные parts и PYTHON_LV_REQUIRE_OBJ рассмотрены по определениям. Современные API скрываются за `lv_btn_create`, `lv_scr_load`, `lv_timer_del`, `lv_anim_set_time`, `lv_img_dsc_t`: LVGL `src/lv_api_map_v8.h` и `src/lv_api_map_v9_1.h`. Имена aliases сохранены в индексе как свидетельства, совместимость с ними Lacon не нужна.

## 10. Существенные параметры lv_conf.h

Полный снимок — в приложении; таблица отделяет настройки от требования.

| Параметр | Значение | Интерпретация |
|---|---|---|
| COLOR_DEPTH | 32 | Brass-профиль; отдельно нужны RGB888 images, ARGB8888 snapshot/layers и alpha glyphs |
| STDLIB_MALLOC / STRING / SPRINTF | CLIB / CLIB / BUILTIN | Не активирует 64 KiB pool; C wrappers можно сохранить |
| USE_OS / SW_DRAW_UNIT_CNT | NONE / 1 | Один renderer; pthread есть в приложении, не внутри LVGL OSAL |
| DEF_REFR_PERIOD / DPI_DEF | 30 ms / 130 | Display timer в main переопределён на 15 ms |
| DRAW_BUF_STRIDE_ALIGN / ALIGN | 1 / 4 | Выравнивание существенно для SIMD, но не означает 16-byte stride |
| USE_DRAW_SW / SW_COMPLEX / SW_ASM | 1 / 1 / NEON | Сохранять scalar fallback для Linux PC и MCU |
| SW_SUPPORT_* | все перечисленные в конфигурации = 1 | Не доказательство необходимости каждого pixel format; сокращать после замыкания зависимостей |
| DRAW_LAYER_SIMPLE_BUF_SIZE / MAX_MEMORY | 24 KiB / 0 | 0 означает отсутствие лимита, не нулевую память |
| CACHE_DEF_SIZE / IMAGE_HEADER_CACHE_DEF_CNT | 0 / 0 | Кеши изображений отключены по размеру, но интерфейс drop и decoder lifecycle остаются |
| SW_SHADOW_CACHE_SIZE / SW_CIRCLE_CACHE_SIZE | 0 / 4 | Внутренняя память complex renderer |
| GRADIENT_MAX_STOPS | 5 | Подтверждено waterfall_grad; библиотека не обязана иметь произвольное число stops |
| OBJ_STYLE_CACHE / USE_OBJ_ID / USE_OBJ_NAME / USE_OBJ_PROPERTY | 0 / 0 / 0 / 0 | property_name=1 не включает отключённый property API |
| USE_THEME_DEFAULT / SIMPLE / MONO | 1 / 1 / 1 | Автоматически выбирается default; остальные не используются |
| THEME_DEFAULT_GROW / TRANSITION_TIME | 1 / 80 ms | Косвенные style/animation dependencies |
| USE_FLEX / USE_GRID / USE_GRIDNAV | 1 / 1 / 1 | Первые два подтверждены, Gridnav нет |
| USE_FREETYPE / CACHE_FT_GLYPH_CNT / USE_LVGL_PORT | 1 / 256 / 0 | Внешний backend; его память не вся проходит через allocator LVGL |
| FONT_MONTSERRAT_14 / FONT_DEFAULT / TXT_ENC | 1 / Montserrat14 / UTF-8 | Default и bitmap fallback |
| USE_FS_POSIX / LETTER / CACHE_SIZE | 1 / A / 0 | Подтверждён путями изображений |
| USE_LIBPNG / USE_BMP / USE_SNAPSHOT | 1 / 1 / 1 | PNG и snapshot подтверждены, BMP нет |
| USE_OBSERVER | 1 | Нет использования subject/observer в приложении |
| USE_LINUX_FBDEV / RENDER_MODE / BUFFER_COUNT / BUFFER_SIZE / MMAP | 1 / PARTIAL / 0 / 60 / 1 | Активный порт; HDMI-порт Sedna ещё неизвестен |
| USE_EVDEV / USE_SDL / USE_LINUX_DRM | 1 / 0 / 0 | EVDEV не вызывается; SDL — новое требование Playground; DRM пока UNKNOWN для Sedna |
| USE_LOG / LOG_LEVEL; ASSERT_NULL / MALLOC | 1 / WARN; 1 / 1 | Диагностика; assert не заменяет контракт отказа аллокации |
| USE_EXT_DATA / USE_FLOAT | 0 / 0 (defaults internal) | Не запрещает float в прикладных спектральных алгоритмах |

Bidi/Arabic shaping, RLE/LZ4, matrix transforms отключены и не имеют подтверждённых требований (OPTIONAL); Unicode/UTF-8 не требует автоматически bidi. Поддержку обычного image scaling/contain исключать нельзя: R10 её использует.

Остальные отключённые GPU/OS/FS/кодеки/демо — OPTIONAL для начального профиля. Включённые, но не использованные стандартные виджеты перечислены в O02. Некоторые defaults внутренних составных виджетов могут задействовать дополнительные style properties: сохранить resolver и defaults до проверки эквивалентности, не вырезать их по grep setter-ов.

## 11. Неизвестные сведения и границы

| Вопрос | Класс | Как закрыть |
|---|---|---|
| HDMI fbdev или DRM/KMS, mode, vsync, tearing, stride и формат Sedna | UNKNOWN | Проверить kernel/device tree и реальный вывод платы; HDMI не отдельный LVGL renderer |
| Touch/pointer, нужные клавиши/раскладки Sedna | UNKNOWN | Уточнить аппаратный ввод; mouse уже требуется для SDL Playground |
| Бюджет RAM/flash, предельные размеры таблиц/дерева/изображений | UNKNOWN | Измерить baseline и утвердить ограничения профиля |
| Частоты CPU, flags Cortex-A9/NEON, ABI, внешние defines фактического бинарника | UNKNOWN | Зафиксировать toolchain и compile_commands будущего стенда; CMake Brass их полностью не задаёт |
| Производительность, гонки, утечки и визуальная корректность текущего Brass | UNKNOWN | Динамические проверки; этот этап не запускал приложение/библиотечные тесты |
| Python-доступные, но не вызванные параметры wrapper-ов | UNKNOWN по необходимости | Разделять baseline и желаемый Sedna API; не требовать весь экспорт автоматически |
| Потребность 3D-спектра именно Sedna | UNKNOWN | Отдельное продуктовое решение; в начальном baseline OPTIONAL |

Графическая библиотека не обязана включать FFTW, liquid-dsp, ALSA/Pulse, IIO, GPIO, D-Bus, GPS, RHVoice, радио-протоколы или настройки Brass. Они объясняют источники данных и потоки, но не становятся зависимостями ядра Lacon.
