#!/usr/bin/env python3
"""Read-only lexical inventory; does not claim compiler-level reachability."""
import argparse
import ast
import hashlib
import json
import re
import struct
import subprocess
from pathlib import Path


def git(root, *args):
    return subprocess.check_output(['git', '-C', str(root), *args], text=True).strip()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('brass', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    root = args.brass.resolve()
    paths = git(root, 'ls-files').splitlines()
    records, files, python_calls, directives, assets = {}, {}, [], [], {}
    extensions = {'.c', '.h', '.cpp', '.hpp', '.inc', '.py', '.txt', '.sh'}
    for rel in paths:
        path = root / rel
        if path.is_file() and rel.startswith('rootfs/usr/share/brass/') and path.suffix in {'.bin', '.ttf', '.png'}:
            data = path.read_bytes()
            asset = {'size': len(data), 'sha256': hashlib.sha256(data).hexdigest()}
            if path.suffix == '.bin' and len(data) >= 12:
                asset['header_le_BBHHHHH'] = struct.unpack_from('<BBHHHHH', data)
            assets[rel] = asset
        if not path.is_file() or (path.suffix not in extensions and path.name != 'CMakeLists.txt'):
            continue
        content = path.read_text(errors='replace')
        files[rel] = hashlib.sha256(path.read_bytes()).hexdigest()
        # Preserve locations while removing C comments; strings remain deliberately
        # visible, since macro arguments and exported names matter to this audit.
        clean = content
        if path.suffix in {'.c', '.h', '.cpp', '.hpp', '.inc'}:
            clean = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|/\*[\s\S]*?\*/|//[^\n]*',
                           lambda m: re.sub(r'[^\n]', ' ', m[0]) if m[0].startswith(('/',)) else m[0], content)
        guards = []
        for number, line in enumerate(clean.splitlines(), 1):
            directive = re.match(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)', line)
            if directive:
                kind, expr = directive.groups()
                if kind in {'if', 'ifdef', 'ifndef'}:
                    guards.append(kind + expr)
                elif kind in {'elif', 'else'} and guards:
                    guards[-1] += ' / ' + kind + expr
                elif kind == 'endif' and guards:
                    guards.pop()
            if re.match(r'\s*#\s*(define|if|ifdef|ifndef|elif|else|endif)\b', line):
                directives.append({'file': rel, 'line': number, 'text': line.strip()})
            for symbol in sorted(set(re.findall(r'\b(?:_?lv_[A-Za-z0-9_]+|LV_[A-Za-z0-9_]+)\b', line))):
                records.setdefault(symbol, []).append({'file': rel, 'line': number, 'guards': list(guards), 'text': line.strip()})
        if path.suffix == '.py':
            tree = ast.parse(content, filename=rel)
            for node in ast.walk(tree):
                if isinstance(node, ast.Call):
                    python_calls.append({'file': rel, 'line': node.lineno, 'call': ast.get_source_segment(content, node.func), 'text': ast.get_source_segment(content, node)})
    result = {'method': 'Tracked text files; C comments removed; all preprocessor branches retained, not evaluated; Python calls via ast. Includes inactive legacy code and declarations. Not a call graph.',
              'brass_commit': git(root, 'rev-parse', 'HEAD'),
              'brass_status': git(root, 'status', '--short', '--untracked-files=normal'),
              'lvgl_commit': git(root / 'lvgl', 'rev-parse', 'HEAD'),
              'files_sha256': files, 'assets': assets, 'symbols': records, 'python_calls': python_calls, 'directives': directives}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, ensure_ascii=False, indent=2) + '\n')
    report = ['# Индекс статического анализа brass_gui', '',
              'Автоматический лексический индекс, не список обязательных функций. Классификация находится в REQUIREMENTS.md.',
              'Включены объявления, конфигурация и неактивный код. Все места и условия доступны в JSON рядом.', '',
              '## Символы LVGL и собственных виджетов', '', '| Символ | Места (до 6; полные данные в JSON) |', '|---|---|']
    for symbol, uses in sorted(records.items()):
        sites = [f"`{r['file']}:{r['line']}`" for r in uses]
        report.append('| `' + symbol + '` | ' + ', '.join(sites[:6]) + (f' … ({len(sites)})' if len(sites) > 6 else '') + ' |')
    report += ['', '## Python: вызовы по имени', '', 'Имена self.* не разрешены по типам; учитываются также утилиты и неактивные ветви.', '', '| Вызов | Места (до 6) |', '|---|---|']
    calls = {}
    for call in python_calls:
        calls.setdefault(call['call'], []).append(f"`{call['file']}:{call['line']}`")
    for call, sites in sorted(calls.items()):
        report.append('| `' + call + '` | ' + ', '.join(sites[:6]) + ' |')
    args.output.with_suffix('.md').write_text('\n'.join(report) + '\n')
    print(f'{len(files)} files, {len(records)} symbols, {len(python_calls)} Python calls')


if __name__ == '__main__':
    main()
