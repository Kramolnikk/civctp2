# Select a character set for Windows fonts

`FontCharset` selects the character set for Windows fonts and native text fields. It helps display text in legacy encodings but does not transcode game files.

## Configuration

1. Close the game.
2. Add a setting such as `FontCharset=windows-1251` for Cyrillic to `ctp2_program/ctp/userprofile.txt`.
3. Launch the game. The selected font must contain the required glyphs.

If the setting is missing, saving the profile adds `auto`. The reference file `ctp2_data/default/FontCharset.txt` describes the option.

| Value | Behavior |
|---|---|
| `auto` | Selects the character set from the Windows system ANSI code page (default) |
| `default` | Retains each font's previous character set |
| `windows-N` | Explicitly selects a supported Windows code page numbered N |

Values are case-insensitive. `legacy` is accepted as an alias for `default`. Symbol fonts retain their character set.

## Examples

| Value | Character set |
|---|---|
| `windows-1250` | Central European |
| `windows-1251` | Cyrillic |
| `windows-1252` | Western European |
| `windows-1253` | Greek |
| `windows-1254` | Turkish |
| `windows-1255` | Hebrew |
| `windows-1256` | Arabic |
| `windows-1257` | Baltic |
| `windows-1258` | Vietnamese |
| `windows-874` | Thai |
| `windows-932` | Japanese Windows Shift-JIS |
| `windows-936` | Simplified Chinese |
| `windows-949` | Korean Unified Hangul |
| `windows-950` | Traditional Chinese Big5 |
| `windows-1361` | Korean Johab |

Use the number from the [Microsoft reference](https://learn.microsoft.com/en-us/windows/win32/intl/code-page-identifiers). For example, the .NET name `shift_jis` corresponds to `windows-932` here. The `windows-N` form is this setting's syntax.

## Limits

Unknown and unsupported values use `default` behavior. The entered text remains in the profile so it can be corrected while the game is closed.

`windows-65001` is deliberately unsupported. Selecting a font character set alone cannot add Unicode support. The setting also does not implement multibyte processing, right-to-left writing or missing glyphs.

The system code page, game files, network strings, bitmap fonts and FreeType remain unchanged. The Russian bitmap-chat fix is described [separately](https://github.com/Kramolnikk/civctp2/blob/8139defc4758c90e4308453392dbb3c677a0f97b/ENG/GF-025.md).

## Verification

The numeric examples were mapped to character sets through the Windows API. This checks character-set selection. Each language also needs compatible game data, text handling and glyphs.

With an unknown value and `windows-65001`, the game reached the main menu without crashing. Automatic selection and previous behavior were also compared.
