# Build identities

This appendix records the permanent binary identities of all **47 PlayStation executables** across the Japan (`SCPS-10051`), North America (`SLUS-00672`), and Europe (`SCES-01312`) retail releases, together with pinned toolchain digests, startup objects, code sizes, and regional asset differences.

## Complete 47-executable SHA-256 registry

Every executable below loads at `0x80090000` behind a `0x800`-byte `PS-X EXE` header with stack top `0x801FFFF0`.

### North America (`SLUS-00672`, NTSC-U/C 60 Hz — 14 executables)

| Component | Disc path | Command file | Startup | SHA-256 |
| --- | --- | --- | --- | --- |
| `SLUS` | `SLUS_006.72` | `src/SLUS/SLUS.LNK` | `2MBYTE.OBJ` | `68095a21423f3164ae95101e97b8e68967d545cca3521f1fee78b2fb0ea30985` |
| `MAIN` | `MAIN.EXE` | `src/MAIN/MAIN.LNK` | `LIBSN` | `05b0d50a7584352cd068470e6b631c06aa8ca6f946e9ecce078fc3e3f57a2093` |
| `DEMO1` | `DEMO1.EXE` | `src/DEMO/DEMO.LNK` | `LIBSN` | `e57585ed7129c623d3edd2c4ba197698ec0c8bb0df3541662e1ecbeabc4390ee` |
| `DEMO2` | `DEMO2.EXE` | `src/DEMO/DEMO.LNK` | `LIBSN` | `c103c1f78a5badd04e312e5c1c05c00ffee7f070126b11bef10eb582dae22101` |
| `DEMO3` | `DEMO3.EXE` | `src/DEMO/DEMO.LNK` | `LIBSN` | `7f96c05e2e952400943dc86f7865ee082774f2e6caddda5b7aef4a4be9199b51` |
| `DEMO4` | `DEMO4.EXE` | `src/DEMO/DEMO.LNK` | `LIBSN` | `e8ee63216ce86fa043f1c422e41481be7b018e5f294ac92f0491f6585d2bee98` |
| `TITLE1` | `TITLE1.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `63cdf2f55932dfd16a6dee0e07d9080ac59fd36d009326b19f22be37d4a15b7e` |
| `TITLE2` | `TITLE2.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `893a9d6227ec070517027789bbb7f8e320e5f45f614743c34772e76421e22b98` |
| `TITLE3` | `TITLE3.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `7f64d21584d145d0d0386b144f2f3a8d11f618b1dbad93d490a8f351bdbd20ae` |
| `TITLE4` | `TITLE4.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `380081b2d1d934b4152c96127482dcff20df0d2b348cd66044e1499dd8c7ae37` |
| `MOVIE1` | `MOVIE1.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `213c24799f3727a6223a67350a3706200b4621042523d3a2e218ce94fa24ab1d` |
| `MOVIE2` | `MOVIE2.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `a9769abd538513b9238eaed20d2fc4809d2925de6ac696d04bc1c4117f4bdbca` |
| `MOVIE3` | `MOVIE3.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `e35e9943b71e4d917970cc5f1454fb01216d5dd745401d2bc0b18dfab615e31a` |
| `MOVIE4` | `MOVIE4.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `f0aacac70a654baac4630e7e400c0e7a0fbe1b899090fb4bf50c130f590f2a62` |

### Japan (`SCPS-10051`, NTSC-J 60 Hz — 14 executables)

