# Configure the LAN port through the profile or a launch option

Set this in `ctp2_program/ctp/userprofile.txt`:

```ini
NetworkPort=23000
```

The default is 21157. The valid range is 1–65535; a missing or invalid setting uses the default port.

Launching with `ctp2-dx.exe -netport 23000` or `ctp2-dx.exe -netport=23000` overrides the profile for that run without rewriting it. Restart the game to change the port.

## Connecting

Participants must use matching ports for LAN discovery. Different ports isolate games; [direct IP connection](IDEA-032.md) lets the guest specify the host's port explicitly.

The setting applies to the game's UDP-based TCP/IP LAN transport. The driver now uses the supplied port rather than forcing a fixed one. Other transports retain their previous settings.

## Verification

Both launch-option forms overrode the profile port while preserving the profile itself.

On two computers with different ports, ordinary discovery did not find the room, but direct connection to the host's port loaded the saved game and allowed turns to pass. Matching ports passed ordinary discovery and joining.
