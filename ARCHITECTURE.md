# Предварительная архитектура Lacon

## 1. Статус и основания

Это **предложение**, подготовленное после исследования LVGL и brass_gui; окончательные имена методов, сигнатуры и layout классов не утверждены. Исходная точка: LVGL `85aa60d18b3d5e5588d7b247abf90198f07c8a63`, Brass `42bafc864885eef05156ea8cdd1dc5c32efb338d`. Факты с исходными файлами собраны в [ANALYSIS.md](ANALYSIS.md) и [REQUIREMENTS.md](REQUIREMENTS.md).

Подтверждено исходниками:

- Класс LVGL эмулирует одиночное наследование и виртуальное поведение вручную; C++ может заменить именно этот механизм.
- Стили, layout, refresh и draw task events связаны с объектами; renderer целиком не независим.
- Brass требует обычные callbacks, удаление владельца из callback, shared styles, собственные parts и доступ к draw descriptors.
- Waterfall использует Image/draw buffer; spectrum рисует линии. Canvas и отдельный 3D renderer для этого не нужны.
- Python wrappers должны переживать удаление C++ объекта родителем и не вызывать native методы после него.

### Принятые уточнения этапа 1

Lacon — самостоятельная библиотека без обязательств API/ABI-совместимости с LVGL. Этап 1 реализовал исходный C baseline: `baseline/` и `playground/`, результаты в BASELINE.md. Состояние последующего C++ эксперимента описано отдельно ниже; полные протоколы этого документа остаются предложениями.

Для сохранённых алгоритмов рендеринга обязательно точное попиксельное равенство при одинаковых входах и конфигурации. Для виджетов, тем и событий требуется функциональная корректность, а не воспроизведение всех особенностей LVGL. Это относится также к порядку внутренних construction/theme hooks: безопасность и согласованное поведение важнее исторического порядка C callbacks.

SDR-виджеты Spectrum, Waterfall, Finder, Bandinfo, Hiding, Xmeter находятся в Playground или приложении. Ядро предоставляет средства их реализации. Playground создаётся уже на этапе 1 и развивается вместе с библиотекой. Проверка подхода к генерации Python API — обязательная предпосылка массового переноса виджетов на C++, но не часть реализации этапа 1. Не вводить инфраструктуру ради гипотетических требований.

Ниже решения, не помеченные как факт или принятое уточнение, являются предложениями для последующего прототипирования.

## Состояние завершённого эксперимента этапа 2

В `cpp_core/` реализованы нативные Object/Label/Button/Image, минимальные Display/Style/Event. Выбран массив детей по отдельному эксперименту; исходных lv_obj_t внутри C++ объектов нет. C renderer используется через четыре внутренних query-функции и адаптированный ограниченный refresh. Три сцены совпали с исходной LVGL. Реализован синхронный destroy вне callback/render; во время dispatch он отвергается, отложенное удаление ниже остаётся предложением. Подробности и ограничения — CPP_CORE.md.

Этап 2 завершён в узкой области. Virtual drawTaskAdded вызывается через scoped C hook в finalize до dispatch, под исходным task_running guard. Draw descriptor не содержит C++ указатель в поле lv_obj_t. Общий native/C fixture подтвердил изменение label descriptor, копию временного текста и одинаковый порядок исполнения SW tasks. Четыре сцены совпали в raw RGBA/PNG; Release 6/6, ASan/UBSan/LSan ядра и всех UI-сцен без SDL_Init 5/5. Внешняя утечка SDL/libdbus локализована отдельным reproducer и не замаскирована. Это экспериментальное API; следующие этапы, массовый перенос и генератор не начаты.

## 2. Границы библиотеки

```text
приложение Sedna / Playground / опциональный Python extension
                    ↓ публичные C++17 headers
Object и виджеты — Style — Event — Timer / Animation
        ↕                  ↕
Display / InputDevice / focus — refresh / layers / draw tasks
                                  ↓
                     сохранённые C raster / blend / font / NEON
                                  ↓
                     buffers + flush/read/tick platform hooks
```

Не вводить общий Application, метаобъекты, универсальный renderer interface на каждом уровне, signal/slot framework, plugin registry или контейнер сервисов. Сохраняемые внутренние C структуры descriptors и draw buffers допустимы. Изоляция платформы ограничена фактическими операциями display flush, input read, clock, allocator и при необходимости OS sync.

