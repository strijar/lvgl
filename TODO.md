# План разработки Lacon

## Статус

Исследование выполнено 2026-11-27. **Этапы 1 и 2 выполнены в документированных границах; последующие этапы требуют отдельного задания.** План не разрешает автоматически перейти к коду, удалению компонентов или изменению сборки.

База LVGL: `85aa60d18b3d5e5588d7b247abf90198f07c8a63`. Источник требований Brass: `42bafc864885eef05156ea8cdd1dc5c32efb338d` с локальными отличиями, перечисленными в REQUIREMENTS.md.

## Этап 0. Исследование и фиксация границ — выполнен

- [x] Зафиксировать commits, версию и локальные изменения.
- [x] Инвентаризировать C/C++, Python, конфигурацию, aliases, условные ветви и неактивные каталоги.
- [x] Проверить зависимости Object/Style/Event/Layout/Refresh/Draw/Display/Input по исходникам.
- [x] Разделить REQUIREMENTS на REQUIRED / DEPENDENCY / OPTIONAL / UNKNOWN.
- [x] Подготовить предварительные объектную модель, подход к bindings и Playground.
- [x] Сохранить исходники, сборку, историю и лицензии без изменений.

Критерий: шесть корневых документов и воспроизводимый индекс; неизвестные измерения явно названы. Этот этап не включает запуск Brass, compiler-level whole-program analysis или измерение будущей Lacon.

## Этап 1. Минимальная базовая реализация — выполнен

- [x] Закрепить исходный commit LVGL 9.5.0; собрать эталон из внешнего checkout без копии в репозитории.
- [x] Сокращённые CMake-профили SDL/scalar, ARMv7 Cortex-A9/NEON/fbdev, minimal без desktop-драйверов.
- [x] Сохранить необходимые виджеты, dependencies, default theme, форматы и style properties; отключить OPTIONAL без удаления файлов.
- [x] Создать Playground на C API: десять сценариев, SDL pointer input, timers/animation/async, удаление, descriptors, слои, synthetic spectrum/waterfall.
- [x] Сохранить PNG-эталоны, начальные размеры библиотек/структур, allocator и render/update metrics, manifests.
- [x] Проверить сборки, SDL headless self-tests, ASan/UBSan/LSan и сравнение с исходным commit. Результаты и ограничения — BASELINE.md.
- [ ] На целевой плате проверить HDMI/fbdev, stride/format, NEON исполнение, ввод и реальные RAM/latency budgets.
- [ ] Проверить FreeType-профиль с установленной development library и видимую SDL-сессию на desktop.

Критерий этапа 1 закрыт на Linux host; cross-build ARM выполнен, аппаратные проверки явно остаются открытыми. Код объектной модели и renderer не менялся. Метрики не означают готовность к Sedna и не заменяют будущую статистику производительности.

**Порядок следующих работ:** узкий эксперимент этапов 2–3 допустим по отдельному заданию; исследование генерации из этапа 8 обязательно завершить **до этапа 4**, массового переноса виджетов. Нумерация сохранена для связи с исследовательским планом и не задаёт последовательность выполнения.

## Передача между рабочими местами — выполнено

- [x] Ввести STATUS.md и правила начала/завершения сессии с коммитами.
- [x] Убрать зависимость Playground от исходного дерева; переносить бинарник вместе с assets.
- [x] Нормализовать локальные пути в отчётах, проверить .gitignore.
- [x] Проверить чистую сборку из отдельного каталога и перенесённый бинарник.
- [x] На другом рабочем месте выполнены host-сборки C/C++, CTest и capture comparison; toolchain и фактические результаты — docs/cpp-core/recheck/manifest.json.

## Этап 2. Узкая проверка границы Object → draw pipeline — выполнен

Реализовано: native C++ дерево и четыре класса, адаптация refresh/renderer, SDL-сценарии, проверки владения/OOM, сравнение с C reference и эксперимент представлений дерева. Этап завершён 2026-11-27; результаты и ограничения — STATUS.md и CPP_CORE.md.

