# Текущее состояние Lacon

Обновлено: 2026-11-27. Ветка `lacon`. Этап 1 принят; этап 2 — рабочий эксперимент, сохранён WIP по просьбе пользователя «Хватит пока тестов, закомить что есть».

## Сделано

- Нативные C++17 Object, Label, Button, Image; минимальные Display/Style/Event, массив детей, parent ownership, виртуальные деструкторы и рисование. Нет lv_obj_t внутри объектов и параллельного C-дерева.
- Адаптированы dirty regions, refresh/cover/clipping/group layers; C raster/blend/font/decoder сохранены. Три условные границы в src/draw отключают старые object-event связи только для native профиля.
- SDL Playground, самостоятельное сравнение массив/список, C reference fixture, проверки OOM/владения/запрета удаления в callback и draw. Документация — CPP_CORE.md; результаты — docs/cpp-core/.
- Локальный аннотированный тег `lacon-baseline-c` на `9f5a681c9`. Push не выполнялся.

## Проверки и работоспособность

Последние подтверждённые завершённые проверки: Release C++ сборка, CTest 3/3, 3/3 точных PNG-сравнения с исходным LVGL commit; исходный C Playground CTest PASS. ASan/UBSan/LeakSanitizer проходили вместе с capture до последних небольших уточнений; live allocator после deinit — 0. ARMv7/NEON ядро без SDL собиралось, исполнения на плате не было.

Финальный повторный прогон был прерван пользователем; его полный результат не подтверждён. Новые тесты после запроса остановки не запускались. Сохранённые размеры/логи в docs/cpp-core относятся к предыдущему снимку до последних изменений защит/CMake, а не гарантированно к окончательному WIP-бинарнику. Ошибок последних подтверждённых сборок нет.

## Осталось и точка продолжения

Текущая незавершённая задача: окончательная сверка этапа 2 и отчёта. После отдельного возобновления сначала прочитать diff последних коммитов, CPP_CORE.md и сохранённые результаты, сверить измерения с текущими исходниками; только затем решать, какие проверки действительно нужно повторить. Пока тестирование остановлено по просьбе пользователя. Формально этап 2 не закрыт.

Архитектурные решения отражены в CPP_CORE.md и дополнении ARCHITECTURE.md. Полное отложенное удаление, layout, state selectors, темы, input groups и генератор bindings не реализованы. Опасное удаление в callback/render возвращает false; уничтожение Display в этот момент запрещено. Borrowed styles/images должны переживать свои использования. Один UI-поток и один Display.

Не проверены реальная ARM/HDMI платформа, NEON pixels, видимое SDL-окно, все pixel formats и сложные nested events. Следующее архитектурное задание после закрытия эксперимента — исследование генератора Python API; без отдельного задания не начинать.

## Команды для возобновления (сейчас не запускать автоматически)

Нужны CMake ≥ 3.20, Ninja, C/C++ compiler, pkg-config/SDL2 development files; Python 3.8+ и GNU nm для comparison. Проверялись GCC 9.4.0, CMake 4.2.2, SDL2 2.0.10.

```sh
git status --short
git log -5 --oneline
cmake -S cpp_core -B build/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/cpp -j8
ctest --test-dir build/cpp --output-on-failure
build/cpp/lacon_cpp_playground
```

C reference, sanitizers и ARM: команды CPP_CORE.md. C baseline: BASELINE.md либо внешний `git archive lacon-baseline-c`. Старые файлы /tmp для продолжения не нужны. Не перезаписывать эталоны без разбора отличий. Следовать AGENTS.md; push автоматически не выполнять.
