#!/usr/bin/env python3
"""Pack a mod's whole game archives as changes against the player's own, so the game itself is never handed out.

    python3 tools/lompack.py make --original DIR [--original DIR ...] --mod DIR --id ID --name NAME
        --author WHO --version N [--site URL] [--files DIR] [--doc FILE ...] [--conflicts ID ...]
        --out FILE.lompack
    python3 tools/lompack.py check FILE.lompack --original DIR --mod DIR

Each --original is an unmodded game folder; only members that are the same in all of them are used as the base, so
one package serves every edition given. Needs the `zstd` program. Only counts and sizes are printed.

--files adds the mod's own loose files (maps, say): DIR/map/x.scn is read by the game as map\\x.scn while the mod is on.
--doc adds a file for the player to read; the game ignores it. Both are copied whole, so give only the mod's own work.

The package is a stored zip: mod.ini, and for each changed archive X.mpq the files recipe/X.mpq.rcp and
recipe/X.mpq.zst. A recipe is little endian:

    "LOMR" u32 version=1, sector_shift, slots, entries, sources, base_size, target_size
    sources: u16 length, name, u32 size, sha256           the base is these members joined in this order
    entries: u8 kind, u32 name1, name2, u16 locale, platform, u32 flags, at, size, packed, sha256
    slots:   u32 entry number, or 0xFFFFFFFF empty, 0xFFFFFFFE deleted

Kinds: 0 the content of source `at`; 1 `size` bytes at `at` of the unpacked zstd file; 2 the player's stored block
with these two name hashes; 3 a stored block at `at` of the unpacked zstd file. `sha256` is of the content, or of the
stored block for kinds 2 and 3. `flags` and `packed` matter only for stored blocks.
"""
import argparse
import hashlib
import io
import pathlib
import struct
import subprocess
import sys
import tempfile
import zipfile

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import mpq_read

ARCHIVES = ("gs.mpq", "pic.mpq", "imp.mpq", "sndfx.mpq", "special.mpq")
EMPTY, DELETED = 0xFFFFFFFF, 0xFFFFFFFE
FROM_SOURCE, FROM_DELTA, PLAYER_STORED, DELTA_STORED = range(4)
HEAD = struct.Struct("<4sIIIIIII")
ENTRY = struct.Struct("<BIIHHIIII32s")
WINDOW = "--long=31"


class PackError(Exception):
    pass


def find(folder, name):
    for child in pathlib.Path(folder).iterdir():
        if child.name.lower() == name:
            return child
    return None


def names_of(archives, extra):
    names = {}
    for archive in archives:
        for name in archive.listfile() + ["(listfile)", "(attributes)"]:
            names.setdefault(name.lower(), name)
    for name in extra:
        names.setdefault(name.lower(), name)
    return names


def content(archive, name):
    block = archive._block_index(name)
    if block is None or block >= len(archive.blocks):
        return None
    _, _, size, flags = archive.blocks[block]
    if not flags & mpq_read.FLAG_EXISTS:
        return None
    return b"" if size == 0 else archive.read(name)


def stored(archive, block):
    offset, packed, size, flags = archive.blocks[block]
    raw = archive.data[offset:offset + packed]
    if len(raw) != packed:
        raise PackError("an entry runs past the end of its archive")
    return raw, size, flags


def slots_of(archive):
    """Each hash slot with a usable block: (slot, hash row)."""
    for slot, row in enumerate(archive.hashes):
        block = row[4]
        if block < len(archive.blocks) and archive.blocks[block][3] & mpq_read.FLAG_EXISTS:
            yield slot, row


