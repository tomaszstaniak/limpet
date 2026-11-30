# Prompt and TAB completion

## Prompt

Limpet can set the prompt of the Shell windows it opens. Choose it in
**Project > Preferences**, on the **Shell** page, under **Prompt**:

| Choice | Looks like | The Shell command behind it |
| --- | --- | --- |
| As the system sets it | `1.Work:project> ` on a stock system | none |
| Current drawer | `Work:project> ` | `Prompt "%S> "` |
| Drawer and last return code | `Work:project [0]> ` | `Prompt "%S [%R]> "` |
| Drawer and return code, in colours | the same, the drawer bold in the theme's bright blue, the code in grey | `Prompt` with colour sequences |

The number in brackets is the return code of the last command: 0 after
success, 5 after a warning, 10 or 20 after a failure.

The choice applies to windows opened afterwards. It works like the command
set on the same page: Limpet adds one `Prompt` line to the end of the Shell's
startup script, after `S:Shell-Startup`. A `Prompt` command of your own,
typed later or run from a script, replaces it as usual. Windows started
with `--from` or `--no-startup`, and Shells started inside a window
(`NewShell`, `Execute`), keep the system's prompt.

The setting is `prompt=system`, `path`, `status` or `colour` in
`ENVARC:Limpet/Shell.conf`.

## What TAB completes

TAB completes the word at the cursor; TAB again goes to the next match,
Shift+TAB to the one before.

When there is more than one match, a list of them opens under the command
line (over it when there is no room below). It shows eight matches at a
time and moves along as you go through them; the one that is in the line
is marked. Beside an option or a subcommand the list says what it does,
where the command's definition has a description. The title bar shows how
many matches there are and the description of the current one.

| In the list | Does |
| --- | --- |
| TAB, Shift+TAB | next match, the one before |
| Down, Up | the same |
| Page Down, Page Up | eight matches on, eight back |
| the mouse wheel | next match, the one before |
| a click on a row | takes that match and closes the list |
| Enter | after the arrow keys or the wheel: takes the match and closes the list. After TAB alone: runs the line, as it always did |
| Esc | closes the list and puts back what you had typed |
| any other key | closes the list and does its own job: type on, and the match stays |

The list is not part of the terminal's text: when it closes, what it
covered is there again.

![The list of matches after eza -- and TAB: options with their descriptions](screenshots/completion-list.png)

- The first word of the line: commands (the Shell's path, `C:`, resident
  commands and aliases).
- Any other word: files and drawers, and volumes and assigns when the word
  has no path yet.
- After a command Limpet knows, also the command's keywords, once you have
  typed a letter: `Copy notes.txt t` and TAB gives `TO`.
- Where the command takes a drawer, only drawers are offered: after `CD`,
  `MakeDir`, `Assign NAME`, `Path`.
- Where it takes one of a few words, those words: `apkg ` and TAB goes
  through `install`, `remove`, `search` and the other apkg commands.
- After a program with Unix-style options, the options, once you have
  typed `-`: `eza --so` and TAB gives `--sort`. After an option that takes
  one of a few words, those words: `eza --sort ` and TAB goes through
  `name`, `size`, `time` and the others; `--sort=` works the same.

Keywords, options and allowed words come first, before files and volumes.
A keyword that is already on the line is not offered again, and neither is
the name of the argument you are about to type (`DIR` after `CD`). A word
in quotes, a word with a path, and the word after `<` or `>` are always
completed as files. TAB never runs anything.

## Where the definitions come from

What TAB knows about a command is a small text file, a definition. Limpet
looks for the definition of the command on the line in this order and uses
the first it finds:

