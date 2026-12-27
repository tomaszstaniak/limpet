Limpet @VERSION@ for mainline AROS (ABIv1, x86_64)
=================================================

Limpet is a terminal for the AROS Shell, written for AROS and drawn with
Intuition and FreeType. It has:
- Unicode text: CJK, emoji, combining clusters;
- 16 and 24-bit colours and themes;
- selection, copy and paste;
- scrollback;
- the alternate screen used by full-screen programs;
- inline images through a documented subset of the Kitty graphics protocol.

Built for mainline AROS (ABIv1, x86_64) with the mainline GCC 10.5
toolchain and the SDK of the nightly build of 2026-11-24. It needs a nightly
build of 2026-11-24 or later; on an earlier one use Limpet 0.13.0.
Mainline binaries do not run on ABIv11 systems such as AROS One, and ABIv11
binaries do not run here.

Limpet does not replace the system console (CON:): programs that open
CON: themselves still get the system console window. An experimental
console handler, LIMPET:, comes as a separate archive and is not part of
this one.

Author: Tomasz Staniak, https://tomaszstaniak.com
Project: https://github.com/tomaszstaniak/limpet


About this build
----------------

This build has the same features as Limpet @VERSION@ for ABIv11; the
changes of each version are listed in doc/changes.md in the source
(https://github.com/tomaszstaniak/limpet).

New in 0.16.3
-------------

TAB completes the commands and options of apkg 1.1, with a description of
each. With an earlier apkg the list also shows commands that apkg does not
have yet.

New in 0.16.2
-------------

Programs that write letters in the system's 8-bit character set, such as
List, Dir and Echo, or C programs that follow the system language, showed
replacement marks in place of those letters. Limpet now reads such text in
the character set chosen in the Locale preferences (ENV:CHARSET), or as
Latin-1 when none is set. UTF-8 text shows as before. Known issue, please
report: in rare cases 8-bit text that also reads as UTF-8 (an accented
capital letter followed by certain signs) shows as another character.

A Shell in Limpet sets LANG to C.UTF-8, unless LC_ALL, LC_CTYPE or LANG is
set already, so C programs that take their locale from LANG write UTF-8.

New in 0.16.1
-------------

The list of TAB matches takes the arrow keys and the mouse: Up and Down
move by one, Page Up and Page Down by eight, the wheel by one, a click
takes a match. Enter takes the match once you have moved with the arrows
or the wheel (after TAB alone it runs the line, as before). Esc closes
the list and puts back what you had typed.

New in 0.16.0
-------------

TAB shows its matches. With more than one match a list opens under the
command line, eight at a time, the current one marked. Beside an option
or a subcommand the list says what it does, where the command's
definition has a description; the title bar shows the same for the
current match. The list closes when you type on.

"apkg " and TAB lists apkg's commands with what each does. The packages
eza 0.23.5 revision 4 and Fastfetch 2.70.0 revision 7 bring descriptions
of their options. In your own definitions, a line "#: text" under an
option line is its description.

Subcommands of subcommands: a definition can give "remote add" its own
options (in remote/add). LimpetLearn now also reads what the help says
about each option and the list of subcommands; with SUBCOMMANDS it learns
the options of every subcommand as well.

New in 0.15.0
-------------

LimpetLearn, a Shell command in this drawer, teaches TAB the options of a
program that brings no completion list:

    LimpetLearn mytool

It runs "mytool --help" (or "Command ?" for an AmigaDOS command), reads
the options or the template from what the program prints and writes
ENVARC:Limpet/Completions/mytool. TAB completes the program's options
from then on. "LimpetLearn mytool SHOW" prints what it would write.
LimpetLearn starts the command, so use it for commands you know.

In a definition, a line "in build test" makes the option lines below it
belong to those subcommands only. "apkg --root DRAWER run package" is
completed like "apkg run package".

New in 0.14.0
-------------

TAB completes the options of Unix-style programs: after "-" it offers the
program's options, after an option that takes one of a few words it offers
the words (eza --sort, TAB: name, size, time, ...).

Programs bring their own definitions. Limpet reads Completions/<command>
from the program's drawer and from SYS:Packages/<command>, where apkg
installs. The packages eza 0.23.5 revision 3 and Fastfetch 2.70.0
revision 6 hold theirs: after "apkg install eza", "eza --so" and TAB gives
--sort. "apkg run eza --so" is completed the same way.

In your own file in ENVARC:Limpet/Completions, an option is one line:

    option -v --verbose
    option --output <file>
    option --colour always auto never

New in 0.13.0
-------------

Prompt: in Project > Preferences, Shell page, choose the prompt of new
Shell windows: the current drawer, the drawer with the last command's
return code, or both in colours. The system's prompt stays the default.

TAB knows the arguments of 43 AmigaDOS commands and of apkg. After such a
command it also offers the command's keywords once a letter is typed
(Copy a t, TAB: TO), only drawers where the command takes a drawer (CD,
MakeDir, Assign, Path), and apkg's commands after apkg. A text file in
ENVARC:Limpet/Completions teaches it another program:

    template FROM/A,TO/A,MODE/K,QUIET/S
    dirs FROM TO
    values MODE full changed

(the file is named as the command; template is what "Command ?" prints).

The SSH programs no longer stop with a "Stack extends out of range"
requester when started from a Shell with the default stack and the server
offers the newest key exchange (current OpenSSH does).

ssh and scp: Ctrl-C now ends a wait for the server. While connecting it
stops at once; during a copy scp finishes the block in flight and removes
its unfinished file first.

New in 0.12.2
-------------

Moving the window is lighter on the system. The window now keeps what is
covered or outside the screen, so dragging it (also with the Opaque
commodity) or uncovering it does not make the terminal draw its text again.


New in 0.12.1
-------------

Three more SSH programs are in the drawer, beside ssh:

    ssh-keygen                       make a key pair (asks for a passphrase)
    ssh-copy-id user@host            put its public half on a server
    scp notes.txt user@host:         copy a file to your home directory there
    scp user@host:notes.txt RAM:     and back
    scp -r Work:project user@host:backup
                                     a drawer with everything in it

ssh-keygen makes an Ed25519 key in the SSH drawer (-t ecdsa or -t rsa for
the other kinds, -f for another file). ssh-copy-id logs in once with your
password and adds the key to your account; after that ssh and scp log in
with the key.

scp copies between AROS and one server, over the server's SFTP service.
The server side is written [user@]host:path; a name before the colon that
is a volume, device or assign on this computer is taken as local, so
Work:file stays a local file. Local sources can be patterns (#?.txt). In
a Limpet window scp shows how far a large file is; Ctrl-C stops it.

A file arrives under a temporary name and replaces the target only when it
is complete, so a copy that stops in the middle leaves the old file as it
was. Two server names that would be one name on AROS (a:b and a_b, Foo and
foo) are not written over each other; the second is reported.

Known issue: on the nightly build of 2026-11-13 under QEMU with the e1000
network card, the system can stop responding during SSH transfers. The
cause is not known yet. If you see this on your computer, please report
it: https://github.com/tomaszstaniak/limpet/issues

New in 0.11.0
-------------

An SSH client, ssh, is in the drawer. In a Limpet window:

    SYS:Utilities/Limpet/ssh user@host
    SYS:Utilities/Limpet/ssh -p 2222 user@host "command"

The first form opens a remote shell in the window, with the remote
program's colours, full-screen programs such as Vim, and window resizes.
The second runs one command and gives its return code back to the Shell.
You log in with a key, a password or the server's own questions. The first
time a server is contacted, the fingerprint of its key is shown and you
are asked; a server whose key has changed is refused.

Keys and known_hosts are files in the formats of OpenSSH. They are in
ENVARC:SSH (id_ed25519, id_ecdsa, id_rsa, known_hosts, config), or in
HOME/.ssh when the HOME variable is set. A key made on another computer
can be copied there.

Random numbers for the encryption come from the system (entropy.resource).

Not included: port forwarding, an agent and IPv6. Use ssh in a Limpet
window; it was not tested in the system console.

The SSH programs contain libssh 0.12.2 (LGPL 2.1), Mbed TLS 3.6.7 (Apache 2.0) and
a file derived from AROS (AROS Public License); the texts are in Licenses.
Their source and build script are in the project repository
(examples/ssh, tools/build-ssh.sh), so they can be rebuilt with another
libssh.

Changed in 0.10.1
-----------------

On mainline AROS built between 2026-10-24 and 2026-10-27, which shows
transparent windows without their frame, the background stays solid.
Preferences, Shell page: "Run now" says so when the Fastfetch program
chosen there is not at its place.


New in 0.10.0
-------------

Colour files made for Ghostty, Kitty and iTerm2 work as themes, and
fifteen themes come with Limpet (see Themes below). Preferences has three
pages: Appearance (themes with a preview in the terminal, font, window
background), Shell and Terminal (scrollback, history).


New in 0.9.0
------------

Limpet's background can be transparent. Open Project > Preferences and set
Background opacity under Window background. This is experimental and off
until you choose it. It needs mainline AROS built on 2026-10-27 or later, on
a 32-bit screen. Text, the cursor, pictures and colours set by programs stay
solid.


Requirements
------------

- Mainline AROS (ABIv1), x86_64, built on 2026-08-29 or later: Ctrl-C
  reaches the program in the window through the system's task
  notification, which older builds lack. This version was tested on
  the mainline nightly of 2026-11-13, under QEMU.
- The system font FONTS:TrueType/OpenSans-Regular.ttf, and
  FONTS:TrueType/VeraMono.ttf when the bundled font is removed or another
  font is set (both installed with the system).
- freetype2.library (part of the system).


Install
-------

The drawer is self-contained. Nothing is copied into the system.

    apkg install limpet

puts it in apkg's packages drawer (apkg remove limpet takes it out).

By hand: mainline AROS does not come with UnZip. Unpack the archive on
another computer and copy the Limpet drawer and Limpet.info into
SYS:Utilities.
If you have installed an UnZip, this does the same:

    UnZip Limpet-@VERSION@-aros-x86_64-abiv1-pc.zip -d SYS:Utilities

This creates SYS:Utilities/Limpet. Any other location works too; keep
the drawer together, because fonts are looked up in PROGDIR:Fonts.


Run
---

From Workbench: double-click the Limpet icon. A Shell starts in the window.

From a Shell:

    SYS:Utilities/Limpet/Limpet
    SYS:Utilities/Limpet/Limpet --shell
        a Shell in the terminal, with the usual Shell start-up script

    SYS:Utilities/Limpet/Limpet --shell --no-startup
        the same, without the start-up script

    SYS:Utilities/Limpet/Limpet --theme SYS:Utilities/Limpet/Themes/light.theme --shell
        a different colour theme, by path or by name (--theme magicwb)

End the Shell with EndCLI, then close the window, or choose
Project > Close window.


Themes
------

Project > Preferences, Appearance, lists the themes and shows the chosen
one in the terminal at once. Included: dark (built in), light,
high-contrast, magicwb and amigaos31, and ten popular schemes (Dracula,
Solarized, Catppuccin, Nord, Gruvbox, Tokyo Night, One Dark, Rose Pine;
their licences are in Licenses/Themes-LICENSES.txt). Colour files of other schemes, made
for Ghostty, Kitty or iTerm2 (.itermcolors), work as they are: press "Open themes drawer" in
Preferences, put the downloaded file into the drawer that opens
(ENVARC:Limpet/Themes), and choose it from the list. Only colours are read
from such a file. Programs that set colours of their own keep them.

Settings
--------

Limpet reads ENV:Limpet/Limpet.conf when a window opens, or
ENVARC:Limpet/Limpet.conf when ENV: has none; without either it uses its
defaults. One key=value per line, # starts a comment:

    font=FONTS:TrueType/VeraMono.ttf   a monospace TrueType/OpenType font;
                                       without it, Fonts/DejaVuSansMNerd-
                                       FontMono-Regular.ttf from the drawer
    font_size=13                       8 to 20 pixels
    theme=light                        a theme by name, or a file's path
    scrollback=256                     100 to 1000 lines at 160 columns
    history=32                         1 to 500 commands

A line Limpet does not understand makes it ignore the whole file; the
title bar names the line. Each 100 lines of scrollback take about 2.7 MB.
Preferences sets all of these too. The theme changes at once with
Project > Reload settings; font, size,
scrollback and history apply to windows opened afterwards. --theme on the
command line wins over the file.


Menu
----

    Project > About Limpet...
    Project > Reload settings
    Project > Close window      RAmiga+Q
    Edit > Copy                 RAmiga+C
    Edit > Paste                RAmiga+V
    Edit > Find in output       RAmiga+F


Keys
----

    Ctrl-C                    break the command running in the Shell
    Ctrl-D / Ctrl-E / Ctrl-F  send that break signal to the program
                              reading the window (Ctrl-D stops a script)
    Ctrl-\                    end input once (at the prompt: end the Shell)
    Up / Down                 earlier commands
    Ctrl-R                    search earlier commands (Enter: edit it,
                              Esc: back to the line as it was)
    TAB / Shift+TAB           complete a command, a path or a known
                              command's keyword or option; again for
                              the next
    Shift+PgUp / PgDn, wheel  scroll back through the output
    RAmiga+F / Ctrl+Shift+F   find text in the output (Up/Down: older and
                              newer, Enter: stay there, Esc: back)
    Ctrl+click on a link      open it (web links need OpenURL, files open
                              with their default tool); Ctrl+Shift+click
                              copies it
    drag icons onto the window  put their paths on the command line

    RAmiga+C / Ctrl+Shift+C   copy the selection
    RAmiga+V                  paste
    F5                        end the Shell's input (EOF); the Shell ends
    F4                        start the Shell again after it has ended


Features on this build
----------------------

    Shell in a window, Echo/$RC, redirection         yes
    Execute scripts, Run background jobs             yes
    Copy and paste, including into commands          yes
    Typing ahead during heavy output                 yes, in order, nothing lost
    Full-screen programs (alternate screen), resize  yes
    Width change keeps text and scrollback (reflow)  yes
    Unicode, CJK, emoji (monochrome)                 yes
    Kitty graphics, documented subset                yes
    Ctrl-C to break a running command                yes (see limitations)
    Selection kept while other rows are redrawn      yes
    Bracketed paste, resize and wheel reports        yes, for raw-mode programs
    Window title: running command and its state      yes
    Ctrl-R search through the command history        yes
    Icons dropped from Workbench give their paths    yes, at the Shell prompt
    Find in output                                   yes
    Settings file: font, theme, scrollback, history  yes
    Ctrl-D/E/F signals, Ctrl-\ end of input          yes
    Shift+Enter for raw-mode programs                yes, when the program
                                                     asks
    POSIX pseudo-terminal (PTY)                      no; the PTY is a separate
                                                     preview for mainline only


Known limitations
-----------------

- Ctrl-C goes to the Shell and the command it runs, not to jobs started
  with Run. The terminal follows the Shell through the system's task
  notification (task.resource) and sends no break once it has ended.
  Programs that never check for a break cannot be stopped this way, as in
  the system console.
- The window title names the command the Shell runs. Jobs started with
  Run and processes a command starts are not shown. Characters outside
  Latin-1 in a program's title show as '?'.
- Ctrl-R searches only the commands typed in this window (the last 32,
  or as many as history= says); Find (RAmiga+F) searches the output.
- Find compares letters exactly, except A-Z with a-z; it has no patterns,
  and a full-screen program's own history is not in the window to search.
- Dropped icons go only to the Shell's own command line. A program that
  reads keys itself (an editor, a full-screen program) gets nothing, and
  neither do LimpetPTY sessions. Names that are not UTF-8 text (for
  example a Latin-1 "é") are refused, because Limpet sends commands to the
  Shell as UTF-8.
- A drop of a file name containing " is refused; drop those names
  separately.
- Commands that take patterns (List, Copy, Delete) still read #?()[]|~
  in a dropped name as pattern characters.
- F5 ends the input of the whole Shell session, not just of the running
  program.
- A Run whose output is redirected to a file leaves the file empty; that
  comes from the system's Run.
- Kitty graphics: raw RGB/RGBA only, no PNG, no compression, no animation
  frames; 16 images, 1024x1024 pixels each.
- The colour emoji font (Noto Color Emoji) is not included.
- After the window's width changes, a view scrolled back into the history
  returns to the live screen, and a selection is cleared. Text and
  scrollback are kept and rewrapped. Full-screen programs redraw
  themselves at the new size.
- Inline images placed above text follow it only approximately when the
  width changes; a height change keeps them on their row.


Uninstall
---------

    Delete SYS:Utilities/Limpet ALL
    Delete SYS:Utilities/Limpet.info



Limpet makes no assigns. Settings saved from Preferences or written by
hand stay; delete them with
    Delete ENVARC:Limpet ENV:Limpet ALL


Licences
--------

- Limpet, including its icon: MIT licence, LICENSE.txt.
- FreeType is not included; the system's freetype2.library is used.
- HarfBuzz 14.5.0: Licenses/HarfBuzz-COPYING.txt.
- utf8proc 2.11.0: Licenses/utf8proc-LICENSE.md.
- Unicode 17.0 character data (character width table), Unicode License
  v3: Licenses/Unicode-3.0.txt.
- Unifont 17.0.03 (Fonts/Unifont.otf), used under the SIL Open Font License
  1.1: Licenses/Unifont-OFL-1.1.txt, with the release's notices in
  Licenses/Unifont-COPYING.txt.
- Noto Emoji (Fonts/NotoEmoji.ttf), SIL Open Font License 1.1:
  Licenses/NotoEmoji-OFL.txt.

The fonts are unmodified.