| Component | Disc path | Command file | Startup | SHA-256 |
| --- | --- | --- | --- | --- |
| `SCPS` | `SCPS_100.51` | `src/SLUS/SLUS.LNK` | `2MBYTE.OBJ` | `db787b20a015b382ba9a5441bb4f29314a435640527ca2cfb263048e5724d26d` |
| `MAIN_JP` | `MAIN.EXE` | `src/MAIN/MAIN.LNK` | `LIBSN` | `9dd824843390c3dfa5e9b9ff5cf2b26d65694dc63259a70eb59323b4254e88e5` |
| `DEMO1_JP` | `DEMO1.EXE` | `src/DEMO/DEMO.LNK` | `LIBSN` | `8861b4352dd320688fd3b79897fec8608792a8765e39236c02fc11b0a1cad10d` |
| `DEMO2_JP` | `DEMO2.EXE` | `src/DEMO/DEMO.LNK` | `LIBSN` | `e86f93a1f1e4a90e01336668465f747552f11df5044d7b1533d229d0d1c4dcac` |
| `DEMO3_JP` | `DEMO3.EXE` | `src/DEMO/DEMO.LNK` | `LIBSN` | `74e98f2ca20d7bcf4111d4903da2b3ae98b4b09d2e43a4089abbd603f29eb09f` |
| `DEMO4_JP` | `DEMO4.EXE` | `src/DEMO/DEMO.LNK` | `LIBSN` | `82768d109d034258a72e7085ac1d18a164d8cf218c9792eaa41e934b8eea965b` |
| `TITLE1_JP` | `TITLE1.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `4f26995bb64afd24c51383cc21c182f33bdfedd7c6cd75cd920eebb691a8f3e5` |
| `TITLE2_JP` | `TITLE2.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `bdcfc8c6347b3f1b636cd07d417dae5286deb27e29469561cb465b88c8690cb6` |
| `TITLE3_JP` | `TITLE3.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `07b8f5e3765693083a9c1ace0f30c36c13cd7c10ee3be6baa3157bdd22092f9a` |
| `TITLE4_JP` | `TITLE4.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `e2ba8c50b83dda737923812a77f27fca0e91b0fc07ee92e435a3e3e179cd262f` |
| `MOVIE1_JP` | `MOVIE1.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `3e6c575d7149e3d5a8853649b3cc4bb42767bdd9be188167bb4462d65f635e97` |
| `MOVIE2_JP` | `MOVIE2.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `b7b55b84e7343599616eb6591ff5e01d29ea99ad4fae794fdce81922c5452dbf` |
| `MOVIE3_JP` | `MOVIE3.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `cb7366d39f1fe45ea8b57f4fe304dab50ff5b0ad3440d0536525187fbebd78ed` |
| `MOVIE4_JP` | `MOVIE4.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `dae4ed4c23db633eb2bd22e4291079ec1b171124a99634ee8ef6cf3f1024e8f3` |

### Europe (`SCES-01312`, PAL 50 Hz — 19 executables)

