# Limpet changes

Changes of the terminal. The SDK has its own list in
[sdk/CHANGES.md](../sdk/CHANGES.md).

## 0.16.3 (2026-12-27)

- **TAB completion for apkg 1.1.** The commands and options of apkg 1.1
  complete with a description: `import`, `sources`, `download`, `extract`,
  `discover`, `requires` and `place`, `--to` with `install`, `download` and
  `extract`, and the Testing and Experimental options. With an earlier apkg
  the list also shows commands that apkg does not have yet.

## 0.16.2 (2026-12-02)

Fixed:

- **Letters from 8-bit programs.** List, Dir, Echo and C programs that
  follow the system language write letters in the system's 8-bit character
  set; Limpet showed replacement marks for them. Text that is not UTF-8 is
  now read in the character set chosen in the Locale preferences
  (`ENV:CHARSET`), or as Latin-1 when none is set. UTF-8 is shown as
  before. Known issue: 8-bit text that also reads as UTF-8 (rare: an
  accented capital letter followed by certain signs) shows as another
  character.
- **UTF-8 for C programs.** A Shell in Limpet sets `LANG` to `C.UTF-8`
  unless `LC_ALL`, `LC_CTYPE` or `LANG` is set already. Since the mainline
  C library of 2026-12-02, a program that calls `setlocale(LC_ALL, "")`
  without `LANG` gets the system's 8-bit set; programs built with that
  library's SDK read `LANG` and write UTF-8 in Limpet.

## 0.16.1 (2026-11-30)

New:

- **Keys and mouse in the list of matches.** Up and Down go through the
  matches like Shift+TAB and TAB, Page Up and Page Down move by eight, the
  mouse wheel moves by one, a click on a row takes that match. Enter takes
  the match and closes the list once you have moved in it with the arrows
  or the wheel; after TAB alone it runs the line, as before. Esc closes
  the list and puts back the word as you had typed it.

## 0.16.0 (2026-11-30)

New:

- **A list of matches.** When TAB has more than one match, a list opens
  under the command line (over it when there is no room below): eight
  matches at a time, the current one marked. It is drawn over the
  terminal's text and goes away with the next key that is not TAB.
- **Descriptions.** A definition can say what an option or a subcommand
  does: a line `#: text` under an `option` line, `#: word text` under a
  `first` line. The list shows the descriptions; the title bar shows the
  one of the current match. Limpet's own definition of `apkg` describes
  its commands and options. Limpet 0.14.0 and 0.15.0 read the new lines as
  comments.
- **Subcommands of subcommands.** `in remote` with a `first add remove`
  line names the subcommands of `remote`; `in remote/add` holds the
  options of `remote add`.
- **LimpetLearn** also learns the description of each option and the
  subcommands listed in the help text. `SUBCOMMANDS` runs
  `<command> <subcommand> --help` for each of them and learns their
  options.
- `tools/completions/from-fish.py` writes the descriptions of a fish file.
- Definitions may be up to 65536 bytes (before: 16384).

See [prompt-and-completion.md](prompt-and-completion.md).

## 0.15.0 (2026-11-28)

New:

- **LimpetLearn**, a Shell command in Limpet's drawer: `LimpetLearn mytool`
  runs `mytool --help` (or `Command ?` for an AmigaDOS command), reads the
  options or the template from what the program prints and writes the
  definition to `ENVARC:Limpet/Completions`. TAB completes the program's
  options from then on. `SHOW` prints the definition without writing it.
- **Options of subcommands.** In a definition, an `in build test` line
  makes the `option` lines below it belong to those subcommands only.
  `tools/completions/from-fish.py` writes such parts from a fish file.
- `apkg --root DRAWER run <package>` is completed with the definition of
  the package under that drawer.

See [prompt-and-completion.md](prompt-and-completion.md).

## 0.14.0 (2026-11-27)

New:

