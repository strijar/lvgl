# Текущее состояние Lacon

Обновлено: 2026-11-27. Ветка `lacon`. Этап 1 принят; этап 2 — рабочий эксперимент, WIP. По заданию пользователя сверка возобновлена на другом рабочем месте.

## Сделано

- Нативные C++17 Object/Label/Button/Image, минимальные Display/Style/Event, parent ownership и массив детей; без lv_obj_t и второго дерева. Ограниченная адаптация refresh/layers поверх C renderer; три условные границы draw, raster/blend не переписаны.
- Сверены WIP `19bea0d5d`, исходники и отчёт. Исправлен abort при отказе создания в callback/draw: деструктор допускает rollback неприкреплённого объекта, сохраняя запрет удаления опубликованного. Добавлен тест всех четырёх классов и пользовательского наследника, работающий без SDL.
- Актуализированы README, CPP_CORE, ARCHITECTURE и TODO. Новые измерения и логи — `docs/cpp-core/recheck/`; старые сохранены как исторический снимок. PNG-эталоны не изменены.
- Локальный тег `lacon-baseline-c` указывает на `9f5a681c9`. Push не выполнялся.

## Проверки

Host: Linux x86-64, GCC 12.3.0 (SUSE), glibc 2.38, CMake 3.28.3, Ninja 1.10.0, SDL2 2.28.5, Python 3.11.15. Системные c++ 7.5 и python3 3.6 не использованы для итоговых результатов. SDL2-devel стал доступен после согласования установки; агентский sudo не смог запросить пароль.

- Release CTest: SDL 4/4, ядро без SDL 3/3, C baseline 1/1 PASS.
- Native vs внешний исходный LVGL `85aa60d18`: 3/3 PNG совпадают точно, original object-model symbols отсутствуют. Release и sanitizer PNG также совпали с эталонами в Git.
- Ядро без SDL: ASan/UBSan/LSan 3/3 PASS вне sandbox. SDL ASan/UBSan с `detect_leaks=0`: 4/4 и capture PASS.
- **Полный SDL LSan FAIL:** 2942 bytes / 34 allocations из SDL_Init; минимальные SDL_Init/SDL_Quit без Lacon воспроизводят тот же сбой. Конкретный динамический модуль не установлен. Логи и reproducer — CPP_CORE.md. В sandbox LSan отдельно не работает под ptrace; это не та же ошибка.
- Native allocator после deinit: 0. sizeof классов и tree.csv совпали со старым отчётом; scene usable heap — 960 bytes вместо 944 на прежнем host. Archive sizes/toolchain/source hashes записаны в новом manifest; сравнивать их как ускорение нельзя.
- До исправления новый regression test воспроизводил abort. Первый comparison с Python 3.6 завершился TypeError; повтор с 3.11 PASS.

## Осталось и точка продолжения

Сверка отчёта выполнена, но полный критерий этапа 2 не закрыт. Следующее действие в рамках этапа 2: реализовать и проверить узкий DRAW_TASK_ADDED hook с дополнительной подписью и временным текстом (R24), включая запрет рекурсивной обработки; сейчас hook отсутствует. Дополнить проверку task ordering и raw buffers между native/C. Текущий PNG comparison и raw incremental/full внутри native этих пунктов целиком не заменяют.

Отдельно устранить/локализовать утечку внешнего SDL_Init для полного чистого LSan, начиная с минимального reproducer из CPP_CORE.md. Не повторять все прошедшие проверки без новых изменений. Не скрывать эту проблему отключением LSan в штатном CTest.

Полный deferred destruction, layout, state selectors, темы, input groups и генератор не реализованы. Destroy в callback/render возвращает false; Display destruction там запрещён. Borrowed styles/images должны переживать использования. Один UI-поток и один Display. ARM/HDMI, NEON pixels, видимое SDL-окно, все pixel formats и сложные nested events не проверены; ARM cross-build прошлой сессии в этой не повторялся.

Исследование генератора Python API — отдельное следующее архитектурное задание; автоматически не начинать.

## Воспроизведение текущего host

```sh
cmake -S cpp_core -B build/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=gcc-12 -DCMAKE_CXX_COMPILER=g++-12
cmake --build build/cpp -j8
ctest --test-dir build/cpp --output-on-failure
python3.11 cpp_core/compare.py build/cpp build/cpp-reference build/cpp-comparison
```

Подготовка внешнего C reference и sanitizers — CPP_CORE.md; те же явные compiler arguments использовать во всех сравниваемых сборках. Нужны CMake ≥ 3.20, Ninja, C/C++17 compiler, pkg-config/SDL2 development files, Python ≥ 3.8, GNU nm/size. Локальные build-каталоги и внешний reference не нужны для переноса: исходники, результаты и инструкции сохранены в Git. Следовать AGENTS.md; push автоматически не выполнять.
