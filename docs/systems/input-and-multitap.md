# Multitap input, history ring, and hold thresholds

`LIBTAP` polls SIO0 at every vertical blank and exposes two 34-byte receive buffers. `input_history.c` converts the wire records to internal active-high button words, fans Multitap slots into player records, and retains 50 frames so the movement code can measure a hold, edge, or synthetic push latch without knowing whether the source was a pad or CPU logic.

## SIO0 and LIBTAP

`src/lib/libtap/tap.c` owns the SIO0 registers at `0x1f801040`, the interrupt register at `0x1f801070`, and a VBlank interrupt node. `InitTAP()` disables the driver, clears both receive buffers, installs the node, and enables the poll flag. `StartTAP()` resets SIO0, queues the VBlank handler, enables interrupt bit 0, and starts the polling cadence. The handler calls `poll_port(0)` and `poll_port(1)` and then the Sony pad driver when `pad_dr_flag` is set.

`reset_sio()` uses `baud = 0x88`, mode `0x0d`, and the controller reset sequence `0x40`, `0x0002`, `0x2002`. `wait_loop()` is a volatile decrement loop. `WAIT_ACK()` waits for interrupt bit `0x80`, aborting after 80 counts, then waits for the SIO status transmit-ready bit to clear, aborting after 15 counts. Every byte transfer asserts SIO control bit `0x10`, clears interrupt bit `0x80`, waits for status bit `0x02`, and reads `sio->data`.

A normal controller exchange starts with command `1`, then `0x42`, then the device ID. The high nibble is the device type and the low nibble is the record length, with zero interpreted as 16. The pad clock remains 250 kHz (`baud = 0x88`). If the high type bit is set, the driver switches to 1 MHz (`baud = 0x22`) for the Multitap service phase, then restores 250 kHz.

```timing
v1
title "LIBTAP serial exchange"
unit "phases"
lane Pad_250kHz
lane Multitap_1MHz
span Pad_250kHz range=0..8 label="one eight-byte pad record" fill=light
span Multitap_1MHz range=0..4 label="four subports" fill=solid
```

## The 34-byte aggregate

A Multitap response is 34 bytes: byte 0 is the status, byte 1 is the aggregate ID `0x80`, and four eight-byte records follow at offsets 2, 10, 18, and 26. The eight-byte subrecord begins with the slot status and controller ID, followed by the two active-low button bytes and the analog bytes. `poll_port()` performs four service passes, sends `0x42` and zero for the slot-selection exchange, and uses `XFER_MTAP()` six times per slot to fill the record. A failed slot marks the corresponding status byte `0xff`; the aggregate buffer is marked `0xff` on a transport error.

```bytefield
v1
bytes 34 endian=little title="LIBTAP aggregate packet" caption="One status/type pair precedes four eight-byte sub-port records."
field name="status" offset=0 size=1 type="status" fill=solid
field name="type" offset=1 size=1 value="0x80" fill=light
field name="port 1A" offset=2 size=8 type="pad record" fill=white
field name="port 1B" offset=10 size=8 type="pad record" fill=white
field name="port 1C" offset=18 size=8 type="pad record" fill=white
field name="port 1D" offset=26 size=8 type="pad record" fill=white
```

The main game initializes the two buffers as `tap_data0` and `tap_data1` with length 34. `poll_game_continue()` distinguishes four cases: both ports are Multitaps, only port 0 is a Multitap, only port 1 is a Multitap, or neither. With two Multitaps, slots 0–3 become players 0–3 and the direct port-1 record becomes player 4. With only port 0, its slots fill the configured players and the direct port-1 record still routes to player 4. With only port 1, its direct record becomes player 0 and its four slots fill players 1 onward. Without Multitap, the two direct records become players 0 and 1.

## Normalization and history

For each configured player, `advance_player_input_history()` shifts `history[0]` through `history[49]` toward the older end and clears the new `history[0]`. The wire button bytes are active-low, so `poll_game_continue()` complements them and masks away the wire's status and the internal `0x200` bit. Missing or digital-ID records produce zero; an analog record is accepted and normalized.