Публичное пространство имён — `lacon`. Внешние backend FreeType/PNG и SDL собираются отдельно/условно. Python extension и host generator не входят в ядро и не нужны при сборке для микроконтроллера. Никакой Python/libclang include в публичных заголовках ядра.

## 3. Сущности и владение

| Сущность | Ответственность | Владение и стоимость |
|---|---|---|
| `Object` | Дерево, geometry/state/flags, styles, callbacks, virtual widget behavior | Родитель владеет детьми; Display — экранами. Не копируется и не перемещается. Внутренние списки/массивы имеют документированные capacity/аллокации |
| `Display` | Screens/layers, dirty regions, draw buffers, refresh/flush, theme defaults | Владеет screens и своими внутренними ресурсами. Буферы либо явно owned, либо borrowed по контракту; не оба одновременно |
| `InputDevice` | Read callback, state machine, display/focus association | Владелец — приложение/порт; Object-ссылки не владеющие, сбрасываются при удалении объекта. Для первой версии — keypad, encoder и pointer для SDL |
| `Event` | Code, target/current target, payload, stop/deleted state | Временный объект стека на синхронный dispatch; callback не сохраняет Event& и borrowed payload |
| `Style` | Хранилище style properties и его очистка | RAII для выделенного storage; Object хранит borrowed shared style. Style должен жить дольше всех применений; local values принадлежат Object |
| `Timer` | Callback/context, period/repeat, включение/отмена | Явный владелец; деструктор отменяет регистрацию. Вариант самоуничтожения одноразового таймера не должен оставлять висячий RAII wrapper |
| `Animation` | Значения/длительность/path/callbacks и регистрация | Явно различать descriptor и активную копию. Деструктор/удаление target отменяет активную регистрацию, не только descriptor |

Focus group можно сохранить небольшим специализированным компонентом из LVGL. Не нужно делать InputDevice дочерним Object, а Style, Event и Timer — наследниками общего «всего». Виртуальность нужна только там, где есть поведение производных классов.

### Дерево

Для первого прототипа сохранить массив детей и порядок z-order LVGL, заменив неявное realloc документированной операцией attach/reserve. Проверять OOM до изменения parent/count. Intrusive sibling list — допустимая альтернатива только после измерения: он убирает realloc children, но увеличивает каждый leaf и усложняет индексный доступ, который нужен layout. Не вводить оба представления одновременно.

Объекты дерева имеют явный factory/creation path с контролируемой аллокацией. Стековый child, переданный владеющему parent, запрещён. Не использовать шаблонную фабрику. Небольшие обычные factory функции конкретных классов допустимы; автоматическая генерация bindings не должна определять внутреннее устройство объектов.

### Ошибки и ресурсы

Использовать явные status/null результаты и rollback, без exceptions. Конструктор инициализирует локальные поля; операции, которые могут отказать, либо выполняются до публикации factory, либо возвращают статус в отдельной фазе. При OOM объект не появляется наполовину в дереве. Размеры буферов проверяются на overflow и соответствие stride/format. Allocator один по интерфейсу; backend malloc/TLSF выбирается профилем. Это не обещание нулевых динамических аллокаций.

## 4. Конструирование, стили и темы

Факт: LVGL применяет тему до цепочки constructor callbacks и уже прикрепляет объект к дереву. Механически воспроизводить это на виртуальных вызовах C++ нельзя.

Предлагаемая последовательность:

1. Factory выделяет память и выполняет полную C++ цепочку constructors base → derived. Object ещё не участвует в input/refresh и не вызывает пользовательские callbacks.
2. Проверяются/создаются необходимые внутренние ресурсы и дети. Всё дерево создаваемого составного виджета остаётся непубличным до успешного завершения.
3. После полного construction вызывается ограниченная virtual функция применения defaults/themes конечного виджета. Производный виджет явно вызывает базовую реализацию, когда это нужно. Это заменяет class-type switch темы, не создавая RTTI.
4. Применяются размеры/styles, выполняются необходимые расчёты, затем выполняется attach/publication и уведомления родителя. Если callback немедленно запросил удаление нового объекта, factory сообщает неуспех/отсутствие живого результата по выбранному контракту; не возвращает освобождённый указатель.

