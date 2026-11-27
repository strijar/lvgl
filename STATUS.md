# Текущее состояние Lacon

Обновлено: 2026-11-27. Ветка `lacon`. Этап 1 принят; **этап 2 завершён как узкий эксперимент Object → C draw pipeline**. Следующие этапы не начаты.

## Реализовано

- Нативные C++17 Object/Label/Button/Image, минимальные Display/Style/Event, parent ownership и массив детей; без lv_obj_t внутри объектов и второго дерева. Ограниченный refresh/layers поверх сохранённых C raster/blend/font/decoder.
- Virtual drawTaskAdded через scoped C callback/context, до dispatch под исходным task_running guard. Проверены изменение label descriptor, id1/id2/layer, дополнительная подпись из временного текста и отсутствие рекурсивного hook. Нет новой аллокации на dispatch или увеличения sizeof Object.
- Общий native/upstream fixture проверяет фактический порядок SW исполнения и trace hook. Comparison сравнивает PNG и нормализованные raw RGBA (unused XRGB → alpha 255, без padding).
- Исправление rollback создания из предыдущего коммита сохранено. Новый `--test --headless` проверяет все UI-сцены без SDL_Init; обычный SDL event-queue тест остаётся отдельным.
- Документы согласованы; окончательные source hashes, размеры, CPU/RAM наблюдения, trace, изображения и логи — `docs/cpp-core/final/`. Исторические снимки и старые PNG не перезаписаны.

## Итоговые проверки

Host: Linux x86-64, GCC 12.3.0 (SUSE), glibc 2.38, CMake 3.28.3, Ninja 1.10.0, SDL2 2.28.5, Python 3.11.15. Явные gcc-12/g++-12 и python3.11: системные defaults старее.

- Release CTest 6/6; ядро без SDL 4/4; C baseline CTest 1/1 — PASS.
- Native vs внешний upstream `85aa60d18`: 3 UI + 1 task-hook сцена точно совпали в PNG и raw RGBA; hook/execution traces совпали, исходных object-model symbols нет.
- ASan/UBSan/LSan вне ptrace sandbox: 5/5 без SDL_Init, capture UI/hook PASS, все четыре capture совпали с Release. Allocator live после deinit — 0.
- Обычный SDL dummy test ASan/UBSan PASS. **SDL LSan остаётся внешним FAIL** (2942 bytes / 34 allocations): воспроизводится только с SDL_Init/SDL_Quit без Lacon; диагностическое удержание libdbus до dbus_shutdown устраняет утечку. Suppression/workaround в ядро или приложение не добавлены. Reproducer — cpp_core/sdl_lifetime_probe.c; подробности CPP_CORE.md.
- C baseline capture 10/10 PNG совпали с внешним upstream при 40 frames/scene.
- ARMv7 Cortex-A9/NEON, GCC Linaro 11.3.1: ядро и probes без SDL собраны; исполнения на ARM не было.
- sizeof Object/Label/Button/Image = 80/88/80/88 host bytes, scene usable heap 960 bytes, 11 malloc / 8 realloc. Timing — три кадра, не доказательство ускорения или выполнения целевого budget.

## Границы и точка продолжения

На этом остановиться. Следующее отдельное архитектурное задание — исследование генератора Python API (этап 8), до массового переноса виджетов. Без нового задания не начинать.

Этап 2 подтверждает только описанную границу и фиксированные сцены, не полную реализацию Table/R24, masks/форматов или всего planner. Полные deferred deletion, nested event semantics, layout, state selectors, темы, input groups, timers и bindings остаются будущей работой. Destroy в callback/render возвращает false; Display destruction там запрещён. Borrowed styles/images должны переживать использования; один UI-поток и один Display.

Реальная ARM/HDMI платформа, NEON pixel comparison, видимое SDL-окно и остальные форматы/сочетания не проверены. Внешний дефект завершения SDL/libdbus остаётся ограничением host и не скрывается за PASS ядра.

## Воспроизведение

```sh
cmake -S cpp_core -B build/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=gcc-12 -DCMAKE_CXX_COMPILER=g++-12
cmake --build build/cpp -j8
ctest --test-dir build/cpp --output-on-failure
python3.11 cpp_core/compare.py build/cpp build/cpp-reference build/cpp-comparison
```

Подготовка внешнего immutable reference, sanitizer-команды и SDL/libdbus diagnostic — CPP_CORE.md. Нужны CMake ≥ 3.20, Ninja, C/C++17 compiler, pkg-config/SDL2 development files, Python ≥ 3.8, GNU nm/size. Все необходимые исходники/ресурсы/результаты в Git; локальные build и внешний reference воспроизводимы. Тег `lacon-baseline-c` на `9f5a681c9`; push не выполнялся.