The decoder recognizes the digital identifier `0x41` through its high nibble, the DualShock/analog family `0x73`, and the Namco NeGcon family `0x53`. For the NeGcon path, the source preserves the exact remap: it keeps `0xff61` and reconstructs the five face/control bits from the complemented button byte with shifts `>>1 & 8`, `<<1 & 0x10`, `>>6 & 2`, `((unsigned char)~buttons << 1) & 4`, and `<<5 & 0x80`. The remap is applied to Multitap subrecords and direct records alike.

The input helpers are intentionally history-based. `player_pad_just_pressed()` compares `history[1]` and `history[0]`; `player_pad_just_released()` reverses the test; `player_pad_held()` requires both frames; and `get_player_button_hold_frames()` walks from frame 1 until a nonmatching frame, returning the first nonmatching index. `set_player_pad_bits()` and `set_player_pad_history_bits()` let movement and CPU code write the same record after the physical poll.

`0x0200` is the synthetic movement latch. `set_player_pad_history_bits(player, 1, 0x200)` marks the previous frame before a push/step query, so the latch participates in edge and hold tests without coming from the controller wire. `clear_player_pad_bits()` removes it when a sinking die forces a step-off. `first_player_holds_start_select()` tests `0x900`, the `PADstart | PADselect` exit chord. PAL attract builds clear the face and shoulder bits used by the demo and return based on the high d-pad bit instead of the MAIN `0x900` chord.

```bitfield
v1
word bits=16 endian=little title="Internal pad word" caption="The sticky push/step latch occupies bit 9."
field name="shoulders" bits=0..3 role="L2 R2 L1 R1" fill=light
field name="face buttons" bits=4..7 role="regional confirm and cancel" fill=white
field name="SELECT" bits=8 role="0x0100" fill=light
field name="sticky push step" bits=9 role="0x0200" fill=solid
field name="START" bits=11 role="0x0800" fill=light
field name="D-pad" bits=12..15 role="direction" fill=white
```

## Regional controls and movement

`DD_PAD_CONFIRM` and `DD_PAD_CANCEL` are compile-time roles in `include/dd/controls.h`: Japan/Circle confirm uses `0x20` and cancel `0x40`; USA and Europe/Cross confirm use `0x40` and cancel `0x10`. `DD_PAD_ALT` and `DD_PAD_AUX` swap accordingly. The movement direction masks passed to `get_player_button_hold_frames()` combine the d-pad with the latch: `0x1200` (one vertical direction), `0x4200`, `0x2200`, and `0x8200`.

Type-6 ground pushes use `DD_INPUT_HOLD_HZ / 5 + 1`; normal pushes use 17 NTSC/PAL attract or 15 PAL MAIN; and reattaching to a changing-height die uses `DD_INPUT_HOLD_HZ / 2`, 30 at 60 Hz and 25 at 50 Hz. The values come from the movement code, not from `LIBTAP`.

The 34-byte Multitap exchange and the 50-frame history are one pipeline. Active-low SIO bytes become active-high internal words, NeGcon is remapped before gameplay, synthetic `0x0200` is inserted after polling, and regional confirm/cancel roles remain compile-time control facts.

## Sources

| Source | Symbols |
| --- | --- |
| `src/lib/libtap/tap.c` | SIO0 protocol, `WAIT_ACK()`, Multitap service |
| `src/MAIN/player/input_history.c` | history, routing, IDs, NeGcon remap, exit chord |
| `src/MAIN/player/input_refresh.c` | synthetic-input preservation |
| `src/MAIN/player/player_move.c` | hold thresholds and latch use |
| `include/dd/controls.h` | `DD_PAD_CONFIRM`, `DD_PAD_CANCEL` |
| `include/dd/state.h` | `PLAYER_STATE.history[50]` |
