# Verification record: Limpet 0.16.1

Checks of 2026-11-30. All targets were built from the same source with
version 0.16.1 and date 30.11.2026, with the toolchains, SDKs and
aros-crypto kit 1 of 0.16.0. `make test` passes, with a new case for
`completion_pick` in `tests/test_completion.c`. All runtime checks used
QEMU and the released archives, with eza 0.23.5 revision 4.

## What changed

- Keys and the mouse in the list of matches (`src/aros_xterm.c`,
  `completion_pick` in `src/completion.c`). Nothing else.
- The SSH programs are rebuilt with the new version number; their source
  is unchanged.

## The list

| Step | AROS One 1.3 (ABIv11) | mainline x86_64, nightly 2026-11-24 | Raspberry Pi, nightly 2026-11-24 (QEMU raspi3b) |
| --- | --- | --- | --- |
| `eza --`, TAB, Down, Down, Page Down, Up: match 10 of 68, the list moved along | pass | pass | pass |
| Enter after the arrows: the list closes, the line is not run | pass | pass | pass |
| `eza --c`, TAB, TAB, Esc: the line ends in `--c` again, the list is gone | pass | pass | pass |
| TAB, three steps of the wheel, a click on a row: that row's match is in the line, the list is gone | pass | pass | pass |
| Enter then runs the line | pass | pass | pass |
| A click beside the list starts a text selection, as before | pass | not run | not run |
| Files: `Dir `, TAB, Down, Down, Up | not run | pass | not run |

## Upgrade through apkg

After the catalogue update, with apkg 0.8.6 and a package root in `RAM:`
on mainline x86_64, nightly 2026-11-24: limpet 0.16.0 was installed from
the catalogue as it was before this release, with `prompt=colour` in
`ENVARC:Limpet/Shell.conf`. After `apkg update`, `apkg upgrade limpet`
installed 0.16.1; `apkg verify limpet` passed (43 files as installed); the
settings file was kept and the coloured prompt came up in the installed
Limpet, where `apkg `, TAB, Down, Down stood on the third command. The
package was removed again.

Not run through apkg for this release: AROS One 1.3 and the Raspberry Pi,
where 0.16.0 was installed through apkg earlier the same day.

## Not checked

- Page Up and the wheel upwards (the same code as the other direction).
- The Preferences program and the SSH programs, which did not change.
- A real Raspberry Pi.
