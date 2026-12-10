#ifndef AROS_XTERM_SCREEN_MODEL_H
#define AROS_XTERM_SCREEN_MODEL_H
#include <stddef.h>
#include <stdint.h>
#include "hyperlink.h"
/* Every synchronous model response fits in this many bytes. */
#define XSCREEN_REPLY_CAPACITY 64
#define XSCREEN_TITLE_MAX 255
enum { XCOLOUR_DEFAULT_FG=1, XCOLOUR_DEFAULT_BG=2, XCOLOUR_SELECTED=4,
       XCOLOUR_RGB_FG=8, XCOLOUR_RGB_BG=16, XCOLOUR_INVERSE=32,
       XCOLOUR_UNDERLINE=64,
       /* the fg (bg) index 0..7 is an Amiga console pen, not an ANSI colour;
          set only by SGR 30-37 (40-47) in pen mode, cleared by any other fg (bg) */
       XCOLOUR_PEN_FG=128, XCOLOUR_PEN_BG=256 };

typedef struct XTermCell {
    uint32_t ch;
    unsigned char fg, bg, bold, width; /* 1 normal, 2 lead, 0 continuation */
    uint32_t suffix[15];
    unsigned char length; /* 0 blank/continuation, 1..16 cluster scalars */
    unsigned char wrap; /* row-tail only: 1 soft wrap, 2 soft wrap with padding */
    unsigned short colour_flags; /* Default colours are not ANSI white/black. */
    uint32_t link_id; /* Zero plain; nonzero explicit token or invalid sentinel. */
    uint32_t fg_rgb, bg_rgb; /* 0xRRGGBB, active only when the matching flag is set. */
} XTermCell;

typedef struct XTermScreen {
    XTermCell *cells, *history;
    size_t capacity, history_capacity;
    unsigned rows, columns, cursor_row, cursor_column;
    unsigned scroll_top, scroll_bottom; /* Inclusive, zero-based. */
    unsigned history_lines, history_count, history_head, view_offset;
    XTermCell style;
    unsigned params[16], param_count;
    unsigned parser, discard, wrap_pending;
    uint32_t utf8_value;
    unsigned utf8_remaining, utf8_low, utf8_high;
    /* The bytes of an unfinished UTF-8 sequence, kept for byte_table. */
    unsigned char utf8_raw[4];
    unsigned utf8_raw_length;
    /* Text that is not UTF-8 (an 8-bit program's output): bytes 0x80-0xFF
     * as code points, [byte - 0x80], 0 for none. NULL: U+FFFD for each.
     * screen_init takes the table of screen_set_byte_table. */
    const unsigned short *byte_table;
    size_t cluster_cell;
    uint32_t cluster_previous;
    int32_t cluster_state;
    unsigned cluster_active;
    XTermCell *alternate;
    /* Second history-sized buffer: with it, width changes reflow instead of
     * cropping (screen_attach_reflow). Swapped with history on each reflow. */
    XTermCell *reflow_spare;
    unsigned alternate_active, buffer_generation, cursor_visible;
    /* AROS console sessions: SGR 30-37/40-47 select screen pens, as in CON: */
    unsigned amiga_pens;
    /* Line feed mode (ANSI mode 20, console.device M_LNM): set, a line feed
     * also returns the carriage. 0 follows the session: on with amiga_pens,
     * as console.device starts (RKM: the default is set), off in VT. CSI 20 h
     * makes it 1 (set), CSI 20 l 2 (reset); screen_init returns to 0. */
    unsigned newline_mode;
    unsigned saved_row, saved_column, saved_wrap;
    unsigned saved_scroll_top, saved_scroll_bottom;
    unsigned saved_history_count, saved_history_head, saved_view_offset;
    XTermCell saved_style;
    /* ESC 7 / ESC 8 (DECSC, DECRC): the cursor and style a program saved. */
    unsigned cursor_saved, cursor_saved_row, cursor_saved_column, cursor_saved_wrap;
    XTermCell cursor_saved_style;
    unsigned csi_private, csi_gt, param_started;
    unsigned csi_intermediate;
    /* The sequence began with the 8-bit CSI (0x9B), as Amiga programs write
     * it; replies to it use the same introducer. Only with amiga_pens. */
    unsigned csi_c1;
    /* Latched at CSI entry. The transport clears this on input-owner change
     * so a fragmented old query cannot answer a new reader. */
    unsigned csi_reply_enabled,escape_reply_enabled;
    unsigned mouse_tracking, mouse_sgr, mouse_generation;
    /* DEC 7 reset: a glyph at the right margin replaces the last column
     * instead of starting a new row (fastfetch keeps long lines to one row). */
    unsigned no_autowrap;
    unsigned bracketed_paste;   /* DEC 2004: the client wants pastes framed */
    unsigned resize_report;     /* DEC 2048: the client wants size changes in band */
    /* DEC 2026 (synchronized output): set while the client says a frame is
     * still being written; sync_ends counts the ends, so a whole frame that
     * arrives in one read is still seen as complete. */
    unsigned sync_update;
    unsigned long sync_ends;
    /* DEC 2031: the client wants to hear when the colours change between a
     * dark and a light background (answered as CSI ? 997 ; 1 or 2 n). */
    unsigned colour_scheme_report;
    /* What the frontend draws with, for programs that ask (OSC 10, 11, 12,
     * 4 with "?", CSI ? 996 n): palette 0..15, then foreground, background
     * and cursor. Unknown until screen_set_colours: no answers before. */
    uint32_t colours[19];
    unsigned colours_known;
    char osc_colour[16];
    unsigned wheel_report;      /* private 2100: wheel steps as SGR reports, buttons not taken (hardcode L5) */
    unsigned modify_enter;      /* CSI > 4 ; 1 m: Shift+Enter as CSI 27;2;13~ in raw mode (Bishop) */
    /* Optional synchronous reply sink; must copy bytes and not reenter this
     * model. The transport decides whether a client may receive replies. */
    void (*reply)(void *, const unsigned char *, size_t);
    void *reply_context;
    /* Optional APC sink (Kitty graphics). With none, APC is discarded as
     * before. Payload bytes never reach the grid; runs arrive in order
     * between BEGIN and END or ABORT. Set after screen_init. */
    void (*apc)(void *, int event, const unsigned char *, size_t);
    void *apc_context;
    /* Full-screen upward scrolls so far, for anchoring images to text. */
    unsigned long scroll_count;
    /* Rows pushed into the primary history so far, and changes of its layout
     * (a resize, a reflow). Within one layout, logical row r is line
     * history_pushed - history_count + r of everything ever kept, so a
     * position stays put while output arrives and old lines fall out.
     * Scrollback search (output_search.h) counts on it. */
    unsigned long history_pushed, layout_serial;
    /* Bytes that may change what is shown. APC payload and discarded
     * control strings do not count, so a frontend can skip redrawing while
     * an image is still arriving. Only differences are meaningful. */
    unsigned long visible_bytes;
    XHyperlinks *links;
    uint32_t active_link, saved_link;
    char osc_target[XHYPERLINK_LIMIT];
    unsigned osc_phase, osc_length, osc_invalid, osc_params;
    /* Window title from OSC 0/2: valid UTF-8 without controls, at most
     * XSCREEN_TITLE_MAX bytes, NUL-terminated; empty means "none".
     * title_serial counts every accepted OSC 0/2 (an equal text too), so a
     * frontend sees a new title even when the text did not change. */
    char title[XSCREEN_TITLE_MAX + 1], osc_title[XSCREEN_TITLE_MAX];
    unsigned long title_serial;
} XTermScreen;

