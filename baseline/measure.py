#!/usr/bin/env python3
"""Collect existing build artifacts; optionally run deterministic SDL scenes."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import subprocess


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


p = argparse.ArgumentParser(description=__doc__)
p.add_argument('build', type=Path)
p.add_argument('output', type=Path)
p.add_argument('--run', action='store_true', help='run native SDL, 300 ticks per scene')
a = p.parse_args()
a.build = a.build.resolve()
a.output.mkdir(parents=True, exist_ok=True)
root = Path(__file__).resolve().parent.parent
cache = {}
for line in (a.build / 'CMakeCache.txt').read_text().splitlines():
    if line and not line.startswith(('#', '//')) and '=' in line:
        key, value = line.split('=', 1)
        cache[key.split(':')[0]] = value
if 'CMAKE_C_COMPILER' not in cache:
    compiler_file = next((a.build / 'CMakeFiles').glob('*/CMakeCCompiler.cmake'))
    cache['CMAKE_C_COMPILER'] = re.search(r'set\(CMAKE_C_COMPILER "([^"]+)"', compiler_file.read_text())[1]
archive = a.build / 'lvgl/lib/liblvgl.a'
size_tool = cache.get('CMAKE_SIZE', 'size')
# Host GNU size understands ARM ELF as well; override if the installation does not.
# Report paths are placeholders, never configuration inputs.
paths = [(str(a.build), '${BUILD}'), (str(a.output.resolve()), '${OUTPUT}')]
for key, token in [('LACON_CROSS_PREFIX', '${CROSS_PREFIX}'),
                   ('CMAKE_SYSROOT', '${SYSROOT}')]:
    if cache.get(key): paths.append((cache[key], token))
source = str(Path(cache['LACON_LVGL_SOURCE']).resolve())
if source != str(root): paths.append((source, '${LVGL_SOURCE}'))
paths.append((str(root), '${SOURCE}'))
paths.sort(key=lambda item: len(item[0]), reverse=True)

def portable(value):
    if isinstance(value, str):
        for path, token in paths: value = value.replace(path, token)
        return value
    if isinstance(value, list): return [portable(v) for v in value]
    if isinstance(value, dict): return {k: portable(v) for k, v in value.items()}
    return value

size = portable(subprocess.check_output([size_tool, str(archive)], text=True))
(a.output / 'archive-sections.txt').write_text(size)
totals = [0, 0, 0]
for line in size.splitlines()[1:]:
    fields = line.split()
    if len(fields) >= 3 and all(v.isdigit() for v in fields[:3]):
        totals = [x + int(y) for x, y in zip(totals, fields[:3])]
manifest = {
    'upstream_commit': (root / 'baseline/UPSTREAM_COMMIT').read_text().strip(),
    'host': platform.platform(),
    'compiler': subprocess.check_output([cache['CMAKE_C_COMPILER'], '--version'], text=True).splitlines()[0],
    'cmake': subprocess.check_output(['cmake', '--version'], text=True).splitlines()[0],
    'configuration': {k: v for k, v in cache.items() if k.startswith('LACON_') or k in (
        'CMAKE_BUILD_TYPE', 'CMAKE_C_FLAGS', 'CMAKE_C_FLAGS_RELEASE', 'CMAKE_CXX_FLAGS_RELEASE',
        'CMAKE_EXE_LINKER_FLAGS', 'CMAKE_TOOLCHAIN_FILE', 'CMAKE_SYSROOT')},
    'archive_bytes': archive.stat().st_size,
    'archive_sections': dict(zip(('text', 'data', 'bss'), totals)),
    'lv_conf_sha256': digest(a.build / 'lv_conf.h'),
    'assets': {f.name: digest(f) for f in (root / 'playground/assets').glob('*') if f.is_file()},
    'executed': False,
}
(a.output / 'lv_conf.h').write_bytes((a.build / 'lv_conf.h').read_bytes())
exe = a.build / 'playground/lacon_playground'
if exe.exists():
    manifest['executable_bytes'] = exe.stat().st_size
if a.run:
    if cache['LACON_PLATFORM'] != 'sdl' or cache.get('CMAKE_TOOLCHAIN_FILE'):
        p.error('--run is only for native SDL builds')
    command = [str(exe), '--all', '--frames', '300', '--output', str(a.output.resolve())]
    run = subprocess.run(command, env={**os.environ, 'SDL_VIDEODRIVER': 'dummy'}, capture_output=True, text=True)
    (a.output / 'run.log').write_text(run.stdout + run.stderr)
    if run.returncode:
        raise SystemExit(f'Playground failed ({run.returncode}); see run.log')
    manifest.update(executed=True, command=command, SDL_VIDEODRIVER='dummy',
                    sdl_version=subprocess.check_output(['pkg-config', '--modversion', 'sdl2'], text=True).strip(),
                    simulated_tick_ms=20, frames_per_scene=300)
manifest['images'] = {f.name: digest(f) for f in sorted(a.output.glob('scene-*.png'))}
(a.output / 'manifest.json').write_text(json.dumps(portable(manifest), indent=2) + '\n')
print(json.dumps({'archive_bytes': manifest['archive_bytes'], 'sections': manifest['archive_sections'],
                  'images': len(manifest['images']), 'executed': manifest['executed']}))
