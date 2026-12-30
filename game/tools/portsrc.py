#!/usr/bin/env python3
"""Copy the source tree for a target whose symbols carry no leading underscore (ELF, PE) and translate the Mach-O arm64 parts.

portsrc.py REPO OUT --target elf-x86_64|elf-aarch64|win64

The repository is not changed. Only files whose text differs are rewritten in OUT.

Every asm keyword, assembly directive and instruction has to be one this script knows. Anything else stops the run."""
import argparse, os, re, sys

TREES = ("game/CMakeLists.txt", "game/src", "game/include", "game/link", "game/data-template", "game/gendata.py", "game/matched", "platform", "third_party")
AS_IS = ("third_party/zstd-1.5.7/", "platform/tests/netplay_test.cpp")
CODE = (".c", ".cc", ".cpp", ".h", ".hpp", ".inc")
LABEL = re.compile(r'(\b(?:__asm__|__asm|asm)\s*\(\s*")_(?=[A-Za-z_])')
SYM = re.compile(r'(?<![\w.$@%])_(?=[A-Za-z_$])')
ASMSTRING = re.compile(r'__asm__\s*\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)\)\s*;')
STRLIT = re.compile(r'"((?:[^"\\]|\\.)*)"')
TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|(?<![\w$])(__asm__|__asm|_asm|asm)(?![\w$])', re.S)
MACHO_LABEL = re.compile(r'\w+\s*\(\s*"_[A-Za-z_$][\w$.]*"\s*\)')
MSVC_LABEL = re.compile(r'\w+\s*\(\s*"\?[^"]*"\s*\)')
DIRECTIVES = {".text", ".data", ".section", ".globl", ".p2align", ".quad", ".long", ".byte", ".zero", ".space", ".ascii", ".asciz", ".weak_definition", ".set"}
LINE_LABEL = re.compile(r'^\s*[A-Za-z_.$][\w.$]*:\s*')
ASMFILES = ("abithunks.s", "thisret.s", "vtables.s", "traps.s", "alias.s", "trap_stubs.s")


def unknown(where, what):
    raise SystemExit("portsrc: %s: %s\nportsrc: teach game/tools/portsrc.py this form before building" % (where, what))


def check_line(where, line, instructions):
    s = LINE_LABEL.sub("", line).strip()
    if not s:
        return
    op = s.split()[0]
    if op.startswith(".cfi_"):
        return
    if op.startswith("."):
        if op not in DIRECTIVES:
            unknown(where, "unknown assembler directive %r" % s)
        if op == ".section" and ",".join(s[9:].split(",")[:2]).strip() not in sections("win64"):
            unknown(where, "unknown section %r" % s)
    elif op not in instructions:
        unknown(where, "unknown instruction %r" % s)


def sections(target):
    if target == "win64":
        return {"__DATA,__data": ".data", "__DATA,__const": '.section .rdata,"dr"', "__TEXT,__const": '.section .rdata,"dr"', "__TEXT,__cstring": '.section .rdata,"dr"'}
    return {"__DATA,__data": ".data", "__DATA,__const": '.section .data.rel.ro,"aw"', "__TEXT,__const": '.section .rodata,"a"', "__TEXT,__cstring": '.section .rodata,"a"'}


def unquoted(line):
    head, sep, tail = line.partition('.ascii')
    if not sep:
        head, sep, tail = line.partition('.asciz')
    if sep:
        return SYM.sub("", head) + sep + tail
    return SYM.sub("", line)


def directive(line, target):
    s = line.strip()
    if s.startswith(".section "):
        name = ",".join(s[9:].split(",")[:2]).strip()
        return sections(target).get(name, line)
    if s.startswith(".weak_definition "):
        return ""
    line = unquoted(line)
    return re.sub(r'(?<![\w.$])L(trap\w*)', r'.L\1', line) if '.ascii' not in line and '.asciz' not in line else re.sub(r'^L', '.L', line)


ARGS = {"elf-x86_64": ["rdi", "rsi", "rdx", "rcx", "r8", "r9"], "win64": ["rcx", "rdx", "r8", "r9"]}