- **TAB completes the options of Unix-style programs.** A definition can
  now describe options (`option -l --long`, `option --sort name size time`,
  `option --output <file>`): TAB after `-` offers the options, TAB after
  an option that takes one of a few words offers the words. Definitions
  may be up to 16384 bytes (before: 2048).
- **Programs bring their own definitions.** Limpet reads
  `Completions/<command>` from the program's drawer (found through the
  Shell's path, or the path typed) and from `SYS:Packages/<command>`, where
  apkg installs. `apkg run <package>` is completed with the package's
  definition. The packages eza 0.23.5 revision 3 and Fastfetch 2.70.0
  revision 6 hold theirs: after `apkg install eza`, `eza --so` and TAB
  gives `--sort`.
- `tools/completions/from-fish.py` turns a fish completion file into a
  definition, for authors of ports.
- apkg's own options (`--root`, `--plain`, `--json`, ...) are completed.

Changed:

- After a completion with a single match, the next TAB completes the word
  that follows (an option's value, a drawer's contents). Before, it put
  the same word in again.
- Two allowed words that differ only in case (`ext`, `Ext`) are both
  offered.

See [prompt-and-completion.md](prompt-and-completion.md).

## 0.13.1 (2026-11-25)

Mainline x86_64 and Raspberry Pi archives rebuilt for nightly builds from
2026-11-24 on. No other changes; ABIv11 stayed at 0.13.0.

## 0.13.0 (2026-11-21)

New:

- **Prompt.** Preferences, Shell page: the prompt of new Shell windows can
  be the current drawer, the drawer with the last command's return code,
  or both in the theme's colours. The system's prompt stays the default.
  The setting is `prompt=` in `ENVARC:Limpet/Shell.conf`.
- **TAB knows a command's arguments.** After a command Limpet has a
  definition for, TAB also offers the command's keywords (`Copy a t` gives
  `TO`), only drawers where the command takes a drawer (`CD`, `MakeDir`,
  `Assign`, `Path`), and the allowed words where it takes one of a few
  (`apkg` and its commands). Definitions for 43 AmigaDOS commands and for
  apkg come with Limpet; the keywords were read from the commands on
  mainline AROS and on AROS One 1.3. A text file in
  `ENVARC:Limpet/Completions` adds or replaces one. TAB on an empty word,
  on a path and on a quoted word works as before.
  See [prompt-and-completion.md](prompt-and-completion.md).

Fixed:

- `ssh`, `scp`, `ssh-keygen`, `ssh-copy-id` no longer depend on the Shell's
  stack size. Started from a Shell with the default stack (40960 bytes),
  they could stop with the system's "Stack extends out of range" requester
  while connecting to a server that offers the post-quantum key exchange
  (ML-KEM, the default of current OpenSSH). The programs now run on a stack
  of their own.
- `ssh`, `scp`, `ssh-copy-id`: Ctrl-C ends a wait for the server. Before,
  a program that waited for an answer (up to 30 seconds while connecting,
  up to 2 minutes during a copy) took the Ctrl-C only when the wait was
  over. While connecting and logging in it now stops at once; during a
  copy, `scp` first finishes the block in flight and removes its unfinished
  file from the server, and gives up on a server that has not answered for
  two seconds.
- `scp`: when an upload cannot be finished and its temporary file cannot be
  removed (the connection is gone), `scp` names the file that may be left
  on the server. The next upload of the same file writes over it.

## 0.12.2 (2026-11-18)

Changed:

- Moving the window costs the system less. A user reported that swinging
  the window around with the Opaque commodity slowed the whole system. The
  window is now a smart refresh window with one layer (before: simple
  refresh with GimmeZeroZero, two layers), so the system keeps what is
  covered or outside the screen and the terminal does not draw its rows
  again when the window moves or is uncovered. Measured on AROS One 1.3
  under QEMU with Opaque running: about 30 % more processor time left for
  other programs while the window is dragged, about 20 % more when part of
  it is outside the screen. See
  [verification-0.12.2.md](verification-0.12.2.md).

