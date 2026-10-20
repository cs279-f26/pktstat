# pktstat

Summarizes capture files written by our field sensors. A sensor records
every frame it sees on its radio link as a small binary record; `pktstat`
reads a capture and prints, per message type, how many frames and bytes were
seen, plus the busiest sensor.

```
$ ./pktstat capture.bin
frames 1532  bytes 48211  bad 0
type  1 (HELLO)      frames    12  bytes    384
type  7 (TELEMETRY)  frames  1490  bytes  47104
type 31 (ALARM)      frames    30  bytes    723
busiest sensor 0x2a (412 frames)
```

## Capture format

All integers are little-endian.

```
header:  magic "PKTS" (4 bytes), version u16 (= 1), sensor count u16
record:  sensor id u8, type u8, length u16, payload (length bytes)
```

- Message types are numbered 0 to 31; the names of the known ones are in
  `src/capture.c`.
- Sensor ids are 0 to 255.
- A record whose payload would run past the end of the file ends the parse;
  it is counted as `bad`.

## Building

`make` builds `./pktstat`; `make test` runs the tests (they build their
captures with `printf`). `make fuzz CC=clang` builds a libFuzzer harness for
the parser.
