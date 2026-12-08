# Configurable in-game chat length

`ChatMaxLength` sets the length of outgoing messages. The default is 1024 bytes.

## Configuration

With the game closed, edit this line in `ctp2_program/ctp/userprofile.txt`:

```ini
ChatMaxLength=1024
```

The valid range is 1–4096. The setting takes effect on the next launch. A missing key is added automatically; an invalid value is replaced with 1024.

The limit counts bytes in the game's encoding. For example, each Russian letter occupies one byte in CP1251. It applies to the chat field and console sending; short messages are not padded to the limit.

## Network compatibility

Recipients accept messages up to 4096 bytes regardless of their own outgoing limit. A lower local setting must not truncate another participant's valid message.

All LAN participants must use the updated game: older versions do not handle long messages safely. The packet format is preserved, and versions do not negotiate limits.

The setting uses the [chat buffer bounds fix](HD-021.md).

## How to check the setting

Restart with the selected value and check the input field's limit. For transmission, use two updated participants with different local limits: the sender's valid long message should reach the recipient in full.
