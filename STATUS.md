# Текущее состояние Lacon

Обновлено: 2026-11-27. Ветка: `lacon`. Это оперативный снимок; история изменений — в Git.

## Этап и работоспособность

Этап 1 (минимальная базовая реализация) завершён. Библиотека остаётся оригинальной LVGL 9.5.0 на C с сокращённой конфигурацией; C++ модель и bindings не реализованы. Исходный эталон: `baseline/UPSTREAM_COMMIT`. API, объектная модель и renderer LVGL не изменены. Следующий архитектурный этап не разрешён текущим заданием.

Завершены: исследование требований/архитектуры, CMake-профили SDL/scalar, minimal и ARMv7/NEON/fbdev, Playground с десятью сценариями, измерения и эталонные PNG. Результаты теперь сохранены в Git: `80decb0c1` — исследование, `a7dee7dbb` — базовая реализация. Добавлены правила передачи работы между сессиями; ресурсы Playground переносятся вместе с бинарником, локальные пути в отчётах нормализованы.

Текущей незавершённой задачи нет. Неотражённых архитектурных решений нет: принятые решения находятся в ARCHITECTURE.md/AGENTS.md, параметры стенда — BASELINE.md. Незакоммиченные изменения при начале новой сессии всегда проверять заново, не считать этот файл заменой `git status`.

## Последние проверки

- Чистые Release-сборки SDL и minimal из `git archive a7dee7dbb` в другом каталоге: PASS (GCC 9.4.0, CMake 4.2.2, Ninja 1.10.0, SDL2 2.0.10).
- SDL CTest, 10 сцен, 40 ticks/scene: PASS. Minimal: отдельный C link/init/display/label/deinit без SDL/libstdc++ — PASS.
- Перенесённые бинарник + assets запускаются из постороннего рабочего каталога. 10/10 PNG после 300 ticks совпали с сохранённым эталоном. Явный `--assets` перекрывает переменную `LACON_ASSET_DIR`: PASS.
- ARMv7/NEON/fbdev после изменения поиска ресурсов: cross-build PASS, Buildroot GCC 12.3.0; исполнения на плате не было.
- ASan/UBSan/LeakSanitizer с capture всех сцен: PASS; после deinit live=0, failures=0. LeakSanitizer требует среды без ограничивающего ptrace sandbox.
- Первоначальные измерения и сравнение с неизменённым LVGL commit: BASELINE.md и docs/baseline/. Исторические числа не заменены новым замером только из-за изменения путей.

## Проблемы и непроверенное

Реальный второй компьютер/дистрибутив пока не проверен: тест переноса выполнен на том же Linux host. Не проверены ARM/HDMI runtime, target input, видимое SDL-окно/vsync и FreeType-профиль. FreeType development package на исследованном host отсутствовал. OOM, все pixel formats и сложные nested events остаются за пределами текущего smoke coverage.

Snapshot требует следующего обычного refresh для очистки кэша масок исходной LVGL; Playground это делает. Allocator wrappers учитывают только границу LVGL, не всю память SDL/libc. Подробные ограничения и определения метрик — BASELINE.md.

## Следующая конкретная задача

На следующем рабочем месте выполнить команды ниже, запустить видимый SDL Playground и записать версии/результаты в STATUS.md; при наличии Zynq отдельно проверить fbdev/NEON. Не повторять исследование Brass. До C++ прототипа нужно отдельное задание; проверка подхода к генерации Python API должна предшествовать массовому переносу виджетов (TODO.md).

## Воспроизведение

Начало: `git status --short`, `git branch --show-current`, `git log -5 --oneline`; затем AGENTS.md и TODO.md. Нужны CMake ≥ 3.20, C/C++ compiler, Ninja, pkg-config и SDL2 development files; Python 3.8+ и GNU size нужны для измерений. Brass, старые build directories и файлы /tmp не нужны.

Из корня checkout:

```sh
cmake -S baseline -B build/sdl -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/sdl -j8
ctest --test-dir build/sdl --output-on-failure
build/sdl/playground/lacon_playground
python3 baseline/measure.py build/sdl build/results --run

cmake -S baseline -B build/minimal -G Ninja -DCMAKE_BUILD_TYPE=Release -DLACON_PLATFORM=minimal
cmake --build build/minimal -j8
cc -I. -DLV_CONF_PATH='"build/minimal/lv_conf.h"' baseline/minimal_smoke.c \
  build/minimal/lvgl/lib/liblvgl.a -lm -o build/minimal/smoke
build/minimal/smoke
```

Для переноса копировать `build/sdl/playground/lacon_playground` вместе с соседним `assets/`. Либо задать `--assets DIR`/`LACON_ASSET_DIR`. Для headless-запуска — `SDL_VIDEODRIVER=dummy`; для ARM, sanitizers и сравнения исходного commit — команды BASELINE.md. Новый замер сохранять в build/results, не перезаписывать эталон без разбора отличий.

В конце сессии обновить этот файл и TODO.md, проверить diff/status, создать логические коммиты (или WIP с точкой продолжения). Push автоматически не выполнять.
