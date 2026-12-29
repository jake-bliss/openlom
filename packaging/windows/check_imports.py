import glob, os, re, subprocess, sys

SYSTEM = re.compile(r'^(kernel32|user32|gdi32|winmm|advapi32|shell32|ole32|ws2_32|dbghelp|shlwapi|ntdll|bcrypt|crypt32|iphlpapi)\.dll$|^api-ms-win-crt-[a-z0-9-]+\.dll$|^sdl3\.dll$', re.I)
PLAIN_LONG = re.compile(r'(?<![A-Za-z0-9_])long(?![A-Za-z0-9_])(?!\s+(?:long|double)\b)')
HERE = os.path.dirname(os.path.abspath(__file__))

def with_long(dirs):
    names = set()
    for d in dirs:
        for path in glob.glob(os.path.join(d, '*.h')):
            text = open(path, encoding='latin1').read()
            text = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', text, flags=re.S)
            text = re.sub(r'(?m)^\s*#(.|\\\n)*?$', ';', text)
            text = re.sub(r'long\s+long|long\s+double', 'wide', text)
            for decl in re.split(r'[;{}]', text):
                if PLAIN_LONG.search(decl) and '(' in decl:
                    m = re.search(r'([A-Za-z_]\w*)\s*\)?\s*\(', re.sub(r'__(attribute__|declspec)\s*\(\(?[^()]*\)?\)', ' ', decl))
                    if m:
                        names.add(m[1])
    return names

SCAN = re.compile(r'scanf\s*\([^;]*%[0-9*]*l[diouxXn]')

def scanf_long():
    repo = os.path.dirname(os.path.dirname(HERE))
    bad = []
    for top in ('game/src', 'platform/src', 'third_party/libsmacker-76094fb', 'game/link'):
        for path in glob.glob(os.path.join(repo, top, '**', '*.c*'), recursive=True):
            if SCAN.search(open(path, encoding='latin1').read()):
                bad.append(os.path.relpath(path, repo))
    return bad

def main(tc, sdl, exe):
    if scanf_long():
        sys.exit('check_imports: scanf with %%l reads 4 bytes into an 8-byte long on Windows: %s' % ', '.join(scanf_long()))
    out = subprocess.run([os.path.join(tc, 'bin', 'llvm-readobj'), '--coff-imports', exe], check=True, capture_output=True, text=True).stdout
    imports, dll = {}, None
    for line in out.splitlines():
        s = line.strip()
        if s.startswith('Name: '):
            dll = s[6:]
            imports[dll] = []
        elif s.startswith('Symbol: ') and dll:
            imports[dll].append(s[8:].split(' (')[0])
    foreign = [d for d in imports if not SYSTEM.match(d) and not (os.environ.get('LOM_XP') and d.lower() == 'msvcrt.dll')]
    if foreign:
        sys.exit('check_imports: unexpected DLLs: %s' % ', '.join(foreign))
    risky = with_long([os.path.join(tc, 'x86_64-w64-mingw32', 'include'), os.path.join(sdl, 'include', 'SDL3')])
    found = sorted({'%s %s' % (d.lower(), n) for d, ns in imports.items() for n in ns if n in risky})
    listed = os.path.join(HERE, 'imports_with_long.txt')
    known = set(open(listed).read().split('\n')) if os.path.exists(listed) else set()
    new = [x for x in found if x not in known]
    print('check_imports: %s' % ', '.join(sorted(imports, key=str.lower)))
    if new:
        sys.exit('check_imports: imported functions with long in the library prototype, not yet reviewed (add to imports_with_long.txt):\n  ' + '\n  '.join(new))

if __name__ == '__main__':
    main(*sys.argv[1:])