## 0.12.1 (2026-11-15)

0.12.0 was tagged and not released.

New:

- **`scp`** copies files and whole drawers between AROS and a server, over
  the server's SFTP service: `scp notes.txt user@host:`, `scp -r
  user@host:project Work:`. Local sources can be AmigaDOS patterns. A name
  before the colon that is a volume, device or assign is a local path;
  anything else, and everything with `user@`, is a server. In a window a
  large file shows its percentage; Ctrl-C stops the copy.
- `scp` writes each file under a temporary name and puts it in the target's
  place only when it is complete, in both directions: a copy that is
  stopped, fails or loses the connection leaves the old file whole.
- `scp` does not write two server names over each other when they are one
  name on AROS (`a:b.txt` and `a_b.txt`, `Foo` and `foo`), nor two sources
  with one name: the second is reported and the return code is 10.
- **`ssh-keygen`** makes Ed25519, ECDSA and RSA key pairs in the OpenSSH
  file formats, with an optional passphrase, and shows fingerprints (`-l`)
  and public keys (`-y`). It needs no network.
- **`ssh-copy-id`** logs in once with the password and adds the public key
  to the account on the server.
- The four programs share the login code of `ssh`: the same SSH drawer,
  `known_hosts` question, `config` entries and login methods.

Changed:

- `ssh`: its login code moved to a shared file. Ctrl-C pressed while it
  connects or logs in now ends it with "stopped" once the connection attempt
  is over (at most the 30-second timeout); the same holds for the new
  programs.

Found while testing uploads: with `e1000.device` 1.1 (AROS One 1.3), which
has a known fault, and on the mainline nightly of 2026-11-13 with the e1000
card under QEMU, where the cause is not established, the whole system can
stop responding while much data is sent. See
[SSH](../examples/ssh/README.md), "Known system problems".

Not included: port forwarding, an agent, an interactive `sftp`, IPv6.

No change to the terminal itself, its settings or the console handler. See
the [verification record](verification-0.12.1.md).

## 0.11.0 (2026-11-14)

New:

- **SSH client.** `ssh` is in the Limpet drawer for all three systems
  (mainline x86_64, Raspberry Pi, ABIv11). `ssh user@host` opens a remote
  shell in the window: the remote program's colours, full-screen programs
  such as Vim, window resizes, Ctrl-C to the remote side. `ssh user@host
  "command"` runs one command and returns its return code. Login with a
  key (also a passphrase-protected one), a password or the server's
  questions. An unknown server's key fingerprint is shown and asked about; a
  changed key is refused. Keys, `known_hosts` and `config` are OpenSSH
  files in `ENVARC:SSH`, or in `HOME/.ssh` when `HOME` is set. See
  [SSH](../examples/ssh/README.md).
- The cryptography is the [aros-crypto](https://github.com/tomaszstaniak/aros-crypto)
  kit (Mbed TLS 3.6.7): random numbers from the system on mainline, from
  jitterentropy on ABIv11, and no connection when that source fails.

Not in this version: scp and sftp, port forwarding, an agent, key
generation, IPv6.

Known problem of mainline AROS, found while testing: on the nightly build of
2026-11-13 under QEMU (e1000 network card) network traffic can stop the
whole system. It also happens with a network test that does not use `ssh`.

No change to the terminal itself, its settings or the console handler. See
the [verification record](verification-0.11.0.md).

## 0.10.1 (2026-11-14)

Changed:

- Mainline AROS built between 2026-10-24 and 2026-10-27 offers transparent
  windows but draws no frame around them. On those builds the window
  background now stays solid, as on any system without transparent
  windows; Preferences says so. Newer mainline builds are not affected.
- Preferences, Shell page, "Run now": when Fastfetch is chosen by its place
  and is not there, Preferences says so instead of sending a command that
  fails in the window.
- The Raspberry Pi archive's README no longer mentions a hosted AArch64
  system that the build was never meant for.

No change to themes, settings files or the console handler. The checks left
open in 0.10.0 were run for this release; see the
[verification record](verification-0.10.1.md).

## 0.10.0 (2026-11-13)

New:

- **Colour files of other terminals.** Limpet reads Ghostty and Kitty
  theme files and iTerm2 colour presets (`.itermcolors`) as they are. Put
  a downloaded file into the themes drawer, `ENVARC:Limpet/Themes`, and
  choose it in Preferences. Only colours are read from such a file. See
  [Themes](themes.md).
- **Limpet Preferences has three pages.** Appearance lists the themes,
  shows the chosen one's colours and has the terminal window show it at
  once; it opens the themes drawer and sets the font, its size and the
  window background. Shell is the command for a new Shell window, as
  before. Terminal sets scrollback and command history.
- **Ten popular schemes come with Limpet**: Dracula, Solarized Dark and
  Light, Catppuccin Mocha and Latte, Nord, Gruvbox Dark, Tokyo Night, One
  Dark and Rose Pine, each under its author's licence.
- **MagicWB and AmigaOS 3.1 themes**, with their palettes as the Workbench
  pens. A theme in Limpet's own format may now give pens 2 to 7
  (`pen2=` to `pen7=`).
- `theme=` and `--theme` take a theme's name as well as a path.
- "Bold text uses the bright colours" can be turned off, for schemes whose
  bright colours are not brighter versions of the normal ones.

Changed:

- A new Shell window set to run Fastfetch no longer shows the Shell's
  "object not found" when Fastfetch is not installed or not where it was
  chosen: it says so in one plain line and the Shell starts as usual.
- The Shell prompt's colours stay readable with any palette: the accent
  pen is never the text colour, and a pen too close to the background is
  shown in the text colour. The themes that came with Limpet look as before.
- A theme that cannot be used says why in the title bar; on Reload
  settings the window then keeps the theme it shows.

New for programs:

- Colour queries: `OSC 10`, `11`, `12` and `OSC 4` with `?`, `CSI ? 996 n`
  and mode 2031 (dark or light). See [Themes](themes.md#programs-that-ask-for-the-colours).

Experimental `LIMPET:` handler (separate archive):

- `AUTO` works as in `CON:`: the console opens without a window, and the
  window appears with the first read or write. A console that is never
  used shows nothing.
- `WINDOW0x...` (a console in the caller's own window) is no longer
  refused: the system's `CON:` handler opens that console.
- New, experimental: `LimpetCON ON` makes `CON:` open Limpet windows until
  `LimpetCON OFF` or the next reboot. Nothing is written to disk. See
  [Optional CON: replacement](limpet-handler.md#optional-con-replacement-experimental).

## 0.9.0 (2026-11-02)

New, experimental, off until chosen in Limpet Preferences:

- **Background opacity** makes the terminal's default background
  translucent. Text, cursor, selection, pictures and colours set by
  programs stay solid and sharp. It needs mainline AROS of 2026-10-27 or
  later on a 32-bit screen; elsewhere the setting is kept and the window
  stays solid. See [Window background](window-background.md).

## 0.8.0 (2026-10-29)

New:

- Project > Preferences opens Limpet Preferences, where a new Shell window
  can be set to run Fastfetch (compact, or with the AROS logo as a
  picture, with groups of lines left out) or a command of your own, once,
  after `S:Shell-Startup`. Run now tries it in the window. Use, Save and
  Cancel as in the system's preferences. See
  [A command for every new Shell window](session-start.md).

Fixed:

- Inline images remain visible when the next command line is edited and
  scroll with the surrounding text.

New for programs:

- The presentation query says whether written text is decoded as UTF-8,
  whether wide characters take two cells and combining marks join one
  (SDK 0.6.0, `limpet_text_utf8`). Without it a program cannot tell
  Limpet from a console that shows bytes as Latin-1.
- A program can ask which terminal it runs in and its version (operation
  14, `limpet_query_identity`), to show it, for example, in a system
  information listing.
- The presentation query confirms inline images (Kitty graphics subset,
  `limpet_has_kitty_graphics`), so a program can show a picture without
  reading the terminal's reply to a test image first.
- Automatic wrap can be turned off (`CSI ? 7 l`, DEC mode 7). Programs
  such as fastfetch use it to keep a long line to one row; before, its
  tail started a new row. The command line always wraps, and wrap is on
  again for the next command.

## 0.7.1 (2026-10-27)

For AROS ABIv11 x86_64, mainline AROS x86_64 and, as a test build, AROS on
the Raspberry Pi.

Fixed:

- Ctrl+click on a link to a local file (`file:///`) reported the result
  with OpenURL's messages, although such links go to Workbench. The title
  now says "File handed to Workbench", "Workbench could not open the file",
  or "File not found". A missing file is checked before the hand-over,
  because Workbench reports a program it could not start to nobody.

