# Assembly inventory

Assembly in this tree has three distinct origins: the shared SN Systems PsyQ CRT startup object, the 14 Sony PlayStation Programmer Tool Runtime Library 4.1 (and SN Systems `LIBSN`) families, and low-level MIPS/GTE hardware contracts. A `.s` suffix is never by itself evidence of handwritten game algorithms; every retained non-library assembly unit carries explicit provenance and verified register-contract annotations (passing strict assembly contract verification with zero header contradictions across all 11,560 analyzed routines in all 47 executables).

## Provenance taxonomy

| Category | Meaning | Required witness |
| --- | --- | --- |
| `hardware_isa_only` | Instructions or coprocessor state with no faithful target-C representation. | Name the MIPS, GTE, BIOS, or syscall contract and keep the boundary narrow. |
| `abi_trampoline_or_crt` | Startup, exception, CRT, or forwarding code. | State the entry, stack, register, and return contract. |
| `handwritten_asm_proven` | A concise instruction witness cannot be represented by ordinary target C under the pinned compiler. | Cross-entry fallthrough, mid-function entry, persistent callee-saved state, illegal scheduling, or a specific legacy ISA idiom. |
| `compiler_unresolved` | Exact C has not been established and handwriting is unproved. | Disclose the comparison boundary without relabeling it as handwritten. |

## Game and startup units

| Unit | Role | Category | Witness |
| --- | --- | --- | --- |
| `src/shared/2mbyte.s` | SN Systems PsyQ 4.1 `2MBYTE.OBJ` startup and stack/heap setup | `abi_trampoline_or_crt` (`identified_external_member`) | Matches SN Systems PsyQ 4.1 `2MBYTE.OBJ` byte-for-byte: exports `__main`, `__SN_ENTRY_POINT`, `stup2`, `stup1`, and `stup0`; clears `.sbss` through `.bss`; loads the 2 MiB RAM size from `.Lramsize_table` into `$sp`/`$fp` (`0x80200000`); loads `$gp`; calls `InitHeap(bss_end + 4, ram_size - _stacksize - bss_end)`; and jumps to `main` followed by `break 1`. |

Zero game algorithm files are written in assembly, and zero inline `asm` statements appear in any C file under `src/`. The 28 executables linked with `2MBYTE.OBJ` (`SCPS`, `SLUS`, `SCES`, `MAIN_EU_LANGS`, `TITLE1`–`4`, and `MOVIE1`–`4` across all three regions) share `src/shared/2mbyte.s`. The remaining 19 executables (`MAIN*` and `DEMO*`) link startup from `src/lib/libsn/` (`snmain.s`), classified under the runtime families below.

## Sony Runtime Library 4.1 and SN Systems `LIBSN` families

| Family | Primary responsibility | Assembly treatment |
| --- | --- | --- |
| `api` | BIOS and kernel vector stubs (`a07.s`–`l10.s`, `patch.s`, `sendpad.s`) | `abi_trampoline_or_crt` |
| `c2` | C runtime, string, and `setjmp`/`longjmp` helpers | ABI and runtime support |
| `card` | Memory Card events and file I/O | hardware and BIOS contract |
| `cd` | CD-ROM, ISO9660, XA, TOC, and streaming ring | hardware and BIOS contract |
| `etc` | System utilities, VSync, and interrupt dispatch | ABI and utility code |
| `gpu` | GPU packet, primitive, and Kanji helpers | hardware contract |
| `gte` | GTE matrix, projection, lighting, and fixed-point helpers | `hardware_isa_only` (COP2 instructions) |
| `libds` | Extended CD-ROM Disc System callbacks (`dscb.c`) | hardware and BIOS contract |
| `libgs` | `Gs*` object, TMD fast-sort (`da*.s`), and ordering-table helpers | compiler/runtime library code plus COP2/GPU contracts |
| `libsn` | Startup (`snmain.s`) and SN runtime definitions | `abi_trampoline_or_crt` |
| `libtap` | Multitap SIO0 polling (`tap.c` built on Sony NEWS-OS 4.2.1R with `cc 2.11`) | controller hardware contract |
| `press` | MDEC and `.STR` VLC/IDCT decoding | hardware contract |
| `snd` | Sequence and VAB sound bank helpers | SPU and ABI contract |
| `spu` | SPU DMA transfer, reverb, and voice control | hardware contract |

The 14 families contain 214 C units and 123 assembly units linked as SDK object runs after game objects. Their vendor runtime provenance is tracked separately from game logic and from `src/shared/2mbyte.s`.

## What the `.s` suffix does not establish

Instruction scheduling, register allocation, load-delay `nop` placement, or an unresolved C match is never by itself a handwriting witness. A runtime module can contain target-specific COP2 instructions while remaining vendor library code, and a short CRT startup stub is not a game algorithm. The command files in [building](building.md) establish the exact link boundary between game objects, SN Systems CRT startup, and Sony Runtime Library 4.1 / `LIBSN` archives.

## Sources

| Source | Relevant evidence |
| --- | --- |
| `src/shared/2mbyte.s` | startup exports (`__main`, `__SN_ENTRY_POINT`, `stup2`–`stup0`), stack/heap initialization, and verified ABI headers |
| `src/lib/libsn/` | `LIBSN` startup and SN runtime definitions |
| `src/lib/gte/`, `src/lib/gpu/`, `src/lib/libgs/` | COP2 and GPU packet contracts (`da*.s` verified with zero header contradictions) |
| `src/lib/cd/`, `src/lib/spu/`, `src/lib/libtap/` | CD-ROM, SPU, and Multitap hardware interfaces |
| `src/*/*.LNK` | game versus runtime library object link order |
