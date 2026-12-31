# MDEC movie and title stream players

`MOVIE1.EXE` and `TITLE1.EXE` are Sony STR stream consumers: CD-XA sectors enter a 32-sector ring, VLC blocks alternate between two decode buffers, and MDEC output alternates between two image buffers and two display rectangles. USA additionally links a 512-line interlaced THQ intro.

## Standard ring

`movie.c` and `title.c` define `RING_SIZE = 32`, `VLC_BUFF_SIZE = 640/2*256`, `PPW = 3/2`, `DCT_MODE = 3`, and `WAIT_TIME = 0x800000`. `DECENV` holds the two `vlcbuf` pointers, two `imgbuf` pointers, two destination rectangles, the current IDs, slice geometry, and `isdone`. `strSetDefDecEnv()` assigns `vlcbuf_front/back`, `imgbuf_front/back`, the two 240-line rectangles, and a 16-pixel strip width.

`strInit()` resets MDEC, installs `strCallback`, calls `StSetRing(Ring_Buff,32)`, starts `StSetStream(IS_RGB24,StartFrame,0xffffffff,0,0)`, and calls `strKickCD()`. `strNext()` waits for `StGetNext()`, checks `sector->frameCount >= EndFrame`, updates stream width/height, and sets the current slice. `strNextVlc()` decodes one VLC block with `DecDCTvlc()` into the inactive VLC buffer, frees the ring sector, and flips `vlcid`.

Each frame calls `DecDCTin()`, `DecDCTout()`, queues the next VLC block, waits in `strSync()`, and then performs `VSync(4)`. The callback loads the completed strip with `LoadImage()`, advances `dec.slice.x`, decodes the next strip into the alternate image buffer, and flips the rectangle after the row is complete. `strSync()` is a busy loop with `WAIT_TIME` timeout; on timeout it marks the frame done and advances the rectangle rather than hanging forever.

## Interlaced intro and controls

When `DD_HAS_THQ_512_INTRO` is active, `play_interlaced_movie()` uses `imgbuf_interlaced_front/back[16 * PPW * 512]`, `strSetDefDecEnvInterlaced()`, and a 512-line display environment. The standard path uses the 240-line buffers. The US THQ stream is `\\STR\\THQ1.STR;1`; Japan and Europe do not use that USA-only path.

`play_standard_movie()` skips on `DD_MOVIE_SKIP_PRESSED(end)`, which is Start-only for `DD_END_START` and Start plus the right d-pad buttons for other movie end markers when `DD_FACE_BUTTON_SKIP` is enabled. Left/right on the left stick request return codes 3/2, allowing the outer loop to retry or advance. The `CdControlB(CdlPause)` loop and `strKickCD()` `CdControl(CdlSetloc/Setmode)` loops retry until BIOS success.

`MOVIE_NO` selects attract content modulo four. Movie 0/2 choose the CHU/TECK stream according to parity; the title images preserve the same selector and regional language dispatch. `strNext()` mutes CD-DA once the stream reaches `EndFrame` and sets `Rewind_Switch`; the caller tears down MDEC ring and CD before `patch()` and `LoadExec()`.

## Regional chain

Europe reads the language word written by `LANGS.EXE` from `{960,256,16,1}` and selects the UK, FR, DE, IT, or SP stream. After Start, the movie image loads the matching `MAIN/{UK,FR,DE,IT,SP}.EXE`; if `LoadExec()` returns, the source-preserved switch fallthrough tries later languages. USA loads `MAIN.EXE` after the title; attract loads `DEMO1` through `DEMO4`.

The movie player is a bounded CD-to-VLC-to-MDEC pipeline. Its differences are buffer height, skip controls, `MOVIE_NO`, language word, and the USA-only 512-line intro—not a different stream format.

## Sources

| Source | Symbols |
| --- | --- |
| `src/MOVIE/movie.c`, `src/TITLE/title.c` | stream loops and exec dispatch |
| `include/dd/movie.h` | `DECENV` |
| `include/dd/timing.h`, `include/dd/controls.h` | end frames and skip controls |
| `src/shared/patch.c` | transition hook |