Точное место создания внутренних детей относительно defaults требует проверки Dropdown/Keyboard/Textarea, поскольку их constructors используют стили. Критерий выбора — функционально корректные layout/default styles без callbacks к недостроенному объекту. Небольшой единый finish/publish hook допустим как решение этой конкретной задачи; отдельный framework lifecycle не нужен.

Тема первой версии — набор стандартных styles, доступный через Display. Сам виджет знает, какой набор и какие parts ему применить. Для пользовательского виджета достаточно наследования и virtual default-style hook. Shared Style не копируется в каждый Object; local overrides и selectors сохраняются. Style runtime property storage не является системой отражения методов.

## 5. События и удаление

Virtual handler реализует поведение виджета; обычные function-pointer callbacks с `void* context` реализуют прикладную реакцию. Сохранить явный вызов базового поведения и последовательность preprocess → widget → application там, где она нужна. Event фильтры, stop и пользовательские codes не требуют std::function. Callback descriptors нельзя физически освобождать посреди вложенного обхода.

### Предлагаемый протокол удаления

Безопасность должна быть определена для всего дерева, а не только для `delete this`:

1. Публичная операция уничтожения помечает объект и поддерево как pending deletion. Повторный запрос идемпотентен; новое прикрепление к удаляемому parent запрещено.
2. Активные Event frames для затронутых target/current target помечаются отменёнными. Обычная обработка не продолжает обращаться к удалённой цели. Native память пока доступна текущему стеку, но новых публичных операций над логически удалённым объектом нет.
3. Отмена target timers/animations, внешних registrations, input/focus references и уведомления владельцев выполняются в согласованной фазе. Для Python нужны invalidation всех proxies до освобождения памяти; повторный вызов метода возвращает ошибку.
4. Если сейчас идёт dispatch, layout/refresh либо создание/исполнение draw tasks, физическое разрушение откладывается до безопасной точки, где нет borrowed descriptors/resources. Pending link хранится в объекте: запрос удаления не должен требовать успешной новой аллокации.
5. В безопасной точке отправляется одно lifecycle-уведомление при ещё существующей наиболее производной части. Оно не допускает resurrection или обычную мутацию дерева. Если ему нужен просмотр ресурсов, допустимые операции перечисляются отдельно. Затем дети проходят тот же протокол, ссылки parent/screens отсоединяются, выполняется обычный virtual destructor derived → base.
6. Деструкторы освобождают ресурсы и не вызывают application callbacks. Память возвращается allocator после завершения C++ destruction.

Порядок lifecycle notification и инвалидирования proxy необходимо закрепить тестом: безопасный callback может получить временный event context для просмотра, но не восстановить обычный proxy к уже удаляемому объекту. Вложенное удаление родителя из callback ребёнка и наоборот не должно дважды ставить один объект в очередь. Если parent и child уже pending, дочерний узел удаляется из pending list до освобождения, чтобы не осталось dangling links.

Это меняет момент физического уничтожения относительно LVGL, что допустимо без API/ABI-совместимости. Взамен callbacks имеют однозначный контракт. Сами способы обхода и пометки активных событий из LVGL сохраняются. Прямой пользовательский `delete` живого UI объекта обходит протокол и должен быть запрещён устройством API/доступом к деструкторам либо жёстким контрактом; выбор проверяется в прототипе пользовательского наследования.

Остающийся открытым вопрос — насколько нужна delayed physical destruction вне callback. Начальная цель: немедленно в спокойном UI состоянии, отложенно при активном traversal. Нельзя считать одного счётчика глубины событий достаточным, если render task ещё использует image/font/text.

## 6. Сохранение графического конвейера

Предлагается оставить C math/raster/blend/font code, task/layer representations и dispatch algorithms. Новый Object заполняет существующие по смыслу descriptors из Style. Новая refresh traversal заменяет private lv_obj_t field access, сохраняя invalidation/clip/occlusion и промежуточные слои.

В сохранённом C draw code заменить объектные обращения небольшими внутренними C-linkage hooks. Object pointer — opaque context, не lv_obj_t-layout и не vtable классов на C. Draw task descriptor может сохранять контекст владельца только до безопасного завершения; bridge отвечает за DRAW_TASK_ADDED. Display остаётся владельцем render state; не нужен независимый глобальный renderer service.