/* Caller owns both storage arrays. Coordinates are zero-based.
 * Resize keeps the top-left rectangle, clamps the cursor, resets scrolling
 * margins to the full screen, and resets history on width changes, unless
 * reflow storage is attached (see screen_attach_reflow).
 * Counts are cells, not bytes.
 * LF preserves the column. UTF-8 scalars wrap on the next glyph.
 * Wide scalars occupy a width=2 lead and a width=0 blank continuation.
 * Erasing/overwriting either half removes the entire pair. Explicit cursor
 * motion counts columns and may land on either half. Extended graphemes use
 * Unicode 17 boundaries and at most 16 inline scalars. Overflow emits U+FFFD
 * in a fresh cell and resets attachment; controls and resize break attachment.
 * Incomplete UTF-8 survives writes; invalid subsequences emit U+FFFD.
 * CSI H/f, A/B/C/D/E/F/G/`/d, J/K, IL/DL (L/M), DECSTBM (r) and
 * basic/indexed/RGB SGR,
 * including inverse video (7/27) and single underline (4/24). DECSTBM uses
 * one-based inclusive rows; LF/automatic wrap scroll within valid margins.
 * Partial-region scrolling does not enter primary scrollback. Alternate
 * screen entry starts with full margins and exit restores primary margins.
 * IL/DL affect cursor-through-bottom-margin rows only, start in column one,
 * and do not append to scrollback; outside the margins they have no effect.
 * Colon-form SGR is not implemented.
 * OSC 8 attaches links. OSC 0 and OSC 2 set `title` (see its comment); a
 * malformed, overlong or control-carrying title is dropped whole.
 * Optional CSI ?1049 h/l snapshots/restores the primary screen, cursor/style
 * and history. Resize crops both screens. Alternate output has no history.
 * CSI ?25 h/l controls cursor visibility. An optional synchronous reply sink
 * handles CSI 18 t size, CSI 5 n status and CSI [ ? ] 6 n cursor queries.
 * Coordinates are live, one-based physical cells (no origin mode yet).
 * Native CSI 0 space q is
 * not a size query in VT mode: it conflicts with DECSCUSR cursor styling.
 * With amiga_pens (an AROS console session) the Amiga console's own forms
 * apply as console.device implements them: a bare 0x9B outside a UTF-8
 * sequence starts a CSI (valid UTF-8 never has a lone continuation byte),
 * CSI [0] SPACE q answers the window bounds 0x9B "1;1;rows;columns r", and
 * CSI 6 n answers the cursor with the introducer the query used. Values are
 * one-based, as AmigaOS and mainline AROS (d6ac4e1b27) send them; the
 * console.device of ABIv11 answers both one lower.
 */
