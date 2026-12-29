#!/usr/bin/env python3
"""Fail if a binary of the XP x64 package imports anything not reviewed against NT 5.2, or asks for a newer Windows.

check_xp64.py TOOLCHAIN openlom.exe SDL3.dll
"""
import os
import re
import subprocess
import sys


def main():
    readobj = os.path.join(sys.argv[1], 'bin', 'llvm-readobj')
    here = os.path.dirname(os.path.abspath(__file__))
    with open(os.path.join(here, 'xp64_imports.txt')) as fh:
        reviewed = {tuple(line.split()[:2]) for line in fh if line.strip()}
    bad = []
    for path in sys.argv[2:]:
        def read(option):
            return subprocess.run([readobj, option, path], check=True, capture_output=True, text=True).stdout

        head = read('--file-headers')
        for key in ('MajorSubsystemVersion', 'MajorOperatingSystemVersion'):
            if int(re.search(key + r': (\d+)', head).group(1)) > 5:
                bad.append('%s: %s is newer than 5' % (os.path.basename(path), key))
        imports = read('--coff-imports')
        if 'DelayImport' in imports:
            bad.append('%s: has delayed imports, which are not reviewed' % os.path.basename(path))
        dll, count = None, 0
        for line in imports.splitlines():
            word = line.split()
            if line.strip().startswith('Name: '):
                dll = word[1].lower()
            elif line.strip().startswith('Symbol: '):
                count += 1
                if dll != 'sdl3.dll' and (dll, word[1]) not in reviewed:
                    bad.append('%s: %s %s is not in xp64_imports.txt' % (os.path.basename(path), dll, word[1]))
        print('check_xp64: %s, %d imports' % (os.path.basename(path), count))
        if not count:
            bad.append('%s: no imports read' % os.path.basename(path))
    if bad:
        sys.exit('check_xp64:\n' + '\n'.join(bad))


if __name__ == '__main__':
    main()