def make_recipe(originals, mod, extra_names):
    """(recipe bytes, base bytes, target bytes, counts) for one archive."""
    names = names_of(originals + [mod], extra_names)
    base = {}
    for low in sorted(names):
        found = [content(archive, names[low]) for archive in originals]
        if found[0] is not None and all(other == found[0] for other in found):
            base[low] = found[0]
    sources = list(base)
    by_content = {}
    for number, low in enumerate(sources):
        by_content.setdefault(base[low], number)

    by_slot = {}
    for low, name in names.items():
        block = mod._block_index(name)
        if block is not None:
            by_slot.setdefault(block, name)
    # A block an original stores under the same two name hashes can be copied without knowing its name.
    player = []
    for archive in originals:
        player.append({(row[0], row[1]): stored(archive, row[4]) for _, row in slots_of(archive)})

    target = io.BytesIO()
    placed = {}
    entries, slots = [], [DELETED if row[4] == DELETED else EMPTY for row in mod.hashes]
    counts = dict.fromkeys(("from_base", "from_delta", "copied_stored", "carried_stored"), 0)
    for slot, (name1, name2, locale, platform, block) in slots_of(mod):
        name = by_slot.get(block)
        if name is not None:
            data = content(mod, name)
            digest = hashlib.sha256(data).digest()
            flags, packed = 0, len(data)
            if data in by_content:
                kind, at = FROM_SOURCE, by_content[data]
                counts["from_base"] += 1
            else:
                kind = FROM_DELTA
                if data not in placed:
                    placed[data] = target.tell()
                    target.write(data)
                at = placed[data]
                counts["from_delta"] += 1
            size = len(data)
        else:
            raw, size, flags = stored(mod, block)
            if flags & mpq_read.FLAG_FIX_KEY:
                raise PackError("an entry with no known name is locked to its position; give its name with --names")
            digest, packed = hashlib.sha256(raw).digest(), len(raw)
            if all(have.get((name1, name2)) == (raw, size, flags) for have in player):
                kind, at = PLAYER_STORED, 0
                counts["copied_stored"] += 1
            else:
                kind, at = DELTA_STORED, target.tell()
                target.write(raw)
                counts["carried_stored"] += 1
        slots[slot] = len(entries)
        entries.append(ENTRY.pack(kind, name1, name2, locale, platform, flags, at, size, packed, digest))

    joined = b"".join(base[low] for low in sources)
    shift = mod.sector_size.bit_length() - 10
    out = io.BytesIO()
    out.write(HEAD.pack(b"LOMR", 1, shift, len(slots), len(entries), len(sources), len(joined), target.tell()))
    for low in sources:
        raw_name = names[low].encode("latin-1")
        out.write(struct.pack("<H", len(raw_name)) + raw_name)
        out.write(struct.pack("<I", len(base[low])) + hashlib.sha256(base[low]).digest())
    out.write(b"".join(entries))
    out.write(struct.pack("<%dI" % len(slots), *slots))
    counts.update(entries=len(entries), base_members=len(sources))
    return out.getvalue(), joined, target.getvalue(), counts


def zstd(args, work, base, data):
    (work / "base").write_bytes(base)
    (work / "in").write_bytes(data)
    subprocess.run(["zstd", "-q", "-f", WINDOW, "--patch-from=" + str(work / "base"), *args,
                    str(work / "in"), "-o", str(work / "out")], check=True)
    return (work / "out").read_bytes()


def add(package, name, data):
    info = zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0))
    info.external_attr = 0o100644 << 16
    package.writestr(info, data, zipfile.ZIP_STORED)


def mod_ini(args):
    fields = [("format", "1"), ("id", args.id), ("name", args.name), ("version", args.version),
              ("author", args.author), ("kind", "total")]
    if args.conflicts:
        fields.append(("conflicts", ", ".join(args.conflicts)))
    if args.site:
        fields.append(("description", "Made by %s. %s" % (args.author, args.site)))
    for key, value in fields:
        if "\n" in value or "\r" in value:
            raise PackError("%s must be one line" % key)
    return "".join("%s=%s\n" % field for field in fields).encode()


def extra_names(args):
    if not args.names:
        return []
    return [line.strip() for line in pathlib.Path(args.names).read_text("latin-1").splitlines() if line.strip()]


def whole_files(args):
    """(name in the package, file) for what --files and --doc add."""
    found = []
    if args.files:
        root = pathlib.Path(args.files)
        if not root.is_dir():
            raise PackError("--files is not a folder")
        for path in sorted(root.rglob("*")):
            if path.is_symlink():
                raise PackError("a link cannot be packed")
            if path.is_file() and not any(part.startswith(".") for part in path.relative_to(root).parts):
                if path.suffix.lower() in (".mpq", ".exe", ".dll"):
                    raise PackError("a %s file cannot be a loose file" % path.suffix.lower())
                found.append(("files/" + path.relative_to(root).as_posix(), path))
    for doc in args.doc or []:
        path = pathlib.Path(doc)
        if path.name.lower() == "mod.ini" or path.suffix.lower() in (".mpq", ".exe", ".dll"):
            raise PackError("that cannot be a --doc file")
        found.append((path.name, path))
    return found


def make(args):
    made = io.BytesIO()
    with zipfile.ZipFile(made, "w") as package, tempfile.TemporaryDirectory(prefix="lompack-") as temp:
        add(package, "mod.ini", mod_ini(args))
        changed = 0
        for name in ARCHIVES:
            theirs = find(args.mod, name)
            if theirs is None:
                continue
            paths = [find(folder, name) for folder in args.original]
            if None in paths:
                raise PackError("an original folder has no " + name)
            if theirs.read_bytes() == paths[0].read_bytes():
                continue
            originals = [mpq_read.Archive(path) for path in paths]
            recipe, base, target, counts = make_recipe(originals, mpq_read.Archive(theirs), extra_names(args))
            delta = zstd(["-19"], pathlib.Path(temp), base, target)
            add(package, "recipe/%s.rcp" % name, recipe)
            add(package, "recipe/%s.zst" % name, delta)
            changed += 1
            print(name, " ".join("%s=%d" % item for item in sorted(counts.items())),
                  "recipe=%d delta=%d" % (len(recipe), len(delta)))
        if not changed:
            raise PackError("no archive differs from the original")
        extra = whole_files(args)
        for name, path in extra:
            add(package, name, path.read_bytes())
        if extra:
            print("whole files=%d bytes=%d" % (len(extra), sum(path.stat().st_size for _, path in extra)))
    data = made.getvalue()
    pathlib.Path(args.out).write_bytes(data)
    print("%s: %d bytes, sha256 %s" % (args.out, len(data), hashlib.sha256(data).hexdigest()))


