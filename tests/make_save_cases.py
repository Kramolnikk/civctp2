#!/usr/bin/env python3
"""Make independent load-error fixtures from a local UTF-8 save.

Use an ordinary single-player save from this build and a new output directory.
Keep the original. Each copy must be refused without exiting the game. A failure
of the outer stream must also leave an already running game playable.
"""
import argparse
from pathlib import Path
import struct
import zlib


def split_save(data):
    if data[:8] not in (b"CTPU466\0", b"CTPU467\0"):
        raise ValueError("expected an unmodified CTPU4 save")
    # Preview sizes and player labels make the size pair's offset variable.
    pos = data.find(b"\x78", 16)
    while pos >= 0:
        raw, packed = struct.unpack_from("<II", data, pos - 8)
        if packed == len(data) - pos:
            decoder = zlib.decompressobj()
            body = decoder.decompress(data[pos:])
            if (decoder.eof and not decoder.unused_data and
                    len(body) == raw and raw > 18 * 4):
                return data[:pos - 8], body, data[pos:]
        pos = data.find(b"\x78", pos + 1)
    raise ValueError("no complete game stream")


def cases(data):
    header, body, packed = split_save(data)

    def wrap(raw):
        compressed = zlib.compress(raw)
        return header + struct.pack("<II", len(raw), len(compressed)) + compressed

    yield "cut", data[:-4]
    yield "inflate", data[:-1] + bytes([data[-1] ^ 1])
    yield "version", wrap(bytes([body[0] ^ 1]) + body[1:])
    yield "header", header
    yield "short", wrap(body[:65])
    yield "extra", data + b"extra"
    yield "extra_in", data[:-len(packed) - 4] + struct.pack("<I", len(packed) + 5) + packed + b"extra"
    yield "count", header + struct.pack("<II", len(body) + 4, len(packed)) + packed


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("save", type=Path)
    parser.add_argument("output", type=Path, help="directory that does not exist yet")
    args = parser.parse_args()
    fixtures = list(cases(args.save.read_bytes()))
    args.output.mkdir()
    for name, copy in fixtures:
        with (args.output / (name + ".ctp")).open("xb") as target:
            target.write(copy)


if __name__ == "__main__":
    main()
