#!/usr/bin/env python3
"""Run three fixed scenes against the external original C build; exact PNG equality."""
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
            ([str(a.reference / 'c_reference'), str(a.output / 'reference')], 'reference')]
for command, name in commands:
    run = subprocess.run(command, env=env, capture_output=True, text=True)
    (a.output / (name + '.log')).write_text(run.stdout + run.stderr)
    if run.returncode:
        raise SystemExit(f'{name} failed ({run.returncode}); see log')
images = {}
for i in range(3):
    name = f'scene-{i}.png'
    native = (a.output / 'native' / name).read_bytes()
    reference = (a.output / 'reference' / name).read_bytes()
    if native != reference:
        raise SystemExit(f'{name}: pixel comparison failed (same deterministic PNG encoder)')
    images[name] = hashlib.sha256(native).hexdigest()
symbols = subprocess.check_output(['nm', '-C', str(a.native / 'lacon_cpp_playground')], text=True)
for name in ('lv_obj_create', 'lv_obj_class', 'lv_label_class', 'lv_display_create'):
    if name in symbols:
        raise SystemExit(f'Unexpected original object model symbol: {name}')
(a.output / 'comparison.json').write_text(json.dumps(dict(
    reference_commit='85aa60d18b3d5e5588d7b247abf90198f07c8a63',
    scenes=3, exact_png_match=True, original_object_model_symbols=False,
    normalized_channel='XRGB unused byte converted to alpha 255', images=images), indent=2) + '\n')
print('PASS: 3/3 exact images; no original object model symbols')