1. `ENVARC:Limpet/Completions/<command>`: your own.
2. `Completions/<command>` in the drawer of the program: the one a program
   brings along. Limpet looks where the Shell would load the program from
   (the current drawer, the Shell's path, `C:`), or in the drawer you typed
   (`Work:Tools/eza`).
3. `SYS:Packages/<command>/Completions/<command>`: a package installed by
   apkg in its usual place.
4. The definitions that come with Limpet: 43 AmigaDOS commands (`Copy`,
   `Delete`, `List`, `Assign`, `Protect`, `Search`, ...) and `apkg`, with
   its commands, their options and a description of each.

After `apkg run <package>`, TAB completes the arguments of the package's
program: `apkg run eza --so` and TAB gives `--sort`. Places 1 and 3 are
used, with the package's name. With `apkg --root Work:Apps run eza`, place
3 is that drawer: `Work:Apps/eza/Completions/eza`.

The packages of eza (from 0.23.5 revision 3) and Fastfetch (from 2.70.0
revision 6) bring their definitions; from revision 4 and revision 7 on
they also say what each option does. `apkg install eza` is all it takes.

The keywords of the AmigaDOS commands were read from the commands
themselves on mainline AROS and on AROS One 1.3. A few mainline commands
have keywords that ABIv11 does not; those are not offered on either
system.

## Learning a command: LimpetLearn

For a program that brings no definition, `LimpetLearn` in Limpet's drawer
writes one from what the program says about itself:

    LimpetLearn mytool

It runs `mytool --help`, reads the options, what the text says about each
of them and the list of subcommands, and writes
`ENVARC:Limpet/Completions/mytool`. TAB uses the file at once. For an
AmigaDOS command it runs `Command ?` instead and writes the template the
command prints:

    LimpetLearn Work:C/MyCopy

LimpetLearn chooses between the two by looking into the program file for
the text `--help`; `HELP` or `TEMPLATE` after the name decides it for you.
It always says which line it runs.

| Argument | Meaning |
| --- | --- |
| `COMMAND` | the command, as you would type it, without arguments |
| `HELP` | run it with `--help` |
| `TEMPLATE` | run it with `?` |
| `SHOW` | print the definition, write nothing |
| `REPLACE` | write over a definition that is already there |
| `TO file` | write to another file |
| `SUBCOMMANDS` | also run `mytool <subcommand> --help` for each subcommand and learn its options |

What to know before you use it:

- LimpetLearn starts the command. That is why it is a command of its own
  and not something TAB does. A program that does not know `--help` may
  take it for a file name; a command asked with `?` prints its template
  and is then given one empty argument, which most commands refuse or find
  nothing under. Learn commands you know, not ones that format, delete or
  restart.
- What it learns is as good as the help text. Option names are usually
  complete. The words a value may be are found when the text lists them
  (`[possible values: a, b]`, `<a|b|c>`, `{a,b,c}`); otherwise the option
  gets `<value>`, or `<file>` or `<dir>` when its value is named so.
- Subcommands are read from the list under a heading such as `Commands:`.
  Their own options are learned only with `SUBCOMMANDS`, because that
  starts the program once more for every subcommand. Subcommands of
  subcommands are learned by name only.
- The file is yours afterwards: edit it, add `dirs` or `values` lines, or
  delete it.

## Your own definitions

To teach TAB the arguments of another program or script, put a text file
named after the command into `ENVARC:Limpet/Completions`. For a script
called `Backup`:

    # ENVARC:Limpet/Completions/Backup
    template FROM/A,TO/A,MODE/K,VERIFY/S,QUIET/S
    dirs FROM TO
    values MODE full changed

For a program with Unix-style options:

    # ENVARC:Limpet/Completions/mytool
    option -v --verbose
    option -o --output <file>
    option --cache <dir>
    option --level <value>
    option --colour --color always auto never

| Line | Meaning |
| --- | --- |
| `template ...` | the command's AmigaDOS template, as `Backup ?` prints it |
| `dirs NAME ...` | these arguments take a drawer |
| `values NAME word ...` | this argument takes one of the words |
| `first word ...` | for a program without a template: its first word is one of these |
| `option NAME ...` | an option without a value; all its spellings on one line |
| `option NAME ... <value>` | the option takes a value that TAB cannot guess |
| `option NAME ... <file>`, `<dir>` | the value is a file, or a drawer |
| `option NAME ... word ...` | the value is one of the words |
| `in word ...` | the `option` and `first` lines below belong to these subcommands only |
| `in word/word` | ... to a subcommand of a subcommand |
| `#: text` | under an `option` line: what the option does |
| `#: word text` | under a `first` line: what that subcommand does |
| `# ...` | a comment |

For a program with subcommands, the options before the first `in` line
belong to every subcommand, the ones after it to the subcommands it names:

    # ENVARC:Limpet/Completions/mytool
    first build test run
    option --verbose
    in build run
    option --release
    option --target arm x86
    in test
    option --nocapture

After `mytool build --`, TAB offers `--release`, `--target` and
`--verbose`; after `mytool test --`, `--nocapture` and `--verbose`.

A subcommand may have subcommands of its own. Name them with a `first`
line in its part, and give their options in a part named with the path:

    # ENVARC:Limpet/Completions/mytool
    first remote build
    #: remote Manage the places to fetch from
    #: build Compile the project
    in remote
    first add remove
    #: add Register a remote
    option --all
    in remote/add
    option --fetch
    #: Fetch at once

After `mytool remote `, TAB goes through `add` and `remove`; after
`mytool remote add --`, it offers `--fetch`. Only `option` and `first`
lines may follow an `in` line.

A description is a line that starts with `#:`, right under the line it
describes. The list shows up to 79 bytes of it. Limpet 0.14.0 and 0.15.0
read such a line as a comment, so a definition with descriptions works
there too, without them.

Option names are compared with case (`-l` is not `-L`). TAB offers an
option's long spellings; the short one only when the option has no long
one.

The file's name is compared without case. Your file wins over every other
definition. For an alias only your own file and the package's are used,
because an alias need not take the arguments of the command it is named
after.

A file Limpet cannot read as a definition (an unknown line, a name that is
not in the template, more than 65536 bytes) is ignored as a whole, and
Limpet looks in the next place. Limpet 0.14.0 and 0.15.0 read at most
16384 bytes and know no `in word/word` and no `first` after `in`: keep to
that in a file you publish for them too.

## Definitions in a program's archive

If you publish a program for AROS, put its definition into a drawer
`Completions` beside the program, in a file named as the program:

    MyTool/
        mytool
        Completions/mytool

That is all: Limpet finds it when the drawer is on the Shell's path, when
the program is started with its path, and when apkg installed the package
(`SYS:Packages/mytool`). The file is plain text and no other program needs
it, so it does no harm on a system without Limpet.

For a program that already has a fish completion file, Limpet's source
has a converter:

    python3 tools/completions/from-fish.py mytool.fish >Completions/mytool

It takes the plain `complete -c` lines: the options, the words their
values may be, the subcommands, the options of each subcommand and the
descriptions. What a
fish file computes by running the program cannot be turned into a
definition; such values become `<value>`.

## Limits

- TAB itself never runs a command and does not read program files. A
  command is only run by `LimpetLearn`, when you ask.
- The keywords of AmigaDOS commands have no descriptions: a template
  holds none.
- Keywords are offered in the form the template has (`TO`), also when you
  typed lower case.
- A positional argument is recognised by counting the words before it. A
  command line that mixes keywords and plain words in unusual ways can
  make Limpet offer only drawers where a file is meant, or the other way
  round. What TAB leaves out can still be typed.
- A subcommand is recognised where it is typed right after the command
  or the subcommand before it, with only options between them.
- Several short options in one word (`-la`) are not looked into; an option
  among them that takes a value is not seen.
