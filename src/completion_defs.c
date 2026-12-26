/* Made by tools/completions/make-defs.py from data/completions. Do not edit. */
#include "completion_defs.h"
#include <stddef.h>

static const struct { const char *name, *text; } definitions[] = {
    { "AddBuffers", "template DRIVE/A,BUFFERS/N\ndirs DRIVE\n" },
    { "Alias", "template NAME,STRING/F\n" },
    { "apkg", "first search show install list update outdated recent upgrade rollback remove verify info requires sources download extract discover doctor run open place cache import self-update\n#: search Search available packages\n#: show Show package details and requirements\n#: install Install a package\n#: list List installed packages\n#: update Refresh the package catalogue\n#: outdated List installed packages with updates\n#: recent List applications recently added to the catalogue\n#: upgrade Install a newer version or revision\n#: rollback Restore the previous package revision\n#: remove Remove a package; keep locally modified files\n#: verify Check installed files for changes\n#: info Show the installed package record\n#: requires Check what a package needs, on this system\n#: sources List, enable or disable software sources\n#: download Save an archive of AROS Archives in the current drawer\n#: extract Extract an archive of AROS Archives into a new drawer\n#: discover Search a project index for similar projects\n#: doctor Report installation and recovery problems\n#: run Start an installed application\n#: open Open an installed package's drawer on the desktop\n#: place Show or change install locations\n#: cache Show or clear the saved archives\n#: import Import the applications of arospkg 0.8\n#: self-update Update apkg and its PkgManager\noption --root <dir>\n#: Package directory (default: SYS:Packages)\noption --plain\n#: Disable formatting and progress output\noption --color always auto never\n#: Colour output\noption --json\n#: Output search, list, outdated and recent as JSON\noption --all\n#: With outdated: every package; with upgrade: all that can be upgraded\noption --yes\n#: Carry out an install plan that changes other packages\noption --dry-run\n#: Preview install, remove, upgrade or rollback; change nothing\noption --keep-rejected\n#: Keep a download that fails verification, for a report\noption --verbose\n#: Also show download addresses and file locations\noption --check\n#: With run or self-update: say what would happen, change nothing\noption --help\noption --version\n#: Show version and build information\nin install\noption --to <dir>\n#: Install into this drawer, for example Work:Programs\noption --remember\n#: With --to: use this drawer for later installations too\noption --testing\n#: Accept a Testing release\noption --experimental\n#: Accept an Experimental release too\nin upgrade\noption --testing\n#: With a name: accept a Testing release\noption --experimental\n#: With a name: accept an Experimental release too\nin show\noption --testing\n#: Show the release that --testing would install\noption --experimental\n#: Show the release that --experimental would install\nin search\noption --maturity stable testing experimental unknown\n#: Only releases of this level\nin list\noption --maturity stable testing experimental unknown\n#: Only releases of this level\nin sources\nfirst enable disable\n#: enable Use a source\n#: disable Stop using it; installed applications stay\nin download\noption --to <dir>\n#: Save it in this drawer\nin extract\noption --to <dir>\n#: Extract it into this drawer\nin place\noption --category <value>\n#: The drawer is for the applications of a category\noption --default\n#: The drawer is for all applications without a rule\noption --forget\n#: Remove the rule\noption --leave <dir>\n#: Remove a location from the list; its files stay\nin recent\noption --limit <value>\n#: At most this many (default 10; 0 = all)\noption --days <value>\n#: Added in the last n days\noption --since <value>\n#: Added on or after YYYY-MM-DD\noption --added\n#: Only new applications, not new versions\noption --builds\n#: Also new builds of older applications\noption --since-last-update\n#: What the last apkg update brought\nin import\noption --later\n#: Keep arospkg 0.8 in charge until you import them\nin self-update\noption --drawer <dir>\n#: Update this apkg with the installation in the drawer\noption --apkg-only\n#: Update this apkg on its own, without PkgManager\noption --recover\n#: Finish or undo an update that was interrupted\noption --repair\n#: Give the system back its own apkg after an update by arospkg 0.8\nin discover\noption --service <value>\n#: The index to ask (default: APKG_DISCOVER)\nin cache\noption --clear\n#: Remove all saved archives\noption --limit <value>\n#: The most MiB to keep; 0 keeps none\n" },
    { "Assign", "template NAME,TARGET/M,LIST/S,EXISTS/S,DISMOUNT/S,DEFER/S,PATH/S,ADD=APPEND/S,PREPEND/S,REMOVE/S,VOLS/S,DIRS/S,DEVICES/S\ndirs TARGET\n" },
    { "Avail", "template CHIP/S,FAST/S,TOTAL/S,FLUSH/S,H=HUMAN/S\n" },
    { "Break", "template PROCESS/N,PORT,NAME/K,C/S,D/S,E/S,F/S,ALL/S\n" },
    { "CD", "template DIR\ndirs DIR\n" },
    { "ChangeTaskPri", "template PRI=PRIORITY/A/N,PROCESS/N\n" },
    { "Copy", "template FROM/M/A,TO/A,PAT=PATTERN/K,BUF=BUFFER/K/N,ALL/S,DIRECT/S,CLONE/S,DATES/S,NOPRO/S,COM=COMMENT/S,QUIET/S,NOREQ/S,ERRWARN/S,MAKEDIR/S,MOVE/S,DELETE/S,HARD=HARDLINK/S,SOFT=SOFTLINK/S,FOLNK=FORCELINK/S,FODEL=FORCEDELETE/S,FOOVR=FORCEOVERWRITE/S,DONTOVR=DONTOVERWRITE/S,FORCE/S,NEWER/S\n" },
    { "Date", "template DAY,DATE,TIME,TO=VER/K\n" },
    { "Delete", "template FILE/M/A,ALL/S,QUIET/S,FORCE/S,FOLLOWLINKS/S\n" },
    { "Dir", "template DIR,OPT/K,ALL/S,DIRS/S,FILES/S,INTER/S\ndirs DIR\n" },
    { "Echo", "template /M,NOLINE/S,FIRST/K/N,LEN/K/N,TO/K\n" },
    { "Eval", "template VALUE1/A,OP,VALUE2/M,TO/K,LFORMAT/K\n" },
    { "FailAt", "template RCLIM/N\n" },
    { "Fault", "template NUMBERS/N/M\n" },
    { "Filenote", "template FILE/A,COMMENT,ALL/S,QUIET/S\n" },
    { "Get", "template NAME/A\n" },
    { "GetEnv", "template NAME/A\n" },
    { "Info", "template DISKS/S,VOLS=VOLUMES/S,ALL/S,BLOCKS/S,DEVICES/M\n" },
    { "Join", "template FILE/M/A,AS=TO/K/A\n" },
    { "List", "template DIR/M,P=PAT/K,KEYS/S,DATES/S,NODATES/S,TO/K,SUB/K,SINCE/K,UPTO/K,QUICK/S,BLOCK/S,NOHEAD/S,FILES/S,DIRS/S,LFORMAT/K,ALL/S\n" },
    { "Lock", "template DRIVE/A,ON/S,OFF/S,PASSKEY\ndirs DRIVE\n" },
    { "MakeDir", "template NAME/M/A,ALL/S\ndirs NAME\n" },
    { "MakeLink", "template FROM/A,TO/A,HARD/S,FORCE/S\n" },
    { "Mount", "template DEVICE/M,FROM/K\n" },
    { "Path", "template PATH/M,ADD/S,SHOW/S,RESET/S,REMOVE/S,QUIET/S,HEAD/S\ndirs PATH\n" },
    { "Protect", "template FILE/A,FLAGS,ADD/S,SUB/S,ALL/S,QUIET/S\n" },
    { "Relabel", "template DRIVE/A,NAME/A\ndirs DRIVE\n" },
    { "Rename", "template FROM/A/M,TO=AS/A,QUIET/S\n" },
    { "Resident", "template NAME,FILE,REMOVE/S,ADD/S,REPLACE/S,PURE=FORCE/S,SYSTEM/S\n" },
    { "Search", "template FROM/M,SEARCH/A,ALL/S,NONUM/S,QUIET/S,QUICK/S,FILE/S,PATTERN/S,CASE/S,LINES/N\n" },
    { "SetDate", "template FILE/A,WEEKDAY,DATE,TIME,ALL/S\n" },
    { "SetEnv", "template NAME,SAVE/S,STRING/F\n" },
    { "Sort", "template FROM/A,TO/A,COLSTART/K,CASE/S,NUMERIC/S\n" },
    { "Stack", "template SIZE/N\n" },
    { "Touch", "template NAME/A\n" },
    { "Type", "template FROM/A/M,TO/K,OPT/K,HEX/S,NUMBER/S\n" },
    { "Unalias", "template NAME\n" },
    { "Unset", "template NAME\n" },
    { "UnsetEnv", "template NAME,SAVE/S\n" },
    { "Version", "template NAME/M,MD5SUM/S,VERSION/N,REVISION/N,FILE/S,FULL/S,RES/S,ARCH/S\n" },
    { "Wait", "template TIME/N,SEC=SECS/S,MIN=MINS/S,UNTIL/K\n" },
    { "Which", "template FILE/A,NORES/S,RES/S,ALL/S\n" },
};

static unsigned fold(unsigned c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }

const char *completion_definition(const char *name)
{
    size_t i, k;
    for (i = 0; i < sizeof definitions / sizeof definitions[0]; ++i) {
        const char *have = definitions[i].name;
        for (k = 0; have[k] && fold((unsigned char)have[k]) == fold((unsigned char)name[k]); ++k) {}
        if (!have[k] && !name[k]) return definitions[i].text;
    }
    return NULL;
}

const char *completion_definition_name(unsigned n)
{
    return n < sizeof definitions / sizeof definitions[0] ? definitions[n].name : NULL;
}
