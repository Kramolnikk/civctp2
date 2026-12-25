# Preparing the four stock scenarios

Run Python 3.9 or later from this checkout. Supply a local installation with
the four original templates, icons and English text tables. The last path
must be new. Its parent must already exist.

```sh
python tools/stock_scenarios/prepare.py /games/ctp2 /staging/Scenarios
python tests/stock_scenarios_test.py --game /games/ctp2
```

Use the four output folders alongside the other packs in an isolated UTF-8
installation. Keep the original game and any personal scenarios separately.
The converter never edits an installation or merges into an existing directory.
It verifies all four original files before writing. A failed disk write can
leave an incomplete output directory. Discard that copy and use a new path.

An additional installation can supply localized calendars. For example, with
English dates in the first copy and German dates in the second, run

```sh
python tools/stock_scenarios/prepare.py /games/english /staging/Scenarios --calendar german=/games/german
```

The stock text encoding defaults to Windows-1252. Use `--encoding` to specify
another encoding for **input** text. The game reads UTF-8. Shared
`packlist.txt` controls membership. Each saved game identifies its scenario
by `pack/scenNNNN`. An optional language directory can provide the first two
lines of `packlist.txt` or `scenario.txt`, and the scenario's own language
directory can provide `turnlength.txt`. A missing or invalid translation
falls back to the shared file as a whole.

The scenario's default dictionary supplies English dialogue where there
is no localized file. For names and library labels it supplies only the
scenario overrides and old identifiers missing from the current base.
The existing StringDB pass then reads ordinary entries in the selected
language. Local unit lists keep their order. When a scenario relies on
the common list, only entries for unit types absent from its own database
are omitted. A local list missing a group required by current strategies
gets that group from the common file. No base rule files are written.

## Scope of the migration

The tool accepts the original CTP0063 files for World Maps, Nuclear Détente,
The Magnificent Samurai and Alexander the Great. It cannot convert custom
saves, modified scenarios, or arbitrary earlier formats. It does not include
the original templates or artwork. The game itself reads only its current
UTF-8 save family.

`fields.json` binds each SHA-256 digest to field positions observed when
loading that exact file with the old Win32 reader. Positions start at byte
zero of the inflated archive. The script tuple stores the start, end and
named string count. The agreement pair stores the start and record count.
The remaining positions identify fields by type. The tests compare the
inflated output against streams that were loaded and saved again in the
game, so changes in zlib compression do not affect the test.

The migration preserves literal city and leader names and converts numbered
stock armies to ordinals. It keeps the custom army name. It adds the absent
version 64–66 fields, clears the inactive research prompt and stores string
keys for script variables, buttons and AI states. The retired script binding
`LEAVE_OUR_LANDS_BROKEN_BY_YOU` is left unbound. The game reloads the
installed scripts on template start. One threat and one negotiation carry
obsolete numerical references to optional display text. Those captions are
left unset. Both records retain their gameplay data.