| Component | Disc path | Command file | Startup | SHA-256 |
| --- | --- | --- | --- | --- |
| `SCES` | `SCES_013.12` | `src/SLUS/SLUS.LNK` | `2MBYTE.OBJ` | `44c6957501e0db6bf34aa4befb31b7377a444ab18ed4e75af2bdcc261765a9e7` |
| `MAIN_EU_LANGS` | `MAIN/LANGS.EXE` | `src/MAIN/MAIN_EU_LANGS.LNK` | `2MBYTE.OBJ` | `a4352a5e810cc4e8305197688c441553c0e6b389b81aa326d3f69793223dcaf7` |
| `MAIN_EU_UK` | `MAIN/UK.EXE` | `src/MAIN/MAIN_EU.LNK` | `LIBSN` | `dd00d43a1720a5cd1d8ad84b605c6295328befcbd3f03fcef9ec9e3d620cb9df` |
| `MAIN_EU_FR` | `MAIN/FR.EXE` | `src/MAIN/MAIN_EU.LNK` | `LIBSN` | `cfc91bb983259f6f20f6e9277aec9657f01ae76f3b0a07c0550a1b7ddb70ebf8` |
| `MAIN_EU_DE` | `MAIN/DE.EXE` | `src/MAIN/MAIN_EU.LNK` | `LIBSN` | `e5d5fa7d07ae038fbb749ef085e1b60667f3379173550384ea3cc7c5fc934280` |
| `MAIN_EU_IT` | `MAIN/IT.EXE` | `src/MAIN/MAIN_EU.LNK` | `LIBSN` | `75089badadb0d0699245cb097bcca670952b947c0866df28576199547a4f33a9` |
| `MAIN_EU_SP` | `MAIN/SP.EXE` | `src/MAIN/MAIN_EU.LNK` | `LIBSN` | `82669d9422d753534ddf30dbd6bdbeba39a0e0f7898283c5666f26344147f3c0` |
| `DEMO1_EU` | `DEMO1.EXE` | `src/DEMO/DEMO_EU.LNK` | `LIBSN` | `f55515e2babac4572e52f95b48255debdc7badb47d6bdd73406a84161141a182` |
| `DEMO2_EU` | `DEMO2.EXE` | `src/DEMO/DEMO_EU.LNK` | `LIBSN` | `0d187eac6e988c24ca19285d52f90b03df37658f5402ab0f5129953954f179a7` |
| `DEMO3_EU` | `DEMO3.EXE` | `src/DEMO/DEMO_EU.LNK` | `LIBSN` | `8a1bc3ea55ccf054f064bd3e4180e986abc9902646adadacc5a5f339aa5735bc` |
| `DEMO4_EU` | `DEMO4.EXE` | `src/DEMO/DEMO_EU.LNK` | `LIBSN` | `0c872d15721c39934271078b78ad7ff4339bfda0582deadf35fc0184ac906f4b` |
| `TITLE1_EU` | `TITLE1.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `2b2358e106330599599eea4a37e980c643882959475fe3582ecc5438881d29a9` |
| `TITLE2_EU` | `TITLE2.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `0e3a8047c0760062ebbe4cfb77fa2061531d31aea8f1f081bb141a0d97785caa` |
| `TITLE3_EU` | `TITLE3.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `864d7d37fc95ff3231bae711baa054d8468570770dd23ba185ca1532c2de6db1` |
| `TITLE4_EU` | `TITLE4.EXE` | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | `1a5d278549de7008d6edd9669e04e35c89aa68905108525c4ec2d66a17b090ef` |
| `MOVIE1_EU` | `MOVIE1.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `5aa892ba0849955dd9494b74a61d0f93724fc62a99bca1f7ade92cf89f06bb4a` |
| `MOVIE2_EU` | `MOVIE2.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `f9bcde3f211b11d8680c6bdfdf5f3cc10657263cc2f2640563b901c682478095` |
| `MOVIE3_EU` | `MOVIE3.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `623be191d612a7623b675555e6e381709e4f67fa470bb8466f2d15e10cef0ffc` |
| `MOVIE4_EU` | `MOVIE4.EXE` | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | `734922d32fdb5f223b908a9da9a9ec789e5179c22d97693b6c4df52b29d5a675` |

## Pinned PsyQ 4.1 game toolchain digests

| Tool | Role | SHA-256 |
| --- | --- | --- |
| `CPPPSX.EXE` | C preprocessor | `2eef12fc06c6f02844e2679d3fb42dab88886b84a1a7ca1fb01cc713c466c78d` |
| `CC1PSX.EXE` | `cygnus-2.7.2-970404` MIPS C compiler (`-O3 -G8`) | `17b0d9dc6a80b2aaec90f912bb442321ec8bc5cecaf7071f5bd187e1d6525d49` |
| `ASPSX.EXE` | SN Systems MIPS assembler 2.67 | `44103a7e64432095d0795e434232aa8deabeade393063f56e00ce0d329382df7` |
| `DMPSX.EXE` | GTE macro post-processor 3.03 | `d651d94d7a346d8e723436ce3264a5d3c29f52eb0874e8e4927811c38e8936a9` |
| `ASMPSX.EXE` | SN Systems standalone assembler 2.42 (`2mbyte.s`) | `48dbf425831d4c7d7086e12ce6ab92c92770ebbea4d2939e0d0f8e8b2abfd74f` |

## Representative executable matrix