Changed:

- Archives are named after their target, `<system>-<arch>-<abi>-<platform>`:
  `Limpet-0.7.1-aros-x86_64-abiv11-pc.zip`,
  `Limpet-0.7.1-aros-x86_64-abiv1-pc.zip` and
  `Limpet-0.7.1-aros-aarch64-abiv1-raspi.zip`, with the handler archives
  named the same way. Earlier releases keep their names.
- The three systems are built with one `make target TARGET=<target>`.

## 0.7.0 (2026-10-24)

Also built for mainline AROS x86_64 and, as a test build, for AROS on the
Raspberry Pi (AArch64), from the same sources.

Fixed:

- Full-screen programs scrolled slowly, and after a held cursor key they
  kept moving for seconds after the key was released. Such a program sends
  one screen in many small writes, and Limpet redrew the window after each
  one, so the program waited for every partial redraw. Limpet now redraws
  once the program's output pauses, and up to about ten times a second while
  output keeps coming (less often when redrawing itself is slow, so the
  program keeps most of the machine). Long output such as `Type` of a large
  file also finishes several times sooner. Keys and window changes still
  redraw at once.
- While a full-screen program scrolled, the window was often seen half old
  and half new, with one line doubled where the halves met (it could look
  like larger letters appearing at the bottom). Limpet now prepares all
  changed lines first and puts them on screen in one go.
