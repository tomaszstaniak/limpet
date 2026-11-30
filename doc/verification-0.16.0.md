# Verification record: Limpet 0.16.0

Checks of 2026-11-30. All targets were built from the same source with
version 0.16.0 and date 30.11.2026, with the toolchains, SDKs and
aros-crypto kit 1 of 0.15.0. `make test` passes, with new cases for
descriptions and subcommands of subcommands in
`tests/test_completion_args.c`, for descriptions in the transaction in
`tests/test_completion.c`, and for descriptions and command lists in
`tests/test_completion_learn.c`. All runtime checks used QEMU and the
released archives, with eza 0.23.5 revision 4 and Fastfetch 2.70.0
revision 7.

## What changed

- The list of matches, drawn over the terminal's cells.
- Descriptions in definitions (`#:` lines) and in the transaction.
- `first` lines inside `in` parts and paths in `in` lines.
- LimpetLearn: descriptions, the list of subcommands, `SUBCOMMANDS`.
- The definition of `apkg` that comes with Limpet: descriptions, the
  options of `recent` and `self-update`.
- The SSH programs are rebuilt with the new version number; their source
  is unchanged.

## The list and the descriptions

| Step | AROS One 1.3 (ABIv11) | mainline x86_64, nightly 2026-11-24 | Raspberry Pi, nightly 2026-11-24 (QEMU raspi3b) |
| --- | --- | --- | --- |
| `eza --` and TAB: list of options with descriptions, eight rows, moving along with further TABs; title shows the current description | pass | pass | pass |
| `eza --sort ` and TAB: list of the values | not run | pass | pass |
| `fastfetch --logo` and TAB: descriptions from the package's file | pass | pass | pass |
| `apkg ` and TAB: commands with descriptions (Limpet's own definition) | pass | pass | pass |
| Command line on the last rows: the list opens over it | not run | pass | not run |
| List over a picture (`fastfetch -c aros-logo`): the list is in front; the picture is whole again after the next key | not run | pass | not run |
| Files and volumes after `Dir ` and TAB: list without descriptions | not run | pass | not run |
| A key that is not TAB closes the list; the covered text is back | pass | pass | pass |

## Subcommands of subcommands

With a definition holding `in remote` (`first add remove rename`, their
descriptions, `option --all`) and `in remote/add`: on mainline and on AROS
One 1.3, `tool ` and TAB listed `build` and `remote` with descriptions,
`tool remote ` listed `add`, `remove`, `rename`, and `tool remote add --`
offered `--fetch`, `--track` and the common `--verbose`. On the Pi,
`tool remote add --` offered the same three.

## LimpetLearn

| Step | AROS One 1.3 (ABIv11) | mainline x86_64, nightly 2026-11-24 | Raspberry Pi, nightly 2026-11-24 (QEMU raspi3b) |
| --- | --- | --- | --- |
| `LimpetLearn eza SHOW`: 65 options, each with its description | pass | pass | pass (written to a file) |
| `LimpetLearn fastfetch SHOW`: 105 options with descriptions | pass | pass | pass (written to a file) |
| `LimpetLearn apkg SHOW` (apkg 0.8.6): 17 options and 16 subcommands with descriptions | see below | pass | not run |
| `LimpetLearn apkg SUBCOMMANDS`: runs `apkg <command> --help` 16 times; apkg answers with its general help, LimpetLearn says so and adds nothing | not run | pass | not run |
| `LimpetLearn List SHOW`: the template, as before | pass | pass | not run |

On AROS One 1.3 the name `apkg` was found earlier on the Shell's path than
the copy staged for the test, and that program's help has no command list:
LimpetLearn learned its 22 options and no subcommands.

## Limpet 0.15.0 with the new definitions

On mainline, Limpet 0.15.0 with the definitions of eza revision 4 and
Fastfetch revision 7: `eza --so` and TAB gave `--sort` and then its 21
values, `fastfetch --logo-t` gave `--logo-type` and its 16 values. The
description lines are comments there. Both files are under 16384 bytes.

## Installation and upgrade through apkg

After the catalogue update, with apkg 0.8.6 and a package root in `RAM:`:

- Mainline x86_64, nightly 2026-11-24: limpet 0.15.0 and eza 0.23.5
  revision 3 were installed from the catalogue as it was before this
  release, with `prompt=colour` in `ENVARC:Limpet/Shell.conf` and a
  definition of the user's in `ENVARC:Limpet/Completions`. After
  `apkg update`, `apkg upgrade limpet` installed 0.16.0 and
  `apkg upgrade eza` revision 4; `apkg verify` passed for both; the
  settings file and the definition were kept and the coloured prompt came
  up in the installed Limpet. There, `apkg --root RAM:PT run eza --` and
  TAB listed eza's options with the descriptions of the installed
  revision 4. Both packages were removed again.
- AROS One 1.3: limpet 0.16.0, eza revision 4 and fastfetch revision 7
  installed from the public catalogue and verified (45, 1001 and 72 files
  as installed). In the installed Limpet,
  `apkg --root RAM:PT run fastfetch --logo` and TAB listed the options
  with their descriptions.
- Raspberry Pi, nightly 2026-11-24 (QEMU raspi3b): limpet 0.16.0, eza
  revision 4 and fastfetch revision 7 installed from the public catalogue
  over the network; `apkg verify limpet` passed. In the installed Limpet,
  `apkg --root RAM:PT run eza --` and TAB listed eza's options with their
  descriptions. The steps were typed one by one: a first boot that ran
  them from a script stopped taking input before anything was installed,
  which this emulated machine has done before with other programs.

## Not checked

- The list on a window with a background picture or with transparency.
- LimpetLearn `SUBCOMMANDS` with a program whose subcommands have help of
  their own.
- The Preferences program and the SSH programs, which did not change.
- A real Raspberry Pi.