| Family | Region | Startup | Own code | Library code | File size |
| --- | --- | --- | ---: | ---: | ---: |
| `SCPS` | JP | `2MBYTE.OBJ` | 9,088 B | 63,276 B | 88,064 B |
| `SLUS` | US | `2MBYTE.OBJ` | 9,144 B | 63,276 B | 88,064 B |
| `SCES` | EU | `2MBYTE.OBJ` | 11,876 B | 67,708 B | 96,256 B |
| `MAIN_JP` | JP | `LIBSN` | 469,336 B | 161,504 B | 700,416 B |
| `MAIN` | US | `LIBSN` | 471,672 B | 157,552 B | 729,088 B |
| `MAIN_EU_UK` | EU | `LIBSN` | 483,284 B | 157,616 B | 720,896 B |
| `MAIN_EU_LANGS` | EU | `2MBYTE.OBJ` | 482,040 B | 157,532 B | 718,848 B |
| `DEMO1_JP` | JP | `LIBSN` | 350,388 B | 154,704 B | 733,184 B |
| `DEMO1` | US | `LIBSN` | 350,212 B | 154,704 B | 731,136 B |
| `DEMO1_EU` | EU | `LIBSN` | 387,084 B | 157,168 B | 690,176 B |
| `TITLE1_JP` | JP | `2MBYTE.OBJ` | 2,908 B | 71,996 B | 159,744 B |
| `TITLE1` | US | `2MBYTE.OBJ` | 5,220 B | 71,996 B | 161,792 B |
| `TITLE1_EU` | EU | `2MBYTE.OBJ` | 3,508 B | 71,996 B | 161,792 B |
| `MOVIE1_JP` | JP | `2MBYTE.OBJ` | 3,088 B | 71,996 B | 159,744 B |
| `MOVIE1` | US | `2MBYTE.OBJ` | 5,504 B | 71,996 B | 163,840 B |
| `MOVIE1_EU` | EU | `2MBYTE.OBJ` | 3,680 B | 71,996 B | 161,792 B |

The numbered families repeat their representative layout: `DEMO2`–`DEMO4`, `TITLE2`–`TITLE4`, and `MOVIE2`–`MOVIE4`; Europe adds `MAIN/FR`, `DE`, `IT`, and `SP`. USA `MOVIE1`–`MOVIE4` are 163,840-byte (160 KiB) images because they link the 512-line interlaced playback path alongside `THQ1.STR`.

## Disc media identities and stable counts

| Disc | Boot serial | Regional executable set | Distinct asset evidence |
| --- | --- | --- | --- |
| Japan | `SCPS-10051` | boot, MAIN, DEMO1–4, TITLE1–4, MOVIE1–4 | `DICE/N1.TIM`, `DICE/N2.TIM`, `TIM/SCE.TIM`, `TIM/SHIFT.TIM` |
| USA | `SLUS-00672` | boot, MAIN, DEMO1–4, TITLE1–4, MOVIE1–4 | `STR/THQ1.STR`, static save icon type `0x11` |
| Europe | `SCES-01312` | boot, LANGS, five MAIN, DEMO1–4, TITLE1–4, MOVIE1–4 | ten localized `CHU`/`TECK1` streams, `TIM/WARNING.TIM`, flag TIMs, enlarged 32,832 B `TIM/FONTS.TIM` |

| Inventory | Count |
| --- | ---: |
| Game and shared C translation units | 175 |
| Game and shared startup assembly units (`src/shared/2mbyte.s`) | 1 |
| Sony Runtime Library 4.1 / `LIBSN` C units (`src/lib/`, including NEWS-OS `cc 2.11` `LIBTAP`) | 214 |
| Sony Runtime Library 4.1 / `LIBSN` assembly units (`src/lib/`) | 123 |
| Linked PS-X executables verified byte-for-byte | 47 |
| Initialized `sound_parameters` slots (followed by 10 zero-filled tail slots) | 72 of 82 |

An executable identity is the tuple of program family, region, command file, startup object, fixed load address (`0x80090000`), data layout, and linked library set. Claims about sizes, timing, or regional behavior are always scoped to the specific executable rows above rather than collapsing JP/US `DEMO` (`src/DEMO/` lineage) against `MAIN` or PAL `DEMO`.