def read_recipe(recipe):
    stream = io.BytesIO(recipe)

    def take(n):
        data = stream.read(n)
        if len(data) != n:
            raise PackError("the recipe ends early")
        return data

    magic, version, _, n_slots, n_entries, n_sources, base_size, target_size = HEAD.unpack(take(HEAD.size))
    if magic != b"LOMR" or version != 1:
        raise PackError("not a recipe of this version")
    sources = []
    for _ in range(n_sources):
        name = take(struct.unpack("<H", take(2))[0]).decode("latin-1")
        sources.append((name, struct.unpack("<I", take(4))[0], take(32)))
    entries = [ENTRY.unpack(take(ENTRY.size)) for _ in range(n_entries)]
    slots = struct.unpack("<%dI" % n_slots, take(4 * n_slots))
    return sources, entries, slots, base_size, target_size


def check(args):
    """Rebuilds every entry from the package and the originals and compares it with the mod's own archives."""
    with zipfile.ZipFile(args.package) as package, tempfile.TemporaryDirectory(prefix="lompack-") as temp:
        differences = 0
        for member in package.namelist():
            if not member.endswith(".rcp"):
                continue
            name = member[len("recipe/"):-len(".rcp")]
            if name not in ARCHIVES:
                raise PackError("unknown archive in the package")
            original = mpq_read.Archive(find(args.original[0], name))
            theirs = mpq_read.Archive(find(args.mod, name))
            sources, entries, slots, base_size, target_size = read_recipe(package.read(member))
            base = []
            for source, size, digest in sources:
                data = content(original, source)
                if data is None or len(data) != size or hashlib.sha256(data).digest() != digest:
                    raise PackError("the original folder is not one this package was made for")
                base.append(data)
            joined = b"".join(base)
            target = zstd(["-d"], pathlib.Path(temp), joined, package.read("recipe/%s.zst" % name))
            if len(joined) != base_size or len(target) != target_size:
                raise PackError("the delta does not unpack to the size the recipe gives")
            have = {(row[0], row[1]): stored(original, row[4])[0] for _, row in slots_of(original)}
            made = {}
            for slot, number in enumerate(slots):
                if number >= DELETED:
                    continue
                kind, name1, name2, locale, platform, _, at, size, packed, digest = entries[number]
                if kind == FROM_SOURCE:
                    data = base[at]
                elif kind == FROM_DELTA:
                    data = target[at:at + size]
                elif kind == PLAYER_STORED:
                    data = have[(name1, name2)]
                else:
                    data = target[at:at + packed]
                made[slot] = (name1, name2, locale, platform, hashlib.sha256(data).digest() == digest, digest)
            real = {slot: row for slot, row in slots_of(theirs)}
            differences += len(set(real) ^ set(made))
            names = {}
            for low in names_of([original, theirs], extra_names(args)).values():
                block = theirs._block_index(low)
                if block is not None:
                    names.setdefault(block, low)
            for slot in set(real) & set(made):
                row, (name1, name2, locale, platform, sound, digest) = real[slot], made[slot]
                block = row[4]
                expected = content(theirs, names[block]) if block in names else stored(theirs, block)[0]
                differences += not (sound and row[:4] == (name1, name2, locale, platform)
                                    and hashlib.sha256(expected).digest() == digest)
            print(name, "entries", len(made), "of", len(real))
    if differences:
        raise PackError("%d entries differ from the mod folder" % differences)
    print("no differences")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    commands = parser.add_subparsers(dest="command", required=True)
    maker = commands.add_parser("make")
    for flag in ("--mod", "--id", "--name", "--author", "--version", "--out"):
        maker.add_argument(flag, required=True)
    maker.add_argument("--site")
    maker.add_argument("--files")
    maker.add_argument("--conflicts", action="append")
    maker.add_argument("--doc", action="append")
    checker = commands.add_parser("check")
    checker.add_argument("package")
    checker.add_argument("--mod", required=True)
    for sub in (maker, checker):
        sub.add_argument("--original", action="append", required=True)
        sub.add_argument("--names", help="more member names, one per line")
    args = parser.parse_args(argv)
    try:
        (make if args.command == "make" else check)(args)
    except (PackError, mpq_read.MpqError, OSError, subprocess.CalledProcessError, zipfile.BadZipFile) as error:
        print("lompack:", error, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
