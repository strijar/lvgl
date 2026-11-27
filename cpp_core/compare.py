#!/usr/bin/env python3
"""Compare fixed scenes and draw-task hooks against upstream: raw RGBA, PNG, execution trace."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('native', type=Path)
p.add_argument('reference', type=Path)
p.add_argument('output', type=Path)
a = p.parse_args()
a.output.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, SDL_VIDEODRIVER='dummy')
commands = [([str(a.native / 'lacon_cpp_playground'), '--test', '--output', str(a.output / 'native')], 'native'),
            ([str(a.reference / 'c_reference'), str(a.output / 'reference')], 'reference'),
            ([str(a.native / 'draw_task_probe'), str(a.output / 'task-native')], 'task-native'),
            ([str(a.reference / 'draw_task_probe'), str(a.output / 'task-reference')], 'task-reference')]
for command, name in commands:
    run = subprocess.run(command, env=env, capture_output=True, text=True)
    (a.output / (name + '.log')).write_text(run.stdout + run.stderr)
    if run.returncode:
        raise SystemExit(f'{name} failed ({run.returncode}); see log')
images = {}
raw_images = {}
for i in range(3):
    name = f'scene-{i}.png'
    native = (a.output / 'native' / name).read_bytes()
    reference = (a.output / 'reference' / name).read_bytes()
    if native != reference:
        raise SystemExit(f'{name}: pixel comparison failed (same deterministic PNG encoder)')
    images[name] = hashlib.sha256(native).hexdigest()
    raw_name = f'scene-{i}.rgba'
    raw = (a.output / 'native' / raw_name).read_bytes()
    if len(raw) != 800 * 480 * 4 or raw != (a.output / 'reference' / raw_name).read_bytes():
        raise SystemExit(f'{raw_name}: raw RGBA comparison failed')
    raw_images[raw_name] = hashlib.sha256(raw).hexdigest()
task_images = {}
for suffix in ('png', 'rgba'):
    name = 'scene-0.' + suffix
    data = (a.output / 'task-native' / name).read_bytes()
    if data != (a.output / 'task-reference' / name).read_bytes():
        raise SystemExit(f'draw-task {suffix} comparison failed')
    if suffix == 'rgba' and len(data) != 128 * 64 * 4:
        raise SystemExit('draw-task raw buffer size mismatch')
    task_images[name] = hashlib.sha256(data).hexdigest()
trace = (a.output / 'task-native.log').read_bytes()
if trace != (a.output / 'task-reference.log').read_bytes():
    raise SystemExit('draw-task hook/execution trace mismatch')
symbols = subprocess.check_output(['nm', '-C', str(a.native / 'lacon_cpp_playground')], text=True)
for name in ('lv_obj_create', 'lv_obj_class', 'lv_label_class', 'lv_display_create'):
    if name in symbols:
        raise SystemExit(f'Unexpected original object model symbol: {name}')
(a.output / 'comparison.json').write_text(json.dumps(dict(
    reference_commit='85aa60d18b3d5e5588d7b247abf90198f07c8a63',
    scenes=3, exact_png_match=True, original_object_model_symbols=False,
    normalized_channel='XRGB unused byte converted to alpha 255; row padding excluded',
    images=images, raw_images=raw_images, task_images=task_images,
    exact_task_trace_match=True, task_trace_sha256=hashlib.sha256(trace).hexdigest()), indent=2) + '\n')
print('PASS: 3/3 scene + 1/1 hook PNG/raw images; exact task trace; no original object model symbols')