- [x] Сверить последние изменения и сохранённые измерения; обновить отчёт с привязкой к исходникам и toolchain.
- [x] Реализовать минимальный эксперимент native Object + rect/label/image, не все виджеты.
- [x] Заменить class dispatch, привязать C draw descriptors через узкие hooks, не дублировать lv_obj_t.
- [x] Проверить refresh traversal, dirty areas, clipping, слои и синхронный display buffer/flush lifetime в трёх фиксированных сценах.
- [x] Исправить abort при rollback создания в callback/draw; проверить отказ для всех четырёх классов и пользовательского наследника без изменения дерева/утечки.
- [x] Повторить scalar PNG comparison (3/3 точно) и CTest Release (4/4), ASan/UBSan (4/4 без leak detection); ядро без SDL — ASan/UBSan/LSan 3/3.
- [x] Локализовать внешнюю утечку SDL_Init: reproducer без Lacon подтверждает 2942 bytes / 34 allocations, удержание libdbus до dbus_shutdown устраняет её. В штатном SDL-тесте LSan не подавлен; его внешний дефект остаётся ограничением host.
- [x] Реализовать узкий drawTaskAdded hook: изменение label descriptor, id1/id2/layer, дополнительная подпись из временного текста, запрет рекурсивного hook и dispatch до выхода обработчика.
- [x] Сравнить фактический порядок SW fill/label execution и hook trace native/C; сравнить raw RGBA и PNG трёх UI-сцен и новой task-hook сцены.
- [x] Итоговые проверки: Release 6/6; ASan/UBSan/LSan без SDL_Init 5/5 и capture; SDL ASan/UBSan 1/1; C baseline CTest 1/1 и PNG 10/10; ARMv7/NEON cross-build без исполнения.
- [x] Завершить отчёт и закрыть критерий узкой границы этапа. Полные события/lifecycle/layout не объявляются реализованными. Следующие этапы не начинать автоматически.

Критерий: подтверждена граница сохранённого C renderer; нет reinterpret_cast C++ Object в lv_obj_t, второй иерархии классов или общего adapter framework. Сборка C++17 с `-fno-exceptions -fno-rtti`; пиксели сохранённых render algorithms при одинаковых входах и конфигурации точно совпадают с baseline; функциональные изменения виджетов оцениваются отдельно. При неуспехе пересмотреть границу, не продолжать механический перенос.

## Этап 3. Жизненный цикл и события

- [ ] Закрепить ownership Display → screens → children; запрет копирования/перемещения живого дерева и stack-owned children.
- [ ] Проверить constructors/defaults/theme/publication на составном виджете; события не видят недостроенный объект.
- [ ] Реализовать согласованный destroy protocol с pending deletion, traversal safe points и invalidation.
- [ ] Сохранить callback list mutation и nested event semantics; обычные callback/context, virtual widget handler.
- [ ] Очистить group/input/timer/animation/async references; rollback при неуспешном attach/ресурсах.

Критерий: тесты удаления self, child, parent, sibling, повторного destroy, nested dispatch и удаления callback; no UAF/double free/leak под ASan/UBSan. Удаление parent+child в одном dispatch не оставляет pending pointers. Уведомление destruction ровно одно, derived fields существуют до него. OOM не публикует частично построенный объект.

## Этап 4. Style, layout и базовые виджеты

- [ ] Перенести shared/local styles, selectors, inheritable properties и обновление layout/layers.
- [ ] Сохранить минимальные default-theme styles и transitions; не использовать runtime RTTI/property reflection.
- [ ] Адаптировать Flex/Grid/scroll/focus, проверить content/percent sizes и dirty propagation.
- [ ] Перенести Label, Button, Image, Dropdown, Slider/Bar, Switch, Spinbox/Textarea, Keyboard/Buttonmatrix и Table.
- [ ] Воспроизвести R17–R24: custom parts, states, cell userdata и drawing hooks.

Критерий: сценарии R01–R10/D01–D04 работают; shared style действительно разделяется, смена стиля инвалидирует нужную область; layouts, темы и события функционально корректны; сохранённые алгоритмы рисования при равных входах попиксельно совпадают с baseline. Нет шаблонов/STL-контейнеров/умных указателей в собственном коде библиотеки.

## Этап 5. Время, ввод и порты

- [ ] Адаптировать Timer/Animation/async с явным владением и отменой; определить одноразовый timer lifecycle.
- [ ] Адаптировать keypad/encoder/pointer state machines и focus groups; callbacks могут удалять target.
- [ ] Подключить SDL display/input/tick; выбрать один источник монотонного времени.
- [ ] Подключить подтверждённый HDMI Linux backend и completion flush; не навязывать Linux ядру.
- [ ] Проверить no-OS конфигурацию без desktop dependencies и scalar renderer.

Критерий: воспроизводимый input trace, timer callback deletion, tick wrap, animation cancellation/restart, hotplug/removal и delayed async cancellation проходят проверки. Linux PC и ARM запускают одну семантику сценариев; GIL не используется как UI mutex.

## Этап 6. Расширение Lacon Playground и SDR-нагрузок