Сначала один SW unit и синхронный flush contract с явным flush completion. Возможность асинхронного display DMA сохраняется через completion; многопоточный SW renderer пока OPTIONAL. Для промежуточных слоёв и draw tasks документировать верхние границы и отказ. Пулы/арены — возможная последующая оптимизация, не обязательная перепись планировщика до измерения.

Ключевые контрактные сценарии:

- Table callback изменяет descriptor и добавляет labels; временный текст копируется до возврата, вложенный dispatch не уничтожает текущий task.
- Waterfall обновляет ring buffer, сообщает cache flush/drop, затем invalidates. Запись не пересекается с чтением renderer.
- Layered opacity выполняется над всей группой, а не отдельно над перекрывающимися детьми.
- Image source, glyph cache entry и layer buffer остаются живы до последнего использующего task.
- После удаления объекта инвалидируется прежняя область; запрос во время draw переносит это действие за render critical section.

Для MCU достаточно выключить Linux adapters, Python/FreeType/PNG по профилю, выбрать bitmap fonts/allocator/форматы и задать аппаратные flush/read/tick callbacks. Не вводить обязательные pthread, файловую систему или NEON в базовые заголовки.

## 7. Python: архитектурное предложение

### Факты о доступных инструментах

libclang предоставляет C API разбора translation unit, обхода AST и source locations; его интерфейс намеренно не раскрывает весь Clang AST. Это хорошая основа для ограниченного C++17 API, но не обещание универсального генератора любого C++. См. [официальный обзор libclang](https://clang.llvm.org/docs/LibClang.html). Методы проверки constructors, virtual/static/const methods, abstract classes и scoped enum представлены в [C++ AST introspection](https://clang.llvm.org/doxygen/group__CINDEX__CPP.html).

SWIG генерирует Python proxy classes и поддерживает C++ классы/наследование; ownership задаётся правилами thisown/%newobject и дополнительными typemaps. Семантику сохранённых указателей он также не может вывести произвольно из сигнатуры. См. [SWIG Python 4.3](https://swig.org/Doc4.3/Python.html). Directors для вызова Python virtual overrides используют дополнительную C++ инфраструктуру; это отдельная возможность, не обязательная для Brass-подобной композиции ([описание directors](https://www.swig.org/Doc4.4/Python.html#Python_directors)).

Внешняя документация проверена 2026-11-27. Версии инструментов для будущего генератора ещё не выбраны; онлайн libclang doxygen описывает development-ветку, а не гарантирует доступность всех методов в установленном пакете.

### Предлагаемый pipeline

```mermaid
flowchart LR
    H[Публичные C++17 headers и краткие контракты] --> P[libclang parser на host]
    C[Compile flags / target / include paths] --> P
    P --> IR[Нормализованное API representation]
    IR --> V[Проверка поддерживаемого подмножества]
    V --> CABI[Сгенерированный C ABI: header + C++ wrappers]
    CABI --> PY[Сгенерированный CPython extension]
    IR --> PY
    PY --> App[Python приложение]
```

Генератор — самостоятельный host tool с отдельными тестами на небольших искусственных C++ проектах. В IR не должно быть знания о виджетах, Display или Sedna. Generic ownership/destruction policies и декларативные adapters задаются для класса/семейства, а не вручную для каждого виджета. Lacon предоставляет обычные lifecycle callbacks, которые полезны и C++ приложению; generator интегрирует их одним правилом для Object и его наследников.

Минимальная IR: namespace/qualified name, стабильный declaration ID, source location, class/base/access/abstract, constructors и methods, return/parameter canonical types, const/static/virtual, enum values и underlying width, overload signature, defaults, availability/config fingerprint и контракт ownership/nullability/buffer/callback lifetime. IR — build-time данные, не runtime reflection в Lacon.

Парсить отдельный umbrella TU с `-std=c++17`, точными include/defines, target triple и sysroot. На host генерировать для ARM допустимо, но нельзя подменять target типы `long`, `size_t`, enum layout host-значениями. Diagnostics являются ошибками генерации; неизвестный тип не превращается молча в void*. В IR сохранять provenance. При отключённом feature API отсутствует в этой конфигурации; wrapper и библиотека должны иметь одинаковый fingerprint.

### Автоматическая обработка

| Элемент | Правило предлагаемого генератора | Где нужен контракт |
|---|---|---|
| Классы и single inheritance | Сгенерировать proxy и типизированные C handles, constructors/method entrypoints; upcast через сгенерированный C++ static_cast | Ownership возвращаемого pointer; произвольный downcast запрещён. Возврат base pointer может оставаться base proxy |
| Constructors | Каждый public constructor поддержанного класса → create wrapper; абстрактный класс не инстанцировать | Для Lacon factory/publish и ошибки создания должны быть отражены общей policy; не обходить её голым new |
| Public methods | Сгенерировать функцию C ABI с self и args; const/overloads различать по сигнатуре | Unsupported operators/templates/variadic API дают явную диагностику |
| Enum / enum class | Сгенерировать значения и проверяемое преобразование к integer фиксированной ширины | Flags и допустимые комбинации должны быть описаны; underlying type не угадывать |
| Default args | Определять наличие по AST/tokens; генерировать C++ forwarding entrypoint с пропущенными хвостовыми аргументами | Не вычислять произвольные C++ выражения в Python. Неоднозначность перегрузок выявлять compilation/IR validation |
| Обычные callbacks | Generic signature-specific trampoline с context; unregister token, удержание Python callable до завершения dispatch | Синхронный/сохраняемый, срок жизни, thread, nullable, порядок отмены. Сигнатуры без context требуют отдельного решения либо отклоняются |
| Строки | UTF-8 для текстового API; явные length/copy/borrow варианты; return string копируется или имеет оговорённый owner | `const char*` сам не отличает строку от binary buffer и не задаёт lifetime |
| Массивы и buffers | Pointer + length/shape/stride/direction; проверка диапазонов и overflow, формат/contiguity | Связь length-параметра с buffer, единицы bytes/elements, writable и retention |
| Возвращаемые references/pointers | Borrowed proxy с owner dependency либо owned handle с destroy policy | Нельзя выводить ownership по имени get/create |
| Destruction | Одно общее lifecycle subscription правило; инвалидировать все handles объекта, отвязать callbacks/buffers | Проект должен предоставлять уведомление о внешнем уничтожении либо запрещать borrowed lifetime за пределами вызова |

Default expressions — особенно важный предел libclang: ограниченный C API не следует принимать за полную семантическую модель expressions. Для первого прототипа поддержать простые defaults и forwarding с опущенными аргументами; неоднозначные сочетания overload/default отклонять с точным location. Если необходимое API не представимо, оценить Clang LibTooling отдельно, не внедрять второй parser заранее.

### C ABI и Python runtime

C ABI не сохраняет ABI LVGL. Предлагаются opaque handles, явно заданные integer types, status code и output parameters. Вызовы не выпускают C++ exceptions; библиотека и wrappers проверяются с `-fno-exceptions -fno-rtti`. Ошибки native convert в Python exceptions только в extension. C ABI generation не обязательно означает обещание вечной бинарной совместимости: version/fingerprint проверяются при загрузке.

Для зависимых объектов binding runtime хранит записи handle → native pointer, alive/generation, ownership и dependency. Это **вне ядра**, не registry всех C++ объектов. Generation или эквивалентный invalidation token предотвращает оживление proxy при повторном использовании адреса. Все aliases одного native object должны инвалидироваться вместе. Base/derived identity нормализуется сгенерированными upcasts, без dynamic_cast.

У parent-owned child сборщик Python удаляет proxy, но не native child; root-owned object закрывается явно либо освобождается по определённой owner policy. Lifecycle notification может вызвать DECREF и повторный вход в C ABI, поэтому runtime сначала помечает handle dead и отвязывает registrations, а затем отпускает Python references. Удержание bound method может создавать цикл — extension обязан иметь ясную регистрацию/unregister и GC traversal/clear, либо явно ограниченный noncyclic policy. Нельзя перенести текущие утечки/неясные ownership Brass в генератор.

Для CPython 3.11 нужен корректный thread state и GIL при входе в Python callback ([официальная документация](https://docs.python.org/3.11/c-api/init.html#thread-state-and-the-global-interpreter-lock)). Предложение первой версии: все UI callbacks выполняются на UI-потоке; GIL и UI-сериализация — разные механизмы. Ошибка Python callback сохраняется/логируется на границе, не unwinds C++; возвращается безопасный статус. Shutdown сначала отключает callbacks и уничтожает UI registrations, затем завершает интерпретатор.

Buffer protocol позволяет проверять readonly/contiguity/format; приобретённый Py_buffer необходимо освобождать через PyBuffer_Release ([CPython buffer protocol](https://docs.python.org/3/c-api/buffer.html)). Предложение: на synchronous copy-call удерживать buffer до возврата; на retained buffer — до явного unregister/completion. Borrowed memoryview native framebuffer запрещать, если lifetime/resizing нельзя гарантировать. Наличие zero-copy не должно позволять Python менять буфер во время draw.

Непосредственный CPython extension предпочтителен для первого backend: проще явно контролировать buffer protocol и callback lifetime. ctypes/cffi остаются возможными потребителями C ABI, но не добавляются как второй backend без задачи. Ручных wrappers для каждого виджета нет: ручной код допускается только в общем runtime и нескольких декларативных lifecycle policies.

### Сравнение с SWIG

| Критерий | libclang → IR → C ABI → Python | SWIG |
|---|---|---|
| Разбор headers | Compiler AST с target/config, собственная проверка ограниченного набора | Готовый parser/generation workflow, интерфейсные директивы |
| Трудоёмкость старта | Выше: parser, IR, emitter, runtime и тесты | Ниже для типовых классов/методов |
| Ownership, arrays, callbacks | Нужны явные contracts и общий runtime | Также нужны typemaps/ownership directives; автоматической полной семантики нет |
| Независимость от Lacon | Достижима при generic IR и policies | Сам инструмент уже универсален |
| Отдельный C ABI | Явный продукт pipeline, пригодный другим языкам | Не основной результат обычного Python workflow; потребуется отдельная организация |
| Ограничения C++ | Генерируем только допустимое подмножество, без directors | Обычные wrappers оценить отдельно; directors могут добавлять нежелательную инфраструктуру |
| Поддержка инструмента | Полностью наша ответственность | Готовый проект, но интеграционные policies всё равно наши |

Предварительный выбор — исследовать libclang pipeline, поскольку независимый генератор и отдельный C ABI прямо соответствуют заданию. Не считать SWIG технически непригодным. Перед окончательным выбором сравнить оба на одном маленьком lifecycle/buffer/callback fixture. Это будущий эксперимент; на этом этапе ни генератор, ни fixture не реализованы.

## 8. Lacon Playground

Отдельное приложение, не модификация brass_gui. На этапе 1 реализована простая структура:

```text
baseline/                 # CMake, lv_conf.h.in, toolchain, измерения, исходный commit
playground/
  main.c                  # SDL/fbdev, цикл, выбор сцен, снимки
  scenes.c                # десять явных C-сценариев, self-test
  metrics.c               # allocator wrappers и размеры структур
  assets/                 # один рисунок в PNG и binary
```

Переход к C++ и выделение отдельных файлов пользовательских виджетов выполняются по мере необходимости. Полной копии LVGL внутри проекта нет. Для эталона используется внешний каталог/worktree и `LACON_LVGL_SOURCE`.

Не нужна динамическая система plugins: фиксированный список сценариев, номер кадра, seed, tick и последовательность действий. Два executables читают один набор входных данных, но создают объекты своими API. Эталонная LVGL фиксируется по commit, а не берётся из меняющегося tree Lacon.

Порядок покрытия:

1. Rect/label/image, clipping, dirty region, перемещение и удаление.
2. Shared/local styles, parts/states, default theme, layered opacity, transitions.
3. Grid/Flex, scrolling/focus, button/dropdown/slider/switch/spinbox/textarea/keyboard/table.
4. Custom drawing, table draw-task modifications, Spectrum/Finder/Waterfall/meters с синтетическим шумом, синусоидальными пиками, retune и dropout; без DSP-зависимостей.
5. Timer/animation callbacks, повторное создание/удаление UI, parent deletion и nested events.
6. File images/fonts/snapshot, OOM, stress и ARM scalar/NEON; затем Python parity.

Для PC SDL renderer Lacon остаётся SW; SDL предоставляет окно и вывод. Для HDMI сначала определить kernel backend, затем реализовать тот же display contract. Измерять draw CPU отдельно от копирования/ожидания vsync. Для MCU проверить сборку ядра без desktop adapters; конкретный MCU-порт пока не выбирать.

## 9. Методика сравнения с LVGL

Начальные измерения сокращённого C baseline приведены в BASELINE.md. Таблица ниже описывает дальнейший, более полный протокол; весь он на этапе 1 не реализован. Иметь два baseline: полный Brass-профиль для визуального поведения и одинаковый сокращённый профиль LVGL/Lacon для честной оценки архитектуры. Нельзя сравнить stripped minimal Lacon с full debug LVGL и приписать разницу C++.

| Метрика | Метод и условия |
|---|---|
| Исходный код | SLOC по одинаковой feature closure; отдельно hand-written, generated, сохранённый C, external, tests/docs. Зафиксировать инструмент/список файлов |
| Размер библиотеки | Одинаковые compiler/version/target/O flags/LTO/visibility/section GC, static/shared отдельно; size/readelf sections text/rodata/data/bss, stripped bytes; debug отдельно |
| RAM | Baseline после init, scene peak, steady state, teardown; allocator accounting + process RSS/PSS отдельно; buffers/fonts/PNG/Python не прятать в чужие библиотеки |
| Экземпляры виджетов | sizeof/alignof для ARM32 и host, плюс динамические children/styles/events/text; средний «полный экземпляр» по сцене отдельно от sizeof |
| Аллокации | malloc/realloc/free count, requested/peak bytes, failures; по init/frame/interaction/teardown; адресные reuse и внешний allocator tracking |
| Рендеринг | Детерминированные данные/ticks, warmup 300 кадров, не менее 3000 измеряемых кадров × 5 запусков как начальный протокол; p50/p95/p99 draw time, CPU, dirty pixels, tasks/frame, flush time, dropped frames |
| События | Одинаковая scripted input sequence; trace порядка/targets/codes/stop/delete, вложенные callbacks, add/remove handler во время обхода |
| Уничтожение | Parent/child deletion, повторный destroy, удаление во время timer/animation/draw callback, pending task resources, timer cancellation; ASan/UBSan на host, утечки и счётчики после teardown |
| Изображения | Одинаковые fonts/files/hash, dimensions/stride/format/DPI, tick/animation phase; сравнение raw pixels, diff image, число отличий/max/mean error и bounding box |

Для сохранённых алгоритмов (в том числе NEON) требуется точное совпадение пикселей с соответствующим исходным backend при одинаковом профиле и входах. Сравнение scalar с NEON — отдельная проверка: различия между разными исходными backend не отменяют равенство каждого backend своему эталону. Для виджетов/тем/событий критерий — функциональная корректность; совпадение всех особенностей исходной LVGL не требуется. Alpha и скрытый канал XRGB нормализовать только одинаково и явно. Для изображений генерировать raw capture и PNG-артефакт, не сравнивать фотографии HDMI.

Фиксировать CPU governor/частоту/температуру, ARM flags, affinity при возможности, kernel, framebuffer mode и версии внешних библиотек. Производительность сравнивать release binaries без sanitizers. Предлагаемый gate: отсутствие необъяснённой регрессии, а статистически устойчивое ухудшение p95/CPU более 5% требует разбора; окончательный предел утверждается после baseline и оценки шума.

## 10. Открытые решения

- Окончательная публикация составных виджетов, доступность constructors/destructors и безопасное пользовательское наследование.
- Полный контракт lifecycle notification при pending deletion и чтение состояния из него.
- Child storage/capacity и лимиты task/layer памяти; конкретные budgets ещё UNKNOWN.
- Какие default-theme properties можно убрать без потери поведения.
- HDMI backend, touchscreen и реальные разрешения Sedna.
- Версия libclang/CPython, формат аннотаций, ограничения defaults/overloads, policy для native types без destroy notification.
- Нужны ли вообще Python virtual overrides; по Brass подтверждена композиция и callbacks, не overrides.

Эти вопросы решаются небольшими проверяемыми этапами из TODO.md. Они не являются разрешением начать реализацию в рамках исследования.