/* XSCREEN_APC_ERASE (no bytes): the visible screen was erased whole (ED 2)
 * or the alternate screen was entered; images placed on the screen now
 * shown go with the text (Kitty graphics, "Interaction with other terminal
 * actions"). Sent outside any APC string. */
enum { XSCREEN_APC_BEGIN, XSCREEN_APC_DATA, XSCREEN_APC_END, XSCREEN_APC_ABORT, XSCREEN_APC_ERASE };
int screen_init(XTermScreen *, XTermCell *, size_t, unsigned, unsigned);
/* The byte_table screen_init gives the screens it sets up from now on. */
void screen_set_byte_table(const unsigned short *table);
/* Buttons 0..2, wheel 64/65, button-motion 32..34 in mode 1002;
 * coordinates zero-based; modifiers VT bits 4/8/16.
 * Returns zero for disabled/invalid/unrepresentable events or a small buffer. */
size_t screen_mouse_encode(const XTermScreen *, unsigned, unsigned, unsigned,
                           unsigned, int, unsigned char *, size_t);
/* Mode 2100: one SGR report per wheel step (64 up, 65 down, with the
   modifier bits), while buttons and drags stay with the terminal. 0 when
   the mode is off, the cell is outside or out is too small. */
size_t screen_wheel_encode(const XTermScreen *s, int up, unsigned col, unsigned row,
                           unsigned modifiers, unsigned char *out, size_t capacity);
/* Turn off every input report a client can turn on: mouse 1000/1002/1006,
   bracketed paste 2004, resize 2048, wheel 2100. Used when a native console
   returns to cooked mode, so the Shell and the next program start clean. */
void screen_reset_input_modes(XTermScreen *);
unsigned screen_scalar_width(uint32_t);
int screen_attach_history(XTermScreen *, XTermCell *, size_t);
/* Optional disjoint caller-owned snapshot storage, at least capacity cells. */
int screen_attach_alternate(XTermScreen *, XTermCell *, size_t);
/* Optional disjoint caller-owned storage of exactly the history's size,
 * attached after the history. With it, a width change on the primary screen
 * rejoins soft-wrapped rows (history and screen) and wraps them again at the
 * new width; text, attributes, links and the cursor's place in the text are
 * kept. The alternate screen is still cropped. Without it, resize crops. */
int screen_attach_reflow(XTermScreen *, XTermCell *, size_t);
int screen_resize(XTermScreen *, unsigned, unsigned);
void screen_write(XTermScreen *, const unsigned char *, size_t);
/* Leading bytes that are APC payload: they can produce no reply and may be
 * written in one call even where replies are fed one byte at a time. */
size_t screen_bulk_length(const XTermScreen *, const unsigned char *, size_t);
uint32_t screen_cell(const XTermScreen *, unsigned, unsigned);
/* Positive delta moves into history; negative returns towards live output. */
/* Scroll the screen up by count lines as line feeds at the bottom would
 * (history, scroll_count), keeping the cursor's column; for an image that
 * needs room below the cursor. Only with full-screen margins: a partial
 * region does not move images, so nothing is done. Returns the lines
 * scrolled. */
unsigned screen_index_lines(XTermScreen *, unsigned count);
void screen_scroll_view(XTermScreen *, int);
XTermCell screen_view_cell(const XTermScreen *, unsigned, unsigned);
/* Logical rows: oldest retained history first, then live rows. */
XTermCell screen_line_cell(const XTermScreen *, unsigned, unsigned);
/* The same logical row's cells (columns of them), or NULL past the end.
 * Valid until the next write, resize or attach. */
const XTermCell *screen_line_row(const XTermScreen *, unsigned);
/* The frontend's colours, after every change of theme (and after
 * screen_init, which forgets them). With DEC 2031 set, a change between a
 * dark and a light background is reported through the reply sink. */
void screen_set_colours(XTermScreen *, const uint32_t ansi[16], uint32_t foreground, uint32_t background,
                        uint32_t cursor);
#endif