- [x] Создать отдельное приложение Playground на этапе 1; расширять его без универсального framework.
- [ ] Spectrum: синтетический шум/пики, заполненный и линейный режим, peak hold/decay, retune.
- [ ] Waterfall: palette, double-row ring, fractional horizontal scroll, clear/resizing, skip смешанной строки после retune.
- [ ] Finder/Bandinfo/Hiding/Xmeter: custom parts, captions, timers, opacity и composition.
- [ ] Добавить SSTV-подобную image gallery и FT8-подобную таблицу без радио/DSP/Brass зависимости.
- [ ] Добавить offscreen snapshot, детерминированные seed/ticks/events и сбор метрик.

Критерий: каждое REQUIRED имеет связанный сценарий и проверку; synthetic data воспроизводятся; нет зависимости от brass_gui, оборудования SDR или ручных Python bindings. Spectrum3D остаётся OPTIONAL до отдельного решения.

## Этап 7. Память и производительность

- [ ] Измерить sizeof/alignof и полный dynamic footprint всех требуемых виджетов на host и ARM32.
- [ ] Разделить init/interaction/frame/teardown allocations; учесть task/layer/glyph/image memory и внешние backend.
- [ ] Проверить bounded configuration, overflow, OOM injection на каждой существенной операции и восстановление после отказа.
- [ ] Сравнить scalar/NEON, odd widths, alignment, masks, alpha, transforms/contain и clipping.
- [ ] Если измерения оправдывают: сократить realloc/ввести ограниченное резервирование или пул tasks. Сохранить reference path для сравнения.

Критерий: release p50/p95/p99 и CPU не имеют необъяснённой регрессии; RAM/аллокации укладываются в утверждённый budget. Уменьшение SLOC не оплачено скрытыми расходами. Нет вымышленных чисел ускорения; все результаты сопровождаются manifest и сырыми данными.

## Этап 8. Проверка подхода к генератору — выполнить до этапа 4

- [ ] Выбрать поддерживаемые libclang/CPython версии и формат минимальных контрактов в headers.
- [ ] Подготовить независимый fixture: base/derived, constructors, overload/default, enum, nullable string, buffer, retained callback, external destruction.
- [ ] Сравнить libclang → IR → C ABI и SWIG на этом же fixture по размеру glue, ограничениям и объёму ручных policies.
- [ ] Проверить default forwarding без вычисления C++ expressions в Python, compiler diagnostics и config fingerprint.
- [ ] Зафиксировать unsupported cases с диагностикой; не обещать автоматический lifetime без контракта.

Критерий: решение об инструменте принято по эксперименту; IR не содержит знаний о Lacon. Отдельно проверено, что выбранная обвязка собирается без RTTI/exceptions. Этот этап требует отдельного задания; реализация генератора не входит в этап 1.

## Этап 9. Генерация Python API

- [ ] Генерировать C ABI и CPython wrappers из публичных headers для всех поддержанных классов/наследников без ручного кода каждого виджета.
- [ ] Реализовать общий runtime handles/ownership/invalidation/callbacks/buffers вне ядра.
- [ ] Проверить parent destruction, aliases, address reuse, callback deletion/reentrancy, buffer retention и resize, Python GC cycles и shutdown.
- [ ] Проверить ABI/config mismatch, неверные типы/длины/readonly buffers и Python exceptions внутри callback.
- [ ] Повторить Playground-сценарии из Python и сравнить с native C++.

Критерий: новый обычный виджет появляется в Python после генерации без ручной wrapper-функции; borrowed proxy после удаления сообщает ошибку, не UAF; ядро собирается и работает без Python/libclang. Память и производительность extension измерены отдельно.

## Этап 10. Исключение лишнего и подготовка первой версии

- [ ] Только после dependency closure и полного покрытия применить REMOVE к OPTIONAL: неиспользуемые виджеты, платформы/GPU, property reflection, Observer/Gridnav и т. п.
- [ ] Перед каждым удалением проверить сборки минимального MCU-профиля, SDL и ARM Linux, включая внутренние зависимости themes/widgets.
- [ ] Зафиксировать публичные contracts/API и состав профилей, результаты сравнения, оставшиеся UNKNOWN.
- [ ] Сохранить историю Git, MIT/COPYRIGHTS и уведомления всех используемых компонентов; происхождение каждого перенесённого алгоритма прослеживается.

Критерий: required matrix закрыта, docs соответствуют коду, нет зависимости от совместимого API LVGL или модификации Brass. Отдельно принято решение о готовности к использованию в Sedna; это не автоматическое следствие успешной сборки.

## Правило остановки

После завершения текущего этапа 2 остановиться. В дальнейшей работе выполнять только порученный этап; не использовать TODO как бессрочное разрешение на реализацию, оптимизацию или удаление компонентов.