def x86_line(line, target):
    s = line.strip()
    if not s:
        return []
    check_line("game/link", s, ("stp", "mov", "b", "bl", "ret", "adrp", "add"))
    if ".ascii" in s or ".asciz" in s:
        return [directive(line, target)]
    if s.startswith("."):
        if s.startswith(".p2align 2"):
            return [".p2align 4"]
        return [directive(line, target)]
    if s.endswith(":"):
        return [directive(line, target)]
    regs = ARGS[target]

    def reg(r):
        if r == "sp":
            return "rsp"
        return regs[int(r[1:])]

    s = unquoted(s)
    s = re.sub(r'(?<![\w.$])L(trap\w*)', r'.L\1', s)
    op, _, rest = s.partition(" ")
    rest = rest.strip()
    if s == "stp x29, x30, [sp, #-16]!":
        return ["  push rbp"]
    if s == "mov x29, sp":
        return ["  mov rbp, rsp", "  and rsp, -16"] + (["  sub rsp, 32"] if target == "win64" else [])
    if op == "b":
        return ["  jmp " + rest]
    if op == "bl":
        return ["  call " + rest]
    if op == "ret":
        return ["  ret"]
    if op == "adrp":
        r, sym = [x.strip() for x in rest.split(",")]
        return ["  lea %s, [rip + %s]" % (reg(r), sym.replace("@PAGE", ""))]
    if op == "add" and "@PAGEOFF" in rest:
        return []
    if op == "mov":
        d, src = [x.strip() for x in rest.split(",")]
        dr = reg("x" + d[1:])
        if src.startswith("#"):
            return ["  mov %s, %s" % (dr, src[1:])]
        return ["  mov %s, %s" % (dr, reg(src))]
    raise SystemExit("portsrc: no x86 form of %r" % line)


def a64_line(line, target):
    s = line.strip()
    check_line("game/link", s, ("stp", "ldp", "mov", "b", "bl", "ret", "adrp", "add", "ldr"))
    if "@PAGE" in s:
        s = unquoted(s)
        s = re.sub(r'(?<![\w.$])L(trap\w*)', r'.L\1', s)
        if "@PAGEOFF" in s:
            return ["  " + re.sub(r'(\S+)@PAGEOFF', r':lo12:\1', s)]
        return ["  " + s.replace("@PAGE", "")]
    if s.startswith((".", "L")) or s.endswith(":"):
        return [directive(line, target)]
    return [re.sub(r'(?<![\w.$])L(trap\w*)', r'.L\1', unquoted(line))]


