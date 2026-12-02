# Verification record: Limpet 0.16.2

Checks of 2026-12-02. All targets were built from the same source with
version 0.16.2 and date 02.12.2026, with the toolchains, SDKs and
aros-crypto kit 1 of 0.16.1. `make test` passes, with new cases for text
that is not UTF-8 in `tests/test_screen_model.c`. All runtime checks used
QEMU.

## What changed

- Text that is not UTF-8 (`src/screen_model.c`): bytes of an unfinished
  UTF-8 sequence and single bytes from 0xA0 up are read through a table of
  the system's 8-bit character set (`aros_output_charset` in
  `src/aros_input.c`: the set `ENV:CHARSET` names, through
  codesets.library, else Latin-1). The table is taken again for every new
  session. Valid UTF-8 and the bytes 0x80 to 0x9F behave as before.
- The session's Shell gets the local variable `LANG=C.UTF-8` unless
  `LC_ALL`, `LC_CTYPE` or `LANG` exists (`src/aros_session.c`).
- The SSH programs are rebuilt with the new version number; their source
  is unchanged.

## Why

Mainline's C library of 2026-12-01 (nightlies from 2026-12-02) makes
`setlocale(LC_ALL, "")` give the system's 8-bit character set, and its
multibyte functions follow the locale. On nightly 20261202, Limpet 0.16.1
showed replacement marks for a C program's 8-bit text and for `Echo` with
a Latin-1 letter. `LANG` reaches only programs built with the SDK of that
nightly or later (their `setlocale` comes from posixc.library); programs
built earlier ignore it, so the 8-bit text has to be read as it comes.

## The list

The released archives, unpacked into `RAM:`, two Limpet Shell sessions
started with `--shell --from` a profile that echoes Latin-1, ISO-8859-2
and UTF-8 text: the first without `CHARSET`, the second with `CHARSET`
set to ISO-8859-2.

| Step | AROS One 1.3 (ABIv11) | mainline x86_64, nightly 2026-12-02 (live CD) | Raspberry Pi, nightly 2026-11-24 (QEMU raspi3b) |
| --- | --- | --- | --- |
| `Version` gives 0.16.2 (12/02/26) | pass | pass | pass |
| Without `CHARSET`: Latin-1 text shows its letters | not seen (window behind the second) | pass | not seen (window behind the second) |
| With `CHARSET` ISO-8859-2: "zażółć gęślą jaźń" from 8-bit bytes | pass | pass | pass |
| UTF-8 text unchanged | pass | pass | pass |
| `LANG` in the session is `C.UTF-8` | pass | pass | pass |

With the development build of the same source on nightly 2026-12-02:
a C program built with the SDK of 2026-12-02 got `C.UTF-8` from
`setlocale(LC_ALL, "")` in Limpet and wrote UTF-8; a `LANG` set
globally before Limpet started (`C.ISO-8859-2`) was kept.

## Upgrade through apkg

After the catalogue update, with apkg 0.8.6 and a package root in `RAM:`
on mainline x86_64, nightly 2026-12-01: limpet 0.16.1 was installed from
the catalogue as it was before this release, with `prompt=colour` in
`ENVARC:Limpet/Shell.conf`. After `apkg update`, `apkg upgrade limpet`
installed 0.16.2; `apkg verify limpet` passed (43 files as installed); the
settings file was kept, the coloured prompt came up in the installed
Limpet and its Shell had `LANG` set to `C.UTF-8`. The package was removed
again.

Not run through apkg for this release: AROS One 1.3 and the Raspberry Pi.

## Not checked

- The Preferences program, the LIMPET: handler and the SSH programs, which
  did not change in a way these checks would show.
- A real Raspberry Pi.
