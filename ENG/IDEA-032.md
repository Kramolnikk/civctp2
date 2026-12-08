# Connect directly to a LAN room by IP address

The network lobby's **IP...** button connects to a room without broadcast discovery. It works with TCP/IP LAN and the [network port setting](IDEA-031.md).

## Connecting

1. The host creates a room or opens a saved LAN game.
2. The guest clicks **IP...** and enters the host's numeric IPv4 address, such as `192.168.1.10:23000`.
3. If needed, enter the password and join normally.

If the port is omitted, the guest's selected port is used, including `-netport`. With different ports, specify the host's port explicitly.

The room description is requested directly, without a central server. A saved game opens in continuation mode. Invalid addresses and ports are rejected; after ten seconds without a response, a no-room message appears. Cancelling input does not connect the game.

Numeric IPv4 is supported, without DNS or IPv6. Ordinary discovery remains available. Two Windows instances on one computer can use `127.0.0.1:host_port` with different local ports.

## Verification

The normal interface with programmatically delivered input was used to check connection between two computers on different ports, loading a network game and passing turns.

Checks covered correct and incorrect passwords, invalid addresses, out-of-range ports, cancellation and no response. With matching ports, ordinary discovery and addresses without an explicit port worked.

In two Windows instances on one computer, a request to a port without a game failed. A subsequent request to the correct port through 127.0.0.1 connected both instances to the same room without restarting.

## Update files

Windows requires matching versions of:

- `ctp2_program/ctp/ctp2-dx.exe`;
- `ctp2_program/ctp/anet2.dll`;
- `ctp2_program/ctp/dll/net/wudplan.dll`;
- `ctp2_data/default/uidata/layouts/ns_lobby.ldl`.

The profile and saves do not need replacement.