- A program that reads keys itself and writes a bare line feed (`\n`) in
  raw mode got stepped lines. In a Limpet window a line feed now returns to
  the left edge, as in the system console. A program that wants a line feed
  to move down only sends `CSI 20 l`.
- A second program reading or waiting on the same window got an error at
  once. Several programs can now read from one window; they get its input
  in turn. Several can wait for a key (`WaitForChar`) at once, each with
  its own timeout, also while another program reads.

Added:

- Synchronized output (`CSI ? 2026 h` / `l`): a program that marks where
  each screen update starts and ends is shown one whole update at a time,
  so a scrolling editor no longer shows lines of two screens at once. A
  program that leaves an update open is still shown after a quarter of a
  second. Programs that do not use the marks are drawn as before.
- Links to local files: an OSC 8 link `file:///Volume:path` (with `%XX`
  escapes for spaces and other bytes) opens with Ctrl+click as a Workbench
  double-click would, through its default tool. HTTP and HTTPS links still
  go to OpenURL. Remote hosts, relative and Unix paths are not accepted.
- The archive includes DejaVu Sans Mono Nerd Font, which is now the default
  font when no `font` is set in `Limpet.conf`. It has the file-type icons
  that `eza --icons` uses, drawn one cell wide. A font set in `Limpet.conf`
  is still used as before.
- Programs can ask Limpet (through the presentation query of the Limpet SDK)
  which text styles it draws, whether it opens OSC 8 links, and whether its
  font has the eza icons in one cell; eza uses this to decide on styles,
  `--hyperlink` and `--icons`.

Changes for programs:

