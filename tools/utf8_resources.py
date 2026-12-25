#!/usr/bin/env python3
"""Check CtP2 text assets or replay a byte-only migration from a Git tree.

Run at the repository root with Python 3.9+. Without arguments check the
current tracked resources for strict UTF-8. To reproduce the conversion on
a clean checkout, pass --from-tree HEAD --write, then --from-tree HEAD to
verify. With --to-tree compare to a committed migration, independent of
later edits. Use --check PATH to validate a translation before installation.
No normalisation, newline translation or BOM insertion.
"""
import argparse
import collections
import hashlib
import io
import pathlib
import subprocess
import sys

SUFFIXES = {".txt", ".ldl", ".slc"}
PAGES = {"polish": "cp1250", "czech": "cp1250", "russian": "cp1251",
         "chinese": "gbk", "japanese": "cp932"}
# These files already used UTF-8, including some translated comments.
ALREADY_UTF8 = {
    "ctp2_data/default/" + name for name in (
        "FontCharset.txt", "aidata/BuildListSequences.txt", "aidata/BuildingBuildLists.txt",
        "aidata/Goals.txt", "aidata/strategies.txt", "gamedata/Language.txt",
        "gamedata/concepticon.txt", "uidata/layouts/citystatus.ldl",
        "uidata/layouts/citywindow.ldl", "uidata/layouts/controlpanel.ldl",
        "uidata/layouts/editqueue.ldl", "uidata/layouts/scenarioeditor.ldl",
    )
} | {"ctp2_data/english/gamedata/ldl_str.txt"}


def git(*args):
    return subprocess.check_output(["git", *args])


def resources(raw):
    for name in raw.decode("utf-8").split("\0"):
        if pathlib.PurePosixPath(name).suffix.lower() in SUFFIXES:
            yield name


def transcode(name, data):
    if data.isascii():
        return "ascii", data
    encoding = next((PAGES[part] for part in name.split("/") if part in PAGES), "cp1252")
    if name in ALREADY_UTF8:
        encoding = "utf-8"

    # Three Asian files contain a Western author credit in comment lines.
    # U+00FC followed by 'h' even forms a valid, unrelated GBK character.
    parts = []
    for line in data.split(b"\n"):
        page = encoding
        if encoding in ("cp932", "gbk") and b"G\xfchmann" in line:
            if not line.lstrip().startswith(b"#"):
                raise ValueError("unexpected mixed encoding outside a comment")
            page = "cp1252"
        text = line.decode(page)
        if text.encode(page) != line:
            raise ValueError("source bytes do not round-trip")
        parts.append(text.encode("utf-8"))
    return encoding, b"\n".join(parts)


def check(name, data):
    try:
        data.decode("utf-8")
    except UnicodeDecodeError as exc:
        line = data.count(b"\n", 0, exc.start) + 1
        raise ValueError(f"line {line}, byte {exc.start + 1}: invalid UTF-8") from exc
    if data.startswith(b"\xef\xbb\xbf"):
        raise ValueError("line 1: remove the UTF-8 byte order mark")
    for value in (b"\0", b"\x1a"):
        at = data.find(value)
        if at != -1:
            line = data.count(b"\n", 0, at) + 1
            raise ValueError(f"line {line}: embedded NUL or SUB")


def tree_files(ref, names, roots):
    tree = git("rev-parse", "--verify", ref + "^{tree}").decode().strip()
    if names != sorted(resources(git("ls-tree", "-r", "--name-only", "-z", tree, *roots))):
        raise ValueError(f"resource list differs from {ref}")
    batch = "".join(tree + ":" + name + "\n" for name in names)
    blobs = io.BytesIO(subprocess.check_output(
        ["git", "cat-file", "--batch"], input=batch.encode("utf-8")))
    for name in names:
        size = int(blobs.readline().split()[-1])
        data = blobs.read(size)
        if blobs.read(1) != b"\n":
            raise ValueError(f"{name}: incomplete Git object")
        yield data


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--from-tree", metavar="COMMIT")
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--manifest", action="store_true")
    parser.add_argument("--to-tree", metavar="COMMIT")
    parser.add_argument("--check", type=pathlib.Path, metavar="PATH")
    args = parser.parse_args()
    if args.check:
        if args.write or args.from_tree or args.to_tree or args.manifest:
            parser.error("--check cannot be combined with conversion options")
        paths = ([args.check] if args.check.is_file() else
                 sorted(p for p in args.check.rglob("*")
                        if p.is_file() and p.suffix.lower() in SUFFIXES))
        if not paths:
            parser.error("no text resources")
        for path in paths:
            try:
                check(path, path.read_bytes())
            except ValueError as exc:
                parser.error(f"{path}: {exc}")
        print(f"{len(paths)} files checked")
        return
    if args.to_tree and (not args.from_tree or args.write):
        parser.error("--to-tree requires --from-tree and read-only mode")
    if args.write and not args.from_tree:
        parser.error("--write requires --from-tree")
    roots = ["--", "ctp2_data", "Scenarios"]
    names = sorted(resources(git("ls-files", "-z", *roots)))
    if not names:
        parser.error("run at the repository root")
    pending = {}
    counts = collections.Counter()
    if args.from_tree:
        before = tree_files(args.from_tree, names, roots)
    if args.to_tree:
        after = tree_files(args.to_tree, names, roots)
    for name in names:
        path = pathlib.Path(name)
        try:
            if args.to_tree:
                data = next(after)
            else:
                if path.resolve() != pathlib.Path.cwd().resolve() / path:
                    parser.error(f"{name}: unexpected link")
                data = path.read_bytes()
            if args.from_tree:
                source = next(before)
                page, expected = transcode(name, source)
                check(name, expected)
                if data != expected:
                    if not args.write or data != source:
                        parser.error(f"{name}: differs from the expected bytes")
                    pending[path] = expected
                counts[page] += 1
                if args.manifest:
                    print(name, page, hashlib.sha256(source).hexdigest(),
                          hashlib.sha256(expected).hexdigest(), sep="\t")
            else:
                check(name, data)
        except ValueError as exc:
            parser.error(f"{name}: {exc}")
    for path, data in pending.items():
        path.write_bytes(data)
    print(f"{len(names)} files checked, {len(pending)} converted, {dict(counts)}",
          file=sys.stderr)


if __name__ == "__main__":
    main()
