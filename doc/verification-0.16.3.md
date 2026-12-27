# Verification record: Limpet 0.16.3

Checks of 2026-12-27. All targets were built from the same source with
version 0.16.3 and date 27.12.2026, with the toolchains, SDKs and
aros-crypto kit 1 of 0.16.2. `make test` passes; it also checks that the
built-in definitions are those of `data/completions`. All runtime checks
used QEMU.

## What changed

- The TAB completion definition of `apkg` (`data/completions/apkg`, built in
  through `src/completion_defs.c`): the commands and options of apkg 1.1,
  described with the words of `apkg --help`. Nothing else.
- The mainline x86_64 build links `libpthread.a` of the SDK of nightly
  2026-11-24, the oldest nightly it supports. Earlier builds took the
  library from the toolchain's own build tree.
- The SSH programs are rebuilt with the new version number; their source
  is unchanged.

## The list

The programs of the release archives, copied to `RAM:`, in a Limpet Shell.
Each program has the version string `Limpet 0.16.3 (27.12.2026)`; the
command `Version` shows it as 0.16.

| Step | AROS One 1.3 (ABIv11) | mainline x86_64 | Raspberry Pi |
| --- | --- | --- | --- |
| `apkg `, TAB: 24 commands with their descriptions | pass | pass | pass |
| `apkg install --`, TAB, TAB: 16 options, the second is selected | pass | pass | pass |