- The window size in characters and pixels can be read with the console
  geometry packet `ACTION_CONSOLE_GETGEOMETRY` (`0x434f4e47`) proposed for
  AROS; see [protocols](protocols.md#dos-packets-public-console-geometry).
  Limpet windows and `LIMPET:` answer it. Other consoles, and older Limpet
  versions, refuse it with `ERROR_ACTION_NOT_KNOWN`.
- Several reads and `WaitForChar` calls can be out at once (up to 16 reads
  behind the one being served, 16 waiters). At the end of input every one
  of them is answered: reads with 0, waiters with true. A read still in
  line can be taken back with `XTY_ACTION_CANCEL`.
- In a Limpet window a bare line feed returns to the left edge (line feed
  mode, as `CON:`); `CSI 20 l` turns that off and `CSI 20 h` on again.

The experimental [LIMPET:](limpet-handler.md) handler has the same changes.

## 0.6.1 (2026-10-19)

Fixed:

- Letters typed on a keymap of another character set came out wrong:
  Limpet read every character above 127 as Latin-1, so on a Polish keymap
  ą arrived as ± and ż as ¿. Limpet now uses the character set chosen in
  Locale preferences (`ENV:CHARSET`, through codesets.library). Without
  that variable it keeps Latin-1, as before.
- After a full-screen editor quit, the Shell could receive a stray line and
  answer "object not found". Editors such as Helix send `ESC [ 0 SPACE q`
  (the xterm cursor-style reset) when they leave; 0.6.0 read it as the
  Amiga console's window-size query and answered on the input. That query is
  now answered only when it starts with the 8-bit CSI (0x9B), as with the
  cursor query.
- A program that waited for keys with `WaitForChar()` and read only when
  it answered true never noticed that its window had been closed, and the
  window stayed on "Closing: waiting for process". At the end of input
  `WaitForChar()` now answers true, so the next `Read()` returns 0. Writes
  to the closed window fail with `ERROR_DEVICE_NOT_MOUNTED` instead of
  `ERROR_BREAK`, which C libraries report as an interrupted call that
  programs retry.
- At 12 and 14 pixels, letters a pixel wider than the cell (w and W in Vera
  Mono) were drawn smaller and raised, which looked like a gap before them.
  They keep their height and baseline now.

New:

- Full-screen programs such as Helix fill the whole window: the margin
  around the text takes the colour of the cells next to it while a program
  uses the alternate screen, instead of a frame in the theme's background.
- Programs started in a Limpet window see `COLORTERM=truecolor` and can use
  24-bit colour (Helix shows its own theme with it). It is a local variable
  of the window's Shell; nothing is saved to `ENV:` or `ENVARC:`.

Changes for programs:

- `ESC [ 0 SPACE q` and `ESC [ SPACE q` (7-bit) get no answer any more; send
  the window-size query with the 8-bit CSI, `0x9B 0 SPACE q`.
- At the end of input (F5, Ctrl-\, a closed window) `WaitForChar()` answers
  true and `Read()` returns 0. A loop that reads while `WaitForChar(fh, 0)`
  is true must stop when `Read()` returns 0; `CON:` answers false there.
- Writes to a closed window fail with `ERROR_DEVICE_NOT_MOUNTED`.

The experimental [LIMPET:](limpet-handler.md) handler has the same fixes and
the margin colours. `COLORTERM` is set only for sessions that Limpet starts.

## 0.6.0 (2026-10-18)

For users:

- Ctrl-D, Ctrl-E and Ctrl-F work as in the system console: the program
  reading the window gets the break signal (Ctrl-D stops a running script).
- Ctrl-\ ends input, as in the system console: a program reading the
  window sees the end of its input; at the Shell's prompt the Shell ends.
  F5 still ends the window's input for good.

For programs:

- The Amiga console's window-size and cursor queries are answered
  (`CSI 0 SPACE q`, `CSI 6 n`), with the 8-bit or the 7-bit CSI, one-based
  as AmigaOS does.
- Shift+Enter can be told from Enter: a raw-mode program that sends
  `CSI > 4 ; 1 m` receives Shift+Enter as `CSI 27 ; 2 ; 13 ~`. The
  presentation query announces it with `XTY_INPUT_MODIFIED_ENTER`, which
  Limpet SDK 0.4.0 names. `CSI > 4 m`, `CSI > 4 n` and `CSI > m` turn it
  off, and it ends with raw mode like the other input modes.

The experimental [LIMPET:](limpet-handler.md) handler, still a separate
archive, has the same three: the Amiga console's reports, Ctrl-D/E/F and
Ctrl-\.

## 0.5.0 (2026-10-15)

Fixed:

- **A POSIX program that asked for the window size crashed** in a Limpet
  window up to 0.4.1. `ioctl(TIOCGWINSZ)` in the C library reads the size
  through `ACTION_DISK_INFO`'s `id_InUse`, which Limpet left 0, and died
  with "Illegal address access" in crt.library. It now gets the window's
  rows and columns, also after a resize: `ACTION_DISK_INFO` gives the
  window and a read-only console unit with the grid's size.

For users:

- Find in output: RAmiga+F or Ctrl+Shift+F finds text in the scrollback
  and on the screen; Up and Down go to older and newer matches, Esc goes
  back to where you were, RAmiga+V pastes into the search text. Output that
  arrives meanwhile does not move the view. The alternate screen of a
  full-screen program is not searched.
  [Details](search-and-settings.md#find-in-output).
- A settings file, `ENV:Limpet/Limpet.conf` (or `ENVARC:`): font and font
  size, theme, scrollback lines and command history length. A wrong file is
  ignored whole, with the line named in the title bar.
  Project > Reload settings applies the theme at once.
  [Details](search-and-settings.md#settings).
- The scrollback and the command history are allocated when the window
  opens, at the size set; with no settings they are as before (256 lines at
  160 columns, 32 commands).

For programs:

- Several processes writing to one Limpet console at once wait their turn
  instead of the later ones getting an error.
- The SDK stays 0.3.0: no header or library changed.

Separately, experimental and not in the Limpet archive or apkg:
[LIMPET:](limpet-handler.md), a Limpet window where a program would open
`CON:` (`Limpet-handler-experimental-0.5.0-abiv11.zip`). It does not
replace `CON:`.

## 0.4.1 (2026-10-13)

For users:

- Closing the window while a drop arrives no longer depends on how exec
  schedules interrupts: a small process answers drops while the window
  closes, and the port is freed after it has exited. 0.4.0's close relied
  on a uniprocessor exec. Not tested on an SMP exec; that the new close
  holds there rests on reading the code.

For programs:

- A program can take back a console read it still has out with
  `XTY_ACTION_CANCEL` (read only, by the packet's identity; see
  [the experimental guide](sdk/experimental.md)). Hardcode uses it at exit.
  Limpet 0.4.0 and earlier refuse it. The SDK stays 0.3.0: no header or
  library changed.

## 0.4.0 (2026-10-13)

For users:

- Icons dragged from Workbench onto the window put their full paths on the
  Shell's command line, at the cursor, quoted as the AROS Shell reads them.
  Nothing runs until Enter. Several icons at once, drawers and disks work;
  an icon without its object, a name that is not UTF-8, a running command,
  a program reading keys itself and an open history search are refused,
  with the reason in the title bar. [Details](capabilities.md#file-drop).
- A drop that arrives while the window closes is answered at once, so
  closing the window cannot wait for good on Wanderer (found in review
  before the release; checked with `tests/drop_close.c`).

For programs: nothing changes. The protocol and the SDK are as in 0.3.0.

## 0.3.0 (2026-10-11)

For users:

- The window title says what runs in the window: `Shell - Limpet` at the
  prompt, `Wait - Limpet` while a command runs, the program's own state
  when it reports one (`title demo: receiving - Limpet`), then `Shell`
  again. A program reports its state only once it is built with SDK 0.3.0
  or sends the sequence itself. A link under the pointer still shows its target there.
  Terminal messages follow the name (`| Copied`), report-only ones go after
  about four seconds, and key hints moved to the About window. Jobs started
  with `Run` are not shown. [Details](capabilities.md#window-title).
- Ctrl-R searches the commands typed in the window (the last 32): typing
  narrows, Ctrl-R again goes further back, Enter puts the command on the
  line without running it, Esc puts back what was there.
  [How](capabilities.md#history-search).
- Ctrl-C while a command runs gives one new prompt; it used to give two on
  one line.
- An image near the bottom of the window shows whole: with `C=0` the text
  scrolls up to make room and the cursor ends beside the image's last row.
  `clear` (`CSI 2 J`) removes images with the text, and a full-screen
  program starts on an alternate screen without old images.
- Images stay on their text row when the window is resized with lines in
  the scrollback; they used to vanish.
- A selection is dropped when the screen switches between main and
  alternate or the view moves in the history, even over blank text.
- The title is composed in a buffer Intuition is not drawing from.

For programs:

- OSC 0 and OSC 2 set the window title while the command that sent them
  runs, announced by the presentation query (known bit 64, `values[8]`,
  `XTY_FEATURE_TITLE`); SDK 0.3.0 has `limpet_osc_title()`. Limpet 0.2.x
  does not confirm the feature, and `CON:` prints the sequence as text.

Size: the program is 3,375,824 bytes, 18,288 more than 0.2.1 (+0.54 %). Checks:
[verification-0.3.0.md](verification-0.3.0.md).

## 0.2.1 (2026-10-11)

- HarfBuzz 14.5.0 (was 11.2.1): maintenance update, with upstream fixes in
  shaping and in handling damaged fonts. No new terminal features. The
  clusters of the shaping corpus draw the same as with 11.2.1. With a font
  whose tables are damaged, a cluster may now fall back to another font or
  lose a ligature where 11.2.1 still used the damaged table. Speed is
  not settled: long sessions showed redraws about 1.8x slower, with the
  emulator's window state not controlled; a shorter A/B run without that
  difference was too unsteady to rule out a smaller one. The program grows from 3,199,064 to
  3,357,536 bytes (+4.95 %). Source and build settings:
  [vendor/README.md](../vendor/README.md). Checks:
  [verification-0.2.1.md](verification-0.2.1.md).
- `make test-shaping-corpus`: every cluster of a fixed corpus as the
  renderer draws it, compared with the accepted output.
- `make abiv11-bench-shaping`: a shaping benchmark to run on AROS.

## 0.2.0 (2026-10-07)

For users:

- A selection stays while a program redraws other rows: a status line, a
  clock, a reply streaming below it. Output that changes or scrolls the
  selected text still clears it. Works during a drag, including selections
  larger than 1 KB.
- Erasing a whole row no longer joins it to the row above when the width
  changes later, so a redrawn status panel leaves no joined lines in the
  history.

For programs in raw mode, announced by the presentation query (known bit
32, `values[7]`):

- Bracketed paste, DEC mode 2004: a paste arrives as `CSI 200 ~` text
  `CSI 201 ~`, without the multi-line confirmation. Nothing else is put
  inside the frame; a paste cancelled with Esc still gets its end marker.
- Resize reports, DEC mode 2048: `CSI 48 ; rows ; cols ; height ; width t`
  at once and after each change.
- Wheel reports, private mode 2100: wheel steps as SGR mouse reports while
  buttons and drags stay with the terminal.
- When the console returns to cooked mode, these modes and mouse tracking
  1000/1002/1006 are turned off.

Protocol: version 1 unchanged; known bit 32 and `values[7]` are new, and
0.1.0 clients ignore both.

## 0.1.0 (2026-10-03)

First release, for AROS ABIv11 x86_64.