class Thunk:
    def __init__(self, name):
        self.name, self.target, self.called = name, None, False
        self.regs = {("x", i): [("x", i, k) for k in range(8)] for i in range(8)}
        self.regs.update({("d", i): [("d", i, k) for k in range(8)] for i in range(8)})
        self.written, self.stack, self.sret, self.saved, self.stores, self.frame = [], {}, None, None, [], 0

    def get(self, r):
        if r[1:] == "zr":
            return [None] * 8
        kind = "d" if r[0] in "sd" else "x"
        v = self.regs.get((kind, int(r[1:])), [None] * 8)
        return v[:4] + [None] * 4 if r[0] in "ws" else list(v)

    def put(self, r, v):
        kind = "d" if r[0] in "sd" else "x"
        n = int(r[1:])
        self.regs[(kind, n)] = (v[:4] + [None] * 4) if r[0] in "ws" else list(v)
        if n < 8 and (kind, n) not in self.written:
            self.written.append((kind, n))

    def check_sret(self):
        if self.sret is not None and (self.sret != 1 or self.written):
            raise SystemExit("portsrc: %s returns a struct by hidden pointer with other arguments" % self.name)

    def run(self, line):
        s = line.strip()
        op, _, rest = s.partition(" ")
        a = [x.strip() for x in rest.split(",")]
        if op.startswith(".cfi_") or op == ".p2align" or s == "ret":
            return
        if op == "ldp" and a[:2] == ["x29", "x30"]:
            return
        if self.called:
            if self.saved is not None and (s in ("ldr x0, [sp, #16]", "ldr x16, [x29, #16]", "mov x0, x16") or re.match(r'str x[01], \[x16, #\d+\]$', s)):
                if op == "str":
                    self.stores.append((a[0], int(re.search(r'#(\d+)\]', s)[1])))
                return
            if s in ("mov sp, x29", "add sp, sp, #%d" % self.frame) or re.match(r'sub sp, sp, #\d+$', s):
                return
            raise SystemExit("portsrc: unknown thunk instruction %r after the call in %s" % (s, self.name))
        if op == "stp" and a[:2] == ["x29", "x30"]:
            self.frame = int(re.search(r'#-(\d+)', s)[1])
        elif (op == "sub" and a[:2] == ["sp", "sp"]) or s in ("mov x29, sp", "mov sp, x29"):
            return
        elif op == "mov" and a[0] == "x8":
            self.sret = int(a[1][1:])
        elif op in ("mov", "fmov"):
            v = self.get(a[1])
            self.put(a[0], v)
        elif op == "ubfx":
            lo, w = int(a[2][1:]) // 8, int(a[3][1:]) // 8
            self.put(a[0], self.get(a[1])[lo:lo + w] + [None] * (8 - w))
        elif op == "bfi":
            lsb, w = int(a[2][1:]) // 8, int(a[3][1:]) // 8
            v = self.get(a[0])
            v[lsb:lsb + w] = self.get(a[1])[:w]
            self.put(a[0], v)
        elif op == "ldr" and "x29" in s and not self.called:
            off = int(re.search(r'#(\d+)\]', s)[1]) - self.frame
            n = 4 if a[0][0] == "w" else 8
            self.put(a[0], [("m", off // 8, off % 8 + k) for k in range(n)] + [None] * (8 - n))
        elif op == "str" and "[sp" in s and not self.called:
            off = int(re.search(r'#(\d+)\]', s)[1])
            if a[0][0] == "x" and off == 16 and self.sret is None and int(a[0][1:]) < 8:
                self.saved = int(a[0][1:])
                return
            v = self.get(a[0])
            for k in range(4 if a[0][0] == "w" else 8):
                self.stack[off + k] = v[k]
        elif op in ("b", "bl"):
            self.target, self.called = a[0], True
        else:
            raise SystemExit("portsrc: unknown thunk instruction %r in %s" % (s, self.name))


def pieces(v):
    out, k = [], 0
    while k < 8:
        if v[k] is None:
            k += 1
            continue
        kind, n, o = v[k]
        w = 1
        while k + w < 8 and v[k + w] == (kind, n, o + w):
            w += 1
        if w not in (4, 8):
            raise SystemExit("portsrc: thunk moves %d bytes" % w)
        out.append((k, kind, n, o, w))
        k += w
    return out


def thunk_sysv(t, sigs):
    regs = ARGS["elf-x86_64"]
    head = [".globl %s" % t.name, ".type %s, @function" % t.name, ".p2align 4", "%s:" % t.name, "  .cfi_startproc"]
    if t.sret is not None:
        return head + ["  xchg rdi, rsi", "  jmp %s" % t.target, "  .cfi_endproc"]
    if t.name in sigs:
        used = 0
        for c in sigs[t.name][1]:
            if c == "S" and used == 5:
                raise SystemExit("portsrc: %s splits a struct between registers and the stack" % t.name)
            used += 2 if c == "S" else 0 if c in "fd" else 1
    ints = {i: t.regs[("x", i)] for i in range(8) if ("x", i) in t.written}
    if 0 not in ints and t.saved is not None:
        ints[0] = [("x", 0, k) for k in range(8)]
    floats = {i: t.regs[("d", i)] for i in range(8) if ("d", i) in t.written}
    stack = {}
    for off, b in t.stack.items():
        stack.setdefault(8 + off // 8, [None] * 8)[off % 8] = b
    for i in list(ints):
        if i >= 6:
            stack[i] = ints.pop(i)
    nstack = (max(stack) - 5) if stack else 0
    area = (nstack * 8 + 15) // 16 * 16
    spill, out_i, out_f, keep = 0, 64 + 48, 64 + 48 + 64, 64 + 48 + 64 + 64
    size = (area + keep + 16 + 15) // 16 * 16
    body = prologue("elf-x86_64", size)
    base = area
    for i, r in enumerate(regs):
        body.append("  mov [rsp + %d], %s" % (base + spill + 64 + i * 8, r))
    for i in range(8):
        body.append("  movsd [rsp + %d], xmm%d" % (base + i * 8, i))

    def source(kind, n, o):
        if kind == "d":
            return "[rsp + %d]" % (base + n * 8 + o)
        idx = n if kind == "x" else 8 + n
        if idx < 6:
            return "[rsp + %d]" % (base + 64 + idx * 8 + o)
        return "[rbp + %d]" % (16 + (idx - 6) * 8 + o)

    def compose(v, dest):
        body.append("  xor eax, eax")
        body.append("  mov [rsp + %d], rax" % dest)
        for at, kind, n, o, w in pieces(v):
            body.append("  mov %s, %s" % ("eax" if w == 4 else "rax", source(kind, n, o)))
            body.append("  mov [rsp + %d], %s" % (dest + at, "eax" if w == 4 else "rax"))

    for i, v in ints.items():
        compose(v, base + out_i + i * 8)
    for i, v in floats.items():
        compose(v, base + out_f + i * 8)
    for i, v in stack.items():
        compose(v, (i - 6) * 8)
    if t.saved is not None:
        body += ["  mov rax, %s" % source("x", t.saved, 0), "  mov [rsp + %d], rax" % (base + keep)]
    for i, v in floats.items():
        body.append("  movsd xmm%d, [rsp + %d]" % (i, base + out_f + i * 8))
    for i in ints:
        body.append("  mov %s, [rsp + %d]" % (regs[i], base + out_i + i * 8))
    if t.saved is None and not stack:
        return head + body + ["  leave", "  .cfi_def_cfa rsp, 8", "  jmp %s" % t.target, "  .cfi_endproc"]
    body.append("  call %s" % t.target)
    if t.saved is not None:
        body.append("  mov rcx, [rsp + %d]" % (base + keep))
        for r, off in t.stores:
            if r[0] != "x":
                raise SystemExit("portsrc: float result thunk %s" % t.name)
            body.append("  mov [rcx + %d], %s" % (off, {"x0": "rax", "x1": "rdx"}[r]))
        body.append("  mov rax, rcx")
    return head + body + ["  leave", "  .cfi_def_cfa rsp, 8", "  ret", "  .cfi_endproc"]


def prologue(target, size):
    if target == "win64":
        return ["  push rbp", "  .seh_pushreg rbp", "  mov rbp, rsp", "  .seh_setframe rbp, 0", "  sub rsp, %d" % size, "  .seh_stackalloc %d" % size, "  .seh_endprologue"]
    return ["  push rbp", "  .cfi_def_cfa_offset 16", "  .cfi_offset rbp, -16", "  mov rbp, rsp", "  .cfi_def_cfa_register rbp", "  sub rsp, %d" % size]


def thunk_a64(t, lines):
    return [".globl %s" % t.name, ".type %s, %%function" % t.name, ".p2align 2", "%s:" % t.name] + [unquoted(l) for l in lines]


def split_functions(text):
    out, cur = [], None
    for line in text.split("\n"):
        s = line.strip()
        if s.startswith(".globl "):
            cur = [s.split()[1], []]
            out.append(cur)
        elif cur and s and not s.startswith(".p2align") and s != cur[0] + ":":
            cur[1].append(line)
        elif not cur and s not in ("", ".text") and not s.startswith(".p2align"):
            unknown("game/link", "unexpected line before the first function %r" % s)
    return out


def abithunks(text, target, sigs):
    out = [".text"]
    for name, lines in split_functions(text):
        t = Thunk(unquoted(name))
        for l in lines:
            t.run(unquoted(l))
        t.check_sret()
        if target == "elf-aarch64":
            out += thunk_a64(t, lines)
        elif target == "elf-x86_64":
            out += thunk_sysv(t, sigs)
        else:
            out += thunk_win64(t, sigs)
    return out


def thunk_win64(t, sigs):
    """Win64 gives integer and float arguments one shared position each, so the order of both signatures comes from link/signatures.tsv."""
    head = [".globl %s" % t.name, ".p2align 4", "%s:" % t.name]
    if t.sret is not None:
        return head + ["  xchg rcx, rdx", "  jmp %s" % t.target]
    if t.name not in sigs:
        raise SystemExit("portsrc: %s has no row in link/signatures.tsv (tools/thunksigs.py writes them)" % t.name)
    frame_head = [".globl %s" % t.name, ".p2align 4", ".seh_proc %s" % t.name, "%s:" % t.name]
    caller, callee, ret = sigs[t.name]
    if t.saved is not None and ret == "16":
        return head + ["  xchg rcx, rdx", "  jmp %s" % t.target]
    where, x, d = {}, 0, 0
    for pos, c in enumerate(caller):
        if c == "f" or c == "d":
            where[("d", d)] = (pos, None)
            d += 1
        elif c == "S":
            where[("x", x)], where[("x", x + 1)] = (pos, 0), (pos, 8)
            x += 2
        else:
            where[("x", x)] = (pos, None)
            x += 1
    regs, frame = ARGS["win64"], 32 + max(len(callee) - 4, 0) * 8
    out_at, keep = frame, frame + len(callee) * 8
    copies = (keep + 8 + 15) // 16 * 16
    size = copies + callee.count("S") * 16
    body = prologue("win64", size)
    for i, r in enumerate(regs):
        body.append("  mov [rbp + %d], %s" % (16 + i * 8, r))
    for i, c in enumerate(caller[:4]):
        if c in "fd":
            body.append("  movsd [rbp + %d], xmm%d" % (16 + i * 8, i))

    def load(dst, kind, n, o):
        key = ("x", 8 + n) if kind == "m" else (kind, n)
        pos, part = where[key]
        if part is None:
            body.append("  mov %s, [rbp + %d]" % (dst, 16 + pos * 8 + o))
        else:
            body.append("  mov r10, [rbp + %d]" % (16 + pos * 8))
            body.append("  mov %s, [r10 + %d]" % (dst, part + o))

    def compose(v, dest):
        body.extend(["  xor eax, eax", "  mov [rsp + %d], rax" % dest])
        for at, kind, n, o, w in pieces(v):
            r = "eax" if w == 4 else "rax"
            load(r, kind, n, o)
            body.append("  mov [rsp + %d], %s" % (dest + at, r))

    def arg(n):
        return t.regs[("x", n)] if n < 8 else [t.stack.get((n - 8) * 8 + k) for k in range(8)]

    x = d = s = 0
    for pos, c in enumerate(callee):
        dest = out_at + pos * 8
        if c in "fd":
            compose(t.regs[("d", d)], dest)
            d += 1
        elif c == "S":
            at = copies + s * 16
            compose(arg(x), at)
            compose(arg(x + 1), at + 8)
            body.extend(["  lea rax, [rsp + %d]" % at, "  mov [rsp + %d], rax" % dest])
            x, s = x + 2, s + 1
        else:
            compose(arg(x), dest)
            x += 1
    if t.saved is not None:
        load("rax", "x", t.saved, 0)
        body.append("  mov [rsp + %d], rax" % keep)
    for pos in range(4, len(callee)):
        body += ["  mov rax, [rsp + %d]" % (out_at + pos * 8), "  mov [rsp + %d], rax" % (32 + (pos - 4) * 8)]
    for pos, c in enumerate(callee[:4]):
        body.append(("  movsd xmm%d, [rsp + %d]" % (pos, out_at + pos * 8)) if c in "fd" else "  mov %s, [rsp + %d]" % (regs[pos], out_at + pos * 8))
    if t.saved is None and len(callee) <= 4 and "S" not in callee:
        return frame_head + body + ["  add rsp, %d" % size, "  pop rbp", "  jmp %s" % t.target, "  .seh_endproc"]
    body.append("  call %s" % t.target)
    if t.saved is not None:
        if t.stores not in ([], [("x0", 0)]):
            raise SystemExit("portsrc: %s returns more than one register on win64" % t.name)
        body += ["  mov rcx, [rsp + %d]" % keep] + (["  mov [rcx], rax"] if t.stores else []) + ["  mov rax, rcx"]
    return frame_head + body + ["  add rsp, %d" % size, "  pop rbp", "  ret", "  .seh_endproc"]


def thisret(text, target):
    out = [".text"]
    for name, lines in split_functions(text):
        sym = unquoted(name)
        body = [l.strip() for l in lines if not l.strip().startswith(".cfi_")]
        if len(body) != 7 or not body[3].startswith("bl ") or body[:3] + body[4:] != ["stp x29, x30, [sp, #-32]!", "mov x29, sp", "str x0, [sp, #16]", "ldr x0, [sp, #16]", "ldp x29, x30, [sp], #32", "ret"]:
            unknown("game/link/thisret.s", "%s does not have the expected body" % sym)
        callee = unquoted(body[3].split()[1])
        out += [".globl %s" % sym] + ([] if target == "win64" else [".type %s, %s" % (sym, "%function" if target == "elf-aarch64" else "@function")])
        out += [".p2align 4"] + ([".seh_proc %s" % sym] if target == "win64" else []) + ["%s:" % sym]
        if target == "elf-aarch64":
            out += [unquoted(l) for l in lines]
        elif target == "elf-x86_64":
            out += ["  .cfi_startproc", "  push rdi", "  .cfi_adjust_cfa_offset 8", "  call %s" % callee, "  pop rax", "  .cfi_adjust_cfa_offset -8", "  ret", "  .cfi_endproc"]
        else:
            out += prologue(target, 80) + ["  mov [rbp - 8], rcx"]
            for k in range(4):
                out += ["  mov rax, [rbp + %d]" % (48 + k * 8), "  mov [rsp + %d], rax" % (32 + k * 8)]
            out += ["  call %s" % callee, "  mov rax, [rbp - 8]", "  add rsp, 80", "  pop rbp", "  ret", "  .seh_endproc"]
    return out


def signatures(link):
    path = os.path.join(link, "signatures.tsv")
    if not os.path.exists(path):
        return {}
    rows = [l.split("\t") for l in open(path).read().split("\n") if l and not l.startswith("#")]
    return {unquoted(r[0]): (r[1], r[2], r[3]) for r in rows}


def assembly(rel, text, target, sigs):
    name = os.path.basename(rel)
    if os.path.dirname(rel) != os.path.join("game", "link") or name not in ASMFILES:
        unknown(rel, "unknown assembly file")
    x86 = target != "elf-aarch64"
    if name == "abithunks.s":
        out = abithunks(text, target, sigs)
    elif name == "thisret.s":
        out = thisret(text, target)
    else:
        out = []
        for line in text.split("\n"):
            out += x86_line(line, target) if x86 else a64_line(line, target)
    if x86:
        out.insert(0, ".intel_syntax noprefix")
    if target != "win64":
        out.append('.section .note.GNU-stack,"",%progbits' if target == "elf-aarch64" else '.section .note.GNU-stack,"",@progbits')
    return "\n".join(out) + "\n"


def asm_string(m, target):
    body = "".join(STRLIT.findall(m[1]))
    lines = []
    for line in body.split("\\n"):
        line = line.replace("\\t", " ")
        if target != "elf-aarch64" and re.match(r'\s*b _', line):
            line = line.replace("b ", "jmp ", 1)
        lines.append(directive(line, target) if line.strip() else line)
    if not any(lines):
        return ""
    return "__asm__(\n" + "".join('"%s\\n"\n' % l.replace('"', '\\"').replace('\\\\"', '\\"') for l in lines if l) + ");"


INLINE = [
    (re.compile(r'__asm__\("ldur %0, \[%1, #-(\d+)\]" : "=r"\((\w+)\) : "r"\(\(unsigned long\)(\w+)\)(?: : "memory")?\);'), r'\2 = *(const volatile unsigned long *)((const char *)\3 - \1);'),
    (re.compile(r'__asm__\("sub %0, %1, #(\d+)" : "=r"\((\w+)\) : "r"\(\(unsigned long\)(\w+)\)\);'), r'\2 = (unsigned long)\3 - \1;'),
    (re.compile(r'__asm__\("madd %0, %1, %2, %3" : "=r"\((\w+)\) : "r"\((\w+)\), "r"\((\w+)\), "r"\(\(unsigned long\)(\w+)\)\);'), r'\1 = \2 * \3 + (unsigned long)\4;'),
]


def check_code(rel, text):
    for m in TOKEN.finditer(text):
        if not m[1]:
            continue
        at = m.start()
        where = "%s:%d" % (rel, text.count("\n", 0, at) + 1)
        if MACHO_LABEL.match(text, at) or MSVC_LABEL.match(text, at):
            continue
        if any(rx.match(text, at) for rx, _ in INLINE):
            continue
        module = ASMSTRING.match(text, at)
        if module:
            for line in "".join(STRLIT.findall(module[1])).split("\\n"):
                check_line(where, line.replace("\\t", " "), ("b",))
            continue
        unknown(where, "unknown asm form %r" % text[at:at + 90].split("\n")[0])


def code(rel, text, target):
    if "asm" not in text:
        return text
    check_code(rel, text)
    text = LABEL.sub(r'\1', text)
    text = ASMSTRING.sub(lambda m: asm_string(m, target) if re.search(r'\.globl|\.section|\.weak', m[1]) else m[0], text)
    if target != "elf-aarch64":
        for rx, to in INLINE:
            text = rx.sub(to, text)
    return text


def template(rel, text, target):
    out = []
    for n, line in enumerate(text.split("\n"), 1):
        where = "%s:%d" % (rel, n)
        if line in ("", "__asm__(", ");") or re.match(r'@(?:z\d+|[0-9a-f]+:\d+)(?: (?:z\d+|[0-9a-f]+:\d+))*$', line):
            out.append(line)
            continue
        m = re.match(r'"((?:[^"\\]|\\.)*)\\n"$', line)
        if not m:
            unknown(where, "unknown template line %r" % line[:90])
        check_line(where, m[1], ())
        new = directive(m[1], target)
        if new == ".data":
            new = '.section .data,"%s"' % ("dw" if target == "win64" else "aw")
        out.append('"%s\\n"' % new.replace('"', '\\"') if new != m[1] else line)
    return "\n".join(out)


def walk(repo):
    for top in TREES:
        p = os.path.join(repo, top)
        if os.path.isfile(p):
            yield top
        for d, dirs, files in os.walk(p):
            dirs[:] = sorted(x for x in dirs if x != "__pycache__" and not x.startswith("build"))
            for f in sorted(files):
                yield os.path.relpath(os.path.join(d, f), repo)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("repo")
    ap.add_argument("out")
    ap.add_argument("--target", required=True, choices=("elf-x86_64", "elf-aarch64", "win64"))
    a = ap.parse_args()
    sigs = signatures(os.path.join(a.repo, "game", "link"))
    kept = set()
    for rel in walk(a.repo):
        with open(os.path.join(a.repo, rel), "rb") as fh:
            data = fh.read()
        text = data.decode("latin-1")
        if rel.startswith(AS_IS):
            pass
        elif rel.endswith((".s", ".S", ".asm")):
            text = assembly(rel, text, a.target, sigs)
        elif rel.endswith(".cpp.in"):
            text = template(rel, text, a.target)
        elif rel.endswith(CODE):
            text = code(rel, text, a.target)
        data = text.encode("latin-1")
        dst = os.path.join(a.out, rel)
        kept.add(rel)
        if os.path.exists(dst):
            with open(dst, "rb") as fh:
                if fh.read() == data:
                    continue
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        with open(dst, "wb") as fh:
            fh.write(data)
    for rel in list(walk(a.out)):
        if rel not in kept:
            os.remove(os.path.join(a.out, rel))
    return 0


if __name__ == "__main__":
    sys.exit(main())
