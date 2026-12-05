/**************************************************************************
 *   global.c  --  This file is part of GNU pico.                         *
 *                                                                        *
 *   Copyright (C) 1999-2011, 2013-2026 Free Software Foundation, Inc.    *
 *   Copyright (C) 2014-2026 Benno Schulenberg                            *
 *                                                                        *
 *   GNU pico is free software: you can redistribute it and/or modify     *
 *   it under the terms of the GNU General Public License as published    *
 *   by the Free Software Foundation, either version 3 of the License,    *
 *   or (at your option) any later version.                               *
 *                                                                        *
 *   GNU pico is distributed in the hope that it will be useful,          *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty          *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.              *
 *   See the GNU General Public License for more details.                 *
 *                                                                        *
 *   You should have received a copy of the GNU General Public License    *
 *   along with this program.  If not, see https://gnu.org/licenses/.     *
 *                                                                        *
 **************************************************************************/

#include "prototypes.h"

#include <ctype.h>
#include <string.h>
#include <strings.h>
#ifdef HAVE_TERM_H
#include <term.h>
#endif

/* Global variables. */
#ifndef PICO_TINY
volatile sig_atomic_t the_window_resized = FALSE;
		/* Set to TRUE by the handler whenever a SIGWINCH occurs. */
volatile sig_atomic_t resized_for_browser = FALSE;
		/* Same as above, but used by the file browser. */
#endif

bool on_a_vt = FALSE;
		/* Whether we're running on a Linux console (a VT). */
bool using_utf8 = FALSE;
		/* Whether we're in a UTF-8 locale. */
bool shifted_metas = FALSE;
		/* Whether any Sh-M-<letter> combo has been bound. */

bool meta_key;
		/* Whether the current keystroke is a Meta key. */
bool shift_held;
		/* Whether Shift was being held together with a movement key. */
bool mute_modifiers = FALSE;
		/* Whether to ignore modifier keys while running a macro or string bind. */

bool we_are_running = FALSE;
		/* Becomes TRUE as soon as all options and files have been read. */
bool more_than_one = FALSE;
		/* Whether more than one buffer is or has been open. */
bool report_size = TRUE;
		/* Whether to show the number of lines when the minibar is used. */

bool ran_a_tool = FALSE;
		/* Whether a tool has been run at the Execute-Command prompt. */
#ifndef PICO_TINY
char *foretext = NULL;
		/* What was typed at the Execute prompt before invoking a tool. */
#endif

int final_status = 0;
		/* The status value that pico returns upon exit. */

bool inhelp = FALSE;
		/* Whether we are in the help viewer. */
char *title = NULL;
		/* When not NULL: the title of the current help text. */

bool refresh_needed = FALSE;
		/* Did a command mangle enough of the buffer that we should
		 * repaint the screen? */
bool united_sidescroll = TRUE;
		/* Whether to scroll all lines sideways.  That is: whether to pan. */
bool focusing = TRUE;
		/* Whether an update of the edit window should center the cursor. */

bool as_an_at = TRUE;
		/* Whether a 0x0A byte should be shown as a ^@ instead of a ^J. */

bool control_C_was_pressed = FALSE;
		/* Whether Ctrl+C was pressed (when a keyboard interrupt is enabled). */

message_type lastmessage = VACUUM;
		/* Messages of type HUSH should not overwrite type MILD nor ALERT. */

linestruct *pletion_line = NULL;
		/* The line where the last completion was found, if any. */

bool also_the_last = FALSE;
		/* Whether indenting/commenting should include the last line of
		 * the marked region. */

char *answer = NULL;
		/* The answer string used by the status-bar prompt. */

char *last_search = NULL;
		/* The last string we searched for. */
int didfind = 0;
		/* Whether the last search found something. */

char *present_path = NULL;
		/* The current browser directory when trying to do tab completion. */

unsigned flags[4] = {0, 0, 0, 0};
		/* Our flags array, containing the states of all global options. */

int controlleft, controlright, controlup, controldown;
int controlhome, controlend;
#ifndef PICO_TINY
int controldelete, controlshiftdelete;
int shiftup, shiftdown;
int shiftcontrolleft, shiftcontrolright, shiftcontrolup, shiftcontroldown;
int shiftcontrolhome, shiftcontrolend;
int altleft, altright, altup, altdown;
int althome, altend, altpageup, altpagedown;
int altinsert, altdelete;
int shiftaltleft, shiftaltright, shiftaltup, shiftaltdown;
#endif
int mousefocusin, mousefocusout;
int operatorslash, operatorstar;
int operatorminus, operatorplus;

#ifdef ENABLED_WRAPORJUSTIFY
ssize_t fill = -COLUMNS_FROM_EOL;
		/* The relative column where we will wrap lines. */
size_t wrap_at = 0;
		/* The actual column where we will wrap lines, based on fill. */
#endif

WINDOW *topwin = NULL;
		/* The top portion of the screen, showing the version number of pico,
		 * the name of the file, and whether the buffer was modified. */
WINDOW *midwin = NULL;
		/* The middle portion of the screen: the edit window, showing the
		 * contents of the current buffer, the file we are editing. */
WINDOW *footwin = NULL;
		/* The bottom portion of the screen, where status-bar messages,
		 * the status-bar prompt, and a list of shortcuts are shown. */
int editwinrows = 0;
		/* How many rows does the edit window take up? */
int editwincols = -1;
		/* The number of usable columns in the edit window: COLS - margin. */
int margin = 0;
		/* The amount of space reserved at the left for line numbers. */
int sidebar = 0;
		/* Becomes 1 when the indicator "scroll bar" must be shown. */
#ifndef PICO_TINY
int *bardata = NULL;
		/* An array of characters that together depict the scrollbar. */
ssize_t stripe_column = 0;
		/* The column at which a vertical bar will be drawn. */
int cycling_aim = 0;
		/* Whether to center the line with the cursor (0), push it
		 * to the top of the viewport (1), or to the bottom (2). */
#endif

linestruct *cutbuffer = NULL;
		/* The buffer where we store cut text. */
linestruct *cutbottom = NULL;
		/* The last line in the cutbuffer. */
bool keep_cutbuffer = FALSE;
		/* Whether to add to the cutbuffer instead of clearing it first. */

openfilestruct *openfile = NULL;
		/* The list of all open file buffers. */
#ifdef ENABLE_MULTIBUFFER
openfilestruct *startfile = NULL;
		/* The first open buffer. */
#endif

#ifndef PICO_TINY
char *matchbrackets = NULL;
		/* The opening and closing brackets that bracket searches can find. */
char *whitespace = NULL;
		/* The characters used when visibly showing tabs and spaces. */
int whitelen[2];
		/* The length in bytes of these characters. */
#endif

#ifdef ENABLE_JUSTIFY
char *punct = NULL;
		/* The closing punctuation that can end sentences. */
char *brackets = NULL;
		/* The closing brackets that can follow closing punctuation and
		 * can end sentences. */
char *quotestr = NULL;
		/* The quoting string.  The default value is set in main(). */
regex_t quotereg;
		/* The compiled regular expression from the quoting string. */
#endif

char *word_chars = NULL;
		/* Nonalphanumeric characters that also form words. */

ssize_t tabsize = -1;
		/* The width of a tab in spaces.  The default is set in main(). */

#ifndef PICO_TINY
char *backup_dir = NULL;
		/* The directory where we store backup files. */
#endif
#ifdef ENABLE_OPERATINGDIR
char *operating_dir = NULL;
		/* The path to our confining "operating" directory, when given. */
#endif

#ifdef ENABLE_SPELLER
char *alt_speller = NULL;
		/* The command to use for the alternate spell checker. */
#endif

#ifdef ENABLE_COLOR
syntaxtype *syntaxes = NULL;
		/* The global list of color syntaxes. */
char *syntaxstr = NULL;
		/* The color syntax name specified on the command line. */
bool have_palette = FALSE;
		/* Whether the colors for the current syntax have been initialized. */
bool rescind_colors = FALSE;
		/* Becomes TRUE when NO_COLOR is set in the environment. */
bool perturbed = FALSE;
		/* Whether the multiline-coloring situation has changed. */
bool recook = FALSE;
		/* Whether the multidata should be recalculated. */
#endif

int currmenu = MMOST;
		/* The currently active menu, initialized to a dummy value. */
keystruct *sclist = NULL;
		/* The start of the shortcuts list. */
keystruct *tailsc;
		/* The last shortcut in the list. */
funcstruct *allfuncs = NULL;
		/* The start of the functions list. */
funcstruct *tailfunc;
		/* The last function in the list. */
funcstruct *exitfunc;
		/* A pointer to the special Exit/Close item. */

linestruct *search_history = NULL;
		/* The current item in the list of strings that were searched for. */
linestruct *replace_history = NULL;
		/* The current item in the list of replace strings. */
linestruct *execute_history = NULL;
		/* The current item in the list of commands that were run with ^T. */

#ifdef ENABLE_HISTORIES
linestruct *searchtop = NULL;
		/* The oldest item in the list of search strings. */
linestruct *searchbot = NULL;
		/* The empty item at the end of the list of search strings. */

linestruct *replacetop = NULL;
linestruct *replacebot = NULL;

linestruct *executetop = NULL;
linestruct *executebot = NULL;
#endif

regex_t search_regexp;
		/* The compiled regular expression to use in searches. */
regmatch_t regmatches[10];
		/* The match positions for parenthetical subexpressions, 10
		 * maximum, used in regular expression searches. */

int hilite_attribute = A_REVERSE;
		/* The curses attribute we use to highlight something. */
#ifdef ENABLE_COLOR
colortype* color_combo[NUMBER_OF_ELEMENTS] = {NULL};
		/* The color combinations for interface elements given in the rcfile. */
#endif
int interface_color_pair[NUMBER_OF_ELEMENTS] = {0};
		/* The processed color pairs for the interface elements. */

char *homedir = NULL;
		/* The user's home directory, from $HOME or /etc/passwd. */
char *statedir = NULL;
		/* The directory for pico's history files. */

#if defined(ENABLE_PICORC) || defined(ENABLE_HISTORIES)
char *startup_problem = NULL;
		/* An error message (if any) about picorc files or history files. */
#endif
#ifdef ENABLE_PICORC
char *custom_picorc = NULL;
		/* The argument of the --rcfile option, when given. */

char *commandname = NULL;
		/* The name (of a function) between braces in a string bind. */
keystruct *planted_shortcut = NULL;
		/* The function that the above name resolves to, if any. */
#endif

keystruct *first_new_binding = NULL;
		/* The first modern binding, retained to avoid leak complaints. */
keystruct *first_old_binding = NULL;
		/* The first classic binding, to enable doing 'unset modernbindings'. */
keystruct *last_old_binding = NULL;
		/* The last classic binding, for bypassing them with modern ones. */

bool spotlighted = FALSE;
	/* Whether any text is spotlighted. */
size_t light_from_col = 0;
	/* Where the spotlighted text starts. */
size_t light_to_col = 0;
	/* Where the spotlighted text ends. */

/* To make the functions and shortcuts lists clearer. */
#define VIEW  TRUE    /* Is allowed in view mode. */
#define NOVIEW  FALSE
#define BLANKAFTER  TRUE    /* A blank line after this one. */
#define TOGETHER  FALSE

/* Empty functions, for the most part corresponding to toggles. */
void case_sens_void(void)  {;}
void regexp_void(void)  {;}
void backwards_void(void)  {;}
#ifdef ENABLE_HISTORIES
void get_older_item(void)  {;}
void get_newer_item(void)  {;}
#endif
void flip_replace(void)  {;}
void flip_goto(void)  {;}
#ifdef ENABLE_BROWSER
void to_files(void)  {;}
void goto_dir(void)  {;}
#endif
#ifndef PICO_TINY
void do_nothing(void)  {;}
void do_toggle(void)  {;}
void dos_format(void)  {;}
void append_it(void)  {;}
void prepend_it(void)  {;}
void back_it_up(void)  {;}
void flip_execute(void)  {;}
void flip_pipe(void)  {;}
void flip_convert(void)  {;}
#endif
#ifdef ENABLE_MULTIBUFFER
void flip_newbuffer(void)  {;}
#endif
void discard_buffer(void)  {;}
void do_cancel(void)  {;}

/* Add a function to the linked list of functions. */
void add_to_funcs(void (*function)(void), int menus, const char *tag,
					const char *phrase, bool blank_after)
{
	funcstruct *f = nmalloc(sizeof(funcstruct));

	if (allfuncs == NULL)
		allfuncs = f;
	else
		tailfunc->next = f;
	tailfunc = f;

	f->next = NULL;
	f->func = function;
	f->menus = menus;
	f->tag = tag;
#ifdef ENABLE_HELP
	f->phrase = phrase;
	f->blank_after = blank_after;
#endif
}

/* Parse the given keystring and return the corresponding keycode,
 * or return -1 when the string is invalid. */
int keycode_from_string(const char *keystring)
{
	if (keystring[0] == '^') {
		if (keystring[2] == '\0') {
			if (keystring[1] == '/' || keystring[1] == '-')
				return 31;
			if (keystring[1] <= '_')
				return keystring[1] - 64;
			if (keystring[1] == '`')
				return 0;
			else
				return -1;
		} else if (strcasecmp(keystring, "^Space") == 0)
			return 0;
		else
			return -1;
	} else if (keystring[0] == 'M') {
		if (keystring[1] == '-' && keystring[3] == '\0') {
			if ('A' <= keystring[2] && keystring[2] <= 'Z')
				return (keystring[2] | 0x20);
			else
				return keystring[2];
		}
		if (strcasecmp(keystring, "M-Space") == 0)
			return (int)' ';
		else if (strcasecmp(keystring, "M-Left") == 0)
			return ALT_LEFT;
		else if (strcasecmp(keystring, "M-Right") == 0)
			return ALT_RIGHT;
		else if (strcasecmp(keystring, "M-Up") == 0)
			return ALT_UP;
		else if (strcasecmp(keystring, "M-Down") == 0)
			return ALT_DOWN;
		else if (strcasecmp(keystring, "M-Ins") == 0)
			return ALT_INSERT;
		else if (strcasecmp(keystring, "M-Del") == 0)
			return ALT_DELETE;
		else
			return -1;
#ifdef ENABLE_PICORC
	} else if (strncasecmp(keystring, "Sh-M-", 5) == 0 &&
				'a' <= (keystring[5] | 0x20) && (keystring[5] | 0x20) <= 'z' &&
				keystring[6] == '\0') {
		shifted_metas = TRUE;
		return (keystring[5] & 0x5F);
#endif
	} else if (keystring[0] == 'F') {
		int fn = atoi(&keystring[1]);
		if (fn < 1 || fn > 24)
			return -1;
		return KEY_F0 + fn;
	} else if (strcasecmp(keystring, "Ins") == 0)
		return KEY_IC;
	else if (strcasecmp(keystring, "Del") == 0)
		return KEY_DC;
	else
		return -1;
}

#if defined(ENABLE_EXTRA) && defined(NCURSES_VERSION_PATCH)
/* Report the version of ncurses that pico was built against. */
void show_curses_version(void)
{
	statusline(NOTICE, "ncurses-%i.%i, patch %li", NCURSES_VERSION_MAJOR,
							NCURSES_VERSION_MINOR, NCURSES_VERSION_PATCH);
}
#endif

/* Add a key combo to the linked list of shortcuts. */
void add_to_sclist(int menus, const char *scstring, const int keycode,
						void (*function)(void))
{
	keystruct *sc = nmalloc(sizeof(keystruct));

	/* Start the list, or tack on the next item. */
	if (sclist == NULL)
		sclist = sc;
	else
		tailsc->next = sc;

	/* Fill in the data. */
	sc->menus = menus;
	sc->func = function;
	sc->keystr = scstring;
	sc->keycode = (keycode ? keycode : keycode_from_string(scstring));
#ifndef PICO_TINY
	sc->toggle = 0;
#endif
	sc->next = NULL;

	tailsc = sc;
}

#ifndef PICO_TINY
#define ALMOST_ALL  ((MMOST|MBROWSER|MYESNO) & ~MFINDINHELP)

/* Add a toggling key combo to the linked list of shortcuts. */
void add_toggle(const char *scstring, int flag)
{
	add_to_sclist(flag == NO_HELP ? ALMOST_ALL : MMAIN, scstring, 0, do_toggle);
	tailsc->toggle = flag;
}
#endif

/* Return the first shortcut in the list of shortcuts that
 * matches the given function in the given menu. */
const keystruct *first_sc_for(int menu, void (*function)(void))
{
	for (keystruct *sc = sclist; sc != NULL; sc = sc->next)
		if ((sc->menus & menu) && sc->func == function && sc->keystr[0])
			return sc;

	return NULL;
}

/* Return the number of entries that can be shown in the given menu. */
size_t shown_entries_for(int menu)
{
	funcstruct *item = allfuncs;
	size_t maximum = ((COLS + 40) / 20) * 2;
	size_t count = 0;

	if (menu == MMAIN && maximum > 8)
		maximum = 8;

	while (count < maximum && item) {
		if ((item->menus & menu) && first_sc_for(menu, item->func) != NULL)
			count++;
		item = item->next;
	}

	/* When --saveonexit is not used, widen the grid of the WriteOut menu. */
	if (menu == MWRITEFILE && item == NULL && first_sc_for(menu, discard_buffer) == NULL)
		count--;

	return count;
}

/* Return the first shortcut in the current menu that matches the given input. */
const keystruct *get_shortcut(const int keycode)
{
	/* Plain characters and upper control codes cannot be shortcuts. */
	if (!meta_key && 0x20 <= keycode && keycode <= 0xFF)
		return NULL;

	/* Lower control codes with Meta cannot be shortcuts either. */
	if (meta_key && keycode < 0x20)
		return NULL;

#ifdef ENABLE_PICORC
	if (keycode == PLANTED_A_COMMAND)
		return planted_shortcut;
#endif

	for (keystruct *sc = sclist; sc != NULL; sc = sc->next) {
		if ((sc->menus & currmenu) && keycode == sc->keycode)
			return sc;
	}

	return NULL;
}

/* Return a pointer to the function that is bound to the given key. */
functionptrtype func_from_key(const int keycode)
{
	const keystruct *sc = get_shortcut(keycode);

	return (sc) ? sc->func : NULL;
}

#if defined(ENABLE_BROWSER) || defined(ENABLE_HELP)
/* Return the function that is bound to the given key in the file browser or
 * the help viewer.  Accept also certain plain characters, for compatibility
 * with Pico or to mimic 'less' and similar text viewers. */
functionptrtype interpret(const int keycode)
{
	if (!meta_key && keycode < 0x7F) {
		if (keycode == 'N')
			return do_findprevious;
		if (keycode == 'n')
			return do_findnext;

		switch (tolower(keycode)) {
			case 'b':
			case '-':
				return do_page_up;
			case ' ':
				return do_page_down;
			case 'w':
			case '/':
				return do_search_forward;
#ifdef ENABLE_BROWSER
			case 'g':
				return goto_dir;
#endif
			case '?':
				return do_help;
			case 's':
				return do_enter;
			case 'e':
			case 'q':
			case 'x':
				return do_exit;
		}
	}

	return func_from_key(keycode);
}
#endif /* ENABLE_BROWSER || ENABLE_HELP */

#if defined(PICO_TINY) && defined(ENABLE_LINENUMBERS)
/* Allow toggling line numbers also in the tiny version. */
void toggle_numbers(void)
{
	TOGGLE(LINE_NUMBERS);
}
#endif

#define MENUS_WITH_OLDER_NEWER  MWHEREIS|MREPLACE|MREPLACEWITH|MWHEREISFILE|MFINDINHELP|MEXECUTE

static const cmdentry command_table[] = {
	/* Main page (page 0): Esc + <key> */
	{ 0, '?', "Help", N_("Main: Esc + key"), N_("Open searchable command help table"),
		"help commands manual search reference docs", do_help, 0, FALSE },
	{ 0, 'f', "Find", N_("Main: Esc + key"), N_("Find text forward"),
		"find search lookup grep whereis forward pattern", do_search_forward, 0, FALSE },
	{ 0, 'b', "Back", N_("Main: Esc + key"), N_("Find text backward"),
		"find search backward reverse previous pattern", do_search_backward, 0, FALSE },
	{ 0, 'n', "Next", N_("Main: Esc + key"), N_("Find next search match"),
		"next repeat again match search forward", do_findnext, 0, FALSE },
	{ 0, 'p', "Prev", N_("Main: Esc + key"), N_("Find previous search match"),
		"previous prev repeat back match search", do_findprevious, 0, FALSE },
	{ 0, 'h', "Repl", N_("Main: Esc + key"), N_("Search and replace text"),
		"replace substitute swap rename change search", do_replace, 0, FALSE },
	{ 0, 'g', "GoLn", N_("Main: Esc + key"), N_("Go to line and column number"),
		"goto jump line column row position offset", do_gotolinecolumn, 0, FALSE },
	{ 0, 'r', "Read", N_("Main: Esc + key"), N_("Read / insert file into buffer"),
		"read insert open load include file", do_insertfile, 0, TRUE },
	{ 0, 'w', "Write", N_("Main: Esc + key"), N_("Write out file (Save As / prompt)"),
		"write writeout save saveas export rename file", do_writeout, 0, FALSE },
	{ 0, 's', "Save", N_("Main: Esc + key"), N_("Save file immediately without prompt"),
		"save write update flush quick disk file", do_savefile, 0, FALSE },
	{ 0, 'q', "Quit", N_("Main: Esc + key"), N_("Quit pico / close buffer"),
		"quit exit close leave bye end terminate", do_exit, 0, FALSE },
	{ 0, 'x', "Cut", N_("Main: Esc + key"), N_("Cut line or selection to clipboard"),
		"cut remove clip kill delete line selection", cut_text, 0, FALSE },
	{ 0, 'c', "Copy", N_("Main: Esc + key"), N_("Copy line or selection to clipboard"),
		"copy yank clipboard duplicate clone selection", copy_text, 0, FALSE },
	{ 0, 'v', "Paste", N_("Main: Esc + key"), N_("Paste text from clipboard"),
		"paste insert yank put clipboard", paste_text, 0, FALSE },
#ifndef PICO_TINY
	{ 0, 'm', "Mark", N_("Main: Esc + key"), N_("Toggle selection mark"),
		"mark select selection highlight region visual", do_mark, 0, FALSE },
	{ 0, 'u', "Undo", N_("Main: Esc + key"), N_("Undo last change"),
		"undo revert back cancel edit history", do_undo, 0, FALSE },
	{ 0, 'y', "Redo", N_("Main: Esc + key"), N_("Redo last undone change"),
		"redo repeat forward history", do_redo, 0, FALSE },
	{ 0, 'z', "Zap", N_("Main: Esc + key"), N_("Delete line or selection without clipboard"),
		"zap delete erase discard line selection clear", zap_text, 0, FALSE },
#endif
#ifdef ENABLE_JUSTIFY
	{ 0, 'j', "Just", N_("Main: Esc + key"), N_("Justify current paragraph"),
		"justify wrap format align paragraph text", do_justify, 0, FALSE },
#endif
#ifdef ENABLE_COMMENT
	{ 0, '/', "Cmnt", N_("Main: Esc + key"), N_("Comment or uncomment line(s)"),
		"comment uncomment toggle prefix hash slash", do_comment, 0, FALSE },
#endif
#ifndef PICO_TINY
	{ 0, 'e', "Exec", N_("Main: Esc + key"), N_("Execute external shell command or pipe"),
		"execute shell run external command pipe filter", do_execute, 0, TRUE },
#endif
	{ 0, 'l', "Loc", N_("Main: Esc + key"), N_("Show cursor line/column/char location"),
		"location cursor position info line col byte hex", report_cursor_position, 0, FALSE },

	/* Page 1: Esc -> 1 -> <key> (Editing & Macros) */
#ifndef PICO_TINY
	{ 1, 'i', "Indent", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Indent current or marked lines"),
		"indent tab shift right margin align", do_indent, 0, FALSE },
	{ 1, 'u', "Unind", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Unindent current or marked lines"),
		"unindent dedent outdent shift left tab", do_unindent, 0, FALSE },
#endif
#ifdef ENABLE_COMMENT
	{ 1, 'c', "Cmnt", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Comment or uncomment line(s)"),
		"comment uncomment toggle line", do_comment, 0, FALSE },
#endif
#ifdef ENABLE_JUSTIFY
	{ 1, 'j', "FullJust", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Full justify entire file"),
		"full justify align format document all", do_full_justify, 0, FALSE },
#endif
#ifndef PICO_TINY
	{ 1, 'e', "CutEnd", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Cut from cursor to end of file"),
		"cut end eof bottom clear rest truncate", cut_till_eof, 0, FALSE },
#endif
#ifdef ENABLE_WORDCOMPLETION
	{ 1, 'k', "WordCmp", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Complete current word"),
		"complete autocomplete word suggestion", complete_a_word, 0, FALSE },
#endif
#ifndef PICO_TINY
	{ 1, 'l', "ChopL", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Delete previous word"),
		"chop delete kill word left back previous", chop_previous_word, 0, FALSE },
	{ 1, 'r', "ChopR", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Delete next word"),
		"chop delete kill word right next forward", chop_next_word, 0, FALSE },
#endif
	{ 1, 'v', "Verbtm", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Insert next keystroke verbatim"),
		"verbatim raw literal insert unicode escape char", do_verbatim_input, 0, FALSE },
#ifndef PICO_TINY
	{ 1, 'm', "RecMac", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Record / stop recording macro"),
		"macro record start stop keystrokes", record_macro, 0, FALSE },
	{ 1, 'p', "PlayMac", N_("Page 1 (Esc 1 + key): Editing & Macros"), N_("Play last recorded macro"),
		"macro play replay run repeat", run_macro, 0, FALSE },
#endif

	/* Page 2: Esc -> 2 -> <key> (Tools, Anchors & Buffers) */
#ifdef ENABLE_SPELLER
	{ 2, 's', "Spell", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Run spell checker"),
		"spell check dictionary typo words", do_spell, 0, TRUE },
#endif
#ifdef ENABLE_LINTER
	{ 2, 'l', "Lint", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Run external linter"),
		"lint check syntax diagnostics errors", do_linter, 0, TRUE },
#endif
#ifdef ENABLE_FORMATTER
	{ 2, 'f', "Format", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Run external code formatter"),
		"format pretty beautify clean code style", do_formatter, 0, TRUE },
#endif
#ifndef PICO_TINY
	{ 2, 'w', "Words", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Count words, lines, and characters"),
		"word line character count wc stats", count_lines_words_and_characters, 0, FALSE },
	{ 2, 'a', "Anchor", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Place or remove line anchor"),
		"anchor bookmark pin mark line toggle", put_or_lift_anchor, 0, FALSE },
	{ 2, 'p', "PrevAnc", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Jump to previous anchor"),
		"anchor bookmark previous prev jump", to_prev_anchor, 0, FALSE },
	{ 2, 'n', "NextAnc", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Jump to next anchor"),
		"anchor bookmark next jump", to_next_anchor, 0, FALSE },
#endif
#ifdef ENABLE_MULTIBUFFER
	{ 2, ',', "PrevBuf", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Switch to previous open buffer"),
		"buffer tab file previous prev switch", switch_to_prev_buffer, 0, FALSE },
	{ 2, '.', "NextBuf", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Switch to next open buffer"),
		"buffer tab file next switch", switch_to_next_buffer, 0, FALSE },
#endif
#ifndef PICO_TINY
	{ 2, 'z', "Susp", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Suspend editor to shell"),
		"suspend background sleep shell fg bg", do_suspend, 0, FALSE },
#endif
	{ 2, 'r', "Refrsh", N_("Page 2 (Esc 2 + key): Tools, Anchors & Buffers"), N_("Refresh and redraw screen"),
		"refresh redraw repaint clear screen", full_refresh, 0, FALSE },

	/* Page 3: Esc -> 3 -> <key> (Navigation & View) */
#ifndef PICO_TINY
	{ 3, 'm', "MatchBk", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump to matching bracket"),
		"match bracket brace paren jump find", do_find_bracket, 0, FALSE },
#endif
	{ 3, 'f', "FirstLn", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump to first line of file"),
		"first top start beginning file line jump", to_first_line, 0, FALSE },
	{ 3, 'l', "LastLn", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump to last line of file"),
		"last bottom end file line jump", to_last_line, 0, FALSE },
#ifndef PICO_TINY
	{ 3, 't', "TopRow", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump cursor to top row of viewport"),
		"top screen viewport row cursor jump", to_top_row, 0, FALSE },
	{ 3, 'b', "BotRow", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump cursor to bottom row of viewport"),
		"bottom screen viewport row cursor jump", to_bottom_row, 0, FALSE },
	{ 3, 'c', "Center", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Center cursor line on screen"),
		"center middle view scroll cursor", do_center, 0, FALSE },
	{ 3, 'y', "Cycle", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Cycle line position (center/top/bottom)"),
		"cycle view center top bottom scroll", do_cycle, 0, FALSE },
#endif
#ifdef ENABLE_JUSTIFY
	{ 3, '(', "ParaBeg", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump to start of paragraph"),
		"paragraph begin start jump", to_para_begin, 0, FALSE },
	{ 3, ')', "ParaEnd", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump to end of paragraph"),
		"paragraph end jump", to_para_end, 0, FALSE },
#endif
	{ 3, '[', "PrevBlk", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump to previous text block"),
		"block blank previous up jump", to_prev_block, 0, FALSE },
	{ 3, ']', "NextBlk", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Jump to next text block"),
		"block blank next down jump", to_next_block, 0, FALSE },
#if !defined(PICO_TINY) || defined(ENABLE_HELP)
	{ 3, 'u', "ViewUp", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Scroll viewport up one line"),
		"scroll viewport up view line", do_scroll_up, 0, FALSE },
	{ 3, 'd', "ViewDn", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Scroll viewport down one line"),
		"scroll viewport down view line", do_scroll_down, 0, FALSE },
#endif
#ifndef PICO_TINY
	{ 3, '<', "ViewL", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Scroll viewport left"),
		"scroll viewport left horizontal pan", do_scroll_left, 0, FALSE },
	{ 3, '>', "ViewR", N_("Page 3 (Esc 3 + key): Navigation & View"), N_("Scroll viewport right"),
		"scroll viewport right horizontal pan", do_scroll_right, 0, FALSE },

	/* Page 4: Esc -> 4 -> <key> (Toggles) */
#ifdef ENABLE_LINENUMBERS
	{ 4, 'n', "Numbers", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle left line numbers"),
		"numbers linenumbers gutter lineno toggle", NULL, LINE_NUMBERS, FALSE },
#endif
	{ 4, 's', "SoftWrp", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle soft line wrapping"),
		"softwrap wrap lines toggle view", NULL, SOFTWRAP, FALSE },
#ifdef ENABLE_WRAPPING
	{ 4, 'h', "HardWrp", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle hard wrapping of long lines"),
		"hardwrap break long lines toggle", NULL, BREAK_LONG_LINES, FALSE },
#endif
	{ 4, 't', "TabsSpc", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle converting tabs to spaces"),
		"tabstospaces expandtab spaces tab toggle", NULL, TABS_TO_SPACES, FALSE },
	{ 4, 'i', "AutoInd", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle automatic indentation"),
		"autoindent indent newline toggle", NULL, AUTOINDENT, FALSE },
	{ 4, 'w', "Space", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle whitespace character display"),
		"whitespace spaces tabs dots toggle", NULL, WHITESPACE_DISPLAY, FALSE },
#ifdef ENABLE_COLOR
	{ 4, 'c', "Color", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle syntax highlighting"),
		"color syntax highlight theme toggle", NULL, NO_SYNTAX, FALSE },
#endif
#ifdef ENABLE_MOUSE
	{ 4, 'm', "Mouse", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle mouse support"),
		"mouse click scroll support toggle", NULL, USE_MOUSE, FALSE },
#endif
	{ 4, 'p', "PosShow", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle constant cursor position bar"),
		"constantshow cursor position status toggle", NULL, CONSTANT_SHOW, FALSE },
	{ 4, 'k', "CutEOL", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle cut-from-cursor to line end"),
		"cut line eol k toggle", NULL, CUT_FROM_CURSOR, FALSE },
	{ 4, 'b', "BotBars", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle bottom shortcut help bars"),
		"bottom bars nohelp chrome toggle", NULL, NO_HELP, FALSE },
	{ 4, 'z', "ZeroUI", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle minimal barless interface"),
		"zero barless fullscreen minimal ui toggle", NULL, ZERO, FALSE },
	{ 4, 'o', "SmrtHom", N_("Page 4 (Esc 4 + key): Toggles"), N_("Toggle smart Home key behavior"),
		"smarthome home indent key toggle", NULL, SMART_HOME, FALSE },
#endif
};

/* Return the Escape command table and its entry count. */
const cmdentry *get_command_table(size_t *count)
{
	if (count)
		*count = sizeof(command_table) / sizeof(command_table[0]);
	return command_table;
}

/* Draw the clean command bar on row 0 with an accented right arrow (no background). */
static void draw_command_page(int page, const char *notice)
{
	const char *arrow = using_utf8 ? "\xE2\x86\x92 " : "> ";
	int cursor_col = 2;

	wattrset(footwin, A_NORMAL);
	blank_statusbar();
	wmove(footwin, 0, 0);
	wattron(footwin, interface_color_pair[ACCENT_COLOR]);
	waddstr(footwin, arrow);
	wattroff(footwin, interface_color_pair[ACCENT_COLOR]);

	if (page > 0) {
		wprintw(footwin, "%d ", page);
		cursor_col = 4;
	}

	if (notice != NULL && COLS > cursor_col + 1) {
		waddnstr(footwin, notice, actual_x(notice, COLS - cursor_col - 1));
		wmove(footwin, 0, cursor_col);
	}

	wrefresh(footwin);
}

/* Open the single-keypress Escape command menu (no Return needed). */
void do_command_menu(void)
{
	int page = 0;
	char notice_buf[32];
	const char *notice = NULL;
	const cmdentry *match = NULL;

	currmenu = MCOMMAND;

	while (TRUE) {
		draw_command_page(page, notice);

		int kbinput = get_kbinput(footwin, VISIBLE);

#ifndef PICO_TINY
		if (kbinput == THE_WINDOW_RESIZED) {
			edit_refresh();
			continue;
		}
		if (kbinput == START_OF_PASTE) {
			while (get_kbinput(footwin, BLIND) != END_OF_PASTE)
				;
			continue;
		}
#endif

		if (kbinput == COMMAND_KEY || func_from_key(kbinput) == do_cancel) {
			currmenu = MMAIN;
			wipe_statusbar();
			if (ISSET(ZERO) || LINES == 1) {
				wredrawln(midwin, editwinrows - 1, 1);
				wnoutrefresh(midwin);
			}
			bottombars(MMAIN);
			return;
		}

		if (page > 0 && (kbinput == KEY_BACKSPACE || kbinput == '\b' ||
					kbinput == DEL_CODE || kbinput == '0')) {
			page = 0;
			notice = NULL;
			continue;
		}

		if (!meta_key && '1' <= kbinput && kbinput <= '4') {
			page = kbinput - '0';
			notice = NULL;
			continue;
		}

		if (!meta_key && 0x20 <= kbinput && kbinput <= 0x7E) {
			char ch = (char)kbinput;
			if ('A' <= ch && ch <= 'Z')
				ch = (char)(ch | 0x20);

			size_t count = sizeof(command_table) / sizeof(command_table[0]);
			for (size_t i = 0; i < count; i++) {
				if (command_table[i].page == page && command_table[i].key == ch) {
					match = &command_table[i];
					break;
				}
			}
			if (match != NULL)
				break;

			snprintf(notice_buf, sizeof(notice_buf), "?%c", (char)kbinput);
			notice = notice_buf;
		} else {
			notice = NULL;
		}
	}

	currmenu = MMAIN;
	wipe_statusbar();
	if (ISSET(ZERO) || LINES == 1) {
		wredrawln(midwin, editwinrows - 1, 1);
		wnoutrefresh(midwin);
	}

	if (ISSET(RESTRICTED) && match->restricted_forbidden) {
		bottombars(MMAIN);
		statusline(AHEM, _("Command disabled in restricted mode"));
		return;
	}

#ifndef PICO_TINY
	if (match->toggle != 0) {
		toggle_this(match->toggle);
		if (match->toggle == CUT_FROM_CURSOR)
			keep_cutbuffer = FALSE;
		bottombars(MMAIN);
		return;
	}
#endif

	if (match->func == NULL) {
		bottombars(MMAIN);
		return;
	}

	if (ISSET(VIEW_MODE) && changes_something(match->func)) {
		bottombars(MMAIN);
		print_view_warning();
		return;
	}

	if (match->func != cut_text && match->func != copy_text
#ifndef PICO_TINY
				&& match->func != zap_text && match->func != record_macro &&
				match->func != run_macro
#endif
				)
		keep_cutbuffer = FALSE;

#ifndef PICO_TINY
	linestruct *was_current = openfile->current;
	size_t was_x = openfile->current_x;
#endif

	match->func();
	bottombars(MMAIN);

#ifndef PICO_TINY
	if (openfile->mark && openfile->softmark &&
				(openfile->current != was_current ||
				openfile->current_x != was_x ||
				wanted_to_move(match->func))) {
		openfile->mark = NULL;
		refresh_needed = TRUE;
	} else if (openfile->current != was_current)
		also_the_last = FALSE;
#endif
}

/* Make the bindings that are different from the modern ones. */
void make_classic_bindings(void)
{
	add_to_sclist((MMOST|MBROWSER) & ~MFINDINHELP, "^G", 0, do_help);
	first_old_binding = tailsc;
	add_to_sclist(MMAIN|MBROWSER|MHELP, "^X", 0, do_exit);
	add_to_sclist(MMAIN, "^O", 0, do_writeout);
	add_to_sclist(MBROWSER|MHELP|MLINTER, "^V", 0, do_page_down);
	add_to_sclist(MMAIN, "^C", 0, copy_text);
	add_to_sclist(MMOST & ~(MHELP|MBROWSER|MLINTER), "^V", 0, paste_text);
#ifndef PICO_TINY
	add_to_sclist(MMAIN, "^Z", 0, do_undo);
	add_to_sclist(MMAIN, "^Y", 0, do_redo);
#endif
	add_to_sclist(MMOST, "^H", '\b', do_backspace);
#ifdef ENABLE_HISTORIES
	add_to_sclist(MENUS_WITH_OLDER_NEWER, "^P", 0, get_older_item);
	add_to_sclist(MENUS_WITH_OLDER_NEWER, "^N", 0, get_newer_item);
#endif
	last_old_binding = tailsc;
}

/* Make the bindings that are different from the classic ones. */
void make_modern_bindings(bool putathead)
{
#ifdef HAVE_TERM_H
	/* If Backspace is not ^H, then ^H can be used for Help. */
	const char *bsp_string = tgetstr("kb", NULL);
	bool hokay = bsp_string && *bsp_string != 0x08;
#else
	bool hokay = FALSE;
#endif
	keystruct *was_tail = tailsc;

	add_to_sclist((MMOST|MBROWSER) & ~MFINDINHELP, hokay ? "^H" : "^N", 0, do_help);
	first_new_binding = tailsc;
	add_to_sclist(MHELP, hokay ? "^H" : "^N", 0, do_exit);
	add_to_sclist(MMAIN|MBROWSER|MHELP, "^Q", 0, do_exit);
	add_to_sclist(MMAIN, "^S", 0, do_savefile);
	add_to_sclist(MMAIN, "^W", 0, do_writeout);
	add_to_sclist(MMAIN, "^O", 0, do_insertfile);
	add_to_sclist(MMAIN|MBROWSER|MHELP, "^B", 0, do_search_backward);
	add_to_sclist(MMAIN|MBROWSER|MHELP, "^F", 0, do_search_forward);
	add_to_sclist(MMAIN|MBROWSER|MHELP, "^D", 0, do_findprevious);
	add_to_sclist(MMAIN|MBROWSER|MHELP, "^G", 0, do_findnext);
	add_to_sclist(MMAIN, "^R", 0, do_replace);
	add_to_sclist(MMAIN, "^T", 0, do_gotolinecolumn);
	add_to_sclist(MMAIN, "^P", 0, report_cursor_position);
#ifndef PICO_TINY
	add_to_sclist(MMAIN, "^Z", 0, do_undo);
	add_to_sclist(MMAIN, "^Y", 0, do_redo);
	add_to_sclist(MMAIN, "^A", 0, do_mark);
	add_to_sclist(MMAIN, "^E", 0, do_execute);
#endif
	add_to_sclist(MMAIN, "^X", 0, cut_text);
	add_to_sclist(MMAIN, "^C", 0, copy_text);
	add_to_sclist(MMAIN, "^V", 0, paste_text);
#if defined(PICO_TINY) && defined(ENABLE_SPELLER)
	add_to_sclist(MMAIN, "^E", 0, do_spell);
#endif
#ifdef ENABLE_HISTORIES
	add_to_sclist(MENUS_WITH_OLDER_NEWER, "^P", 0, get_older_item);
	add_to_sclist(MENUS_WITH_OLDER_NEWER, hokay ? "^N" : "^G", 0, get_newer_item);
#endif

	/* When requested, replace the classic bindings at the head of the list. */
	if (putathead) {
		tailsc->next = last_old_binding->next;
		sclist = was_tail->next;
		was_tail->next = NULL;
	}
}

/* These two tags are used elsewhere too, so they are global. */
/* TRANSLATORS: Try to keep the next two strings at most 10 characters. */
const char *exit_tag = N_("Exit");
const char *close_tag = N_("Close");

/* Initialize the list of functions and the list of shortcuts. */
void shortcut_init(void)
{
#ifdef ENABLE_HELP
	/* TRANSLATORS: The next long series of strings are shortcut descriptions;
	 * they are best kept shorter than 56 characters, but may be longer. */
	const char *cancel_gist = N_("Cancel the current function");
	const char *help_gist = N_("Display this help text");
	const char *exit_gist = N_("Close the current buffer / Exit from pico");
	const char *writeout_gist =
		N_("Write the current buffer (or the marked region) to disk");
	const char *readfile_gist =
		N_("Insert another file into current buffer (or into new buffer)");
	const char *whereis_gist =
		N_("Search forward for a string or a regular expression");
	const char *wherewas_gist =
		N_("Search backward for a string or a regular expression");
	const char *cut_gist =
		N_("Cut current line (or marked region) and store it in cutbuffer");
	const char *copy_gist =
		N_("Copy current line (or marked region) and store it in cutbuffer");
	const char *paste_gist =
		N_("Paste the contents of cutbuffer at current cursor position");
	const char *cursorpos_gist = N_("Display the position of the cursor");
#ifdef ENABLE_SPELLER
	const char *spell_gist = N_("Invoke the spell checker, if available");
#endif
	const char *replace_gist = N_("Replace a string or a regular expression");
	const char *gotoline_gist = N_("Go to line and column number");
#ifndef PICO_TINY
	const char *bracket_gist = N_("Go to the matching bracket");
	const char *mark_gist = N_("Mark text starting from the cursor position");
	const char *zap_gist = N_("Throw away the current line (or marked region)");
	const char *indent_gist = N_("Indent the current line (or marked lines)");
	const char *unindent_gist = N_("Unindent the current line (or marked lines)");
	const char *undo_gist = N_("Undo the last operation");
	const char *redo_gist = N_("Redo the last undone operation");
#endif
	const char *back_gist = N_("Go back one character");
	const char *forward_gist = N_("Go forward one character");
	const char *prevword_gist = N_("Go back one word");
	const char *nextword_gist = N_("Go forward one word");
	const char *prevline_gist = N_("Go to previous line");
	const char *nextline_gist = N_("Go to next line");
	const char *home_gist = N_("Go to beginning of current line");
	const char *end_gist = N_("Go to end of current line");
	const char *prevblock_gist = N_("Go to previous block of text");
	const char *nextblock_gist = N_("Go to next block of text");
#ifdef ENABLE_JUSTIFY
	const char *parabegin_gist =
		N_("Go to beginning of paragraph; then of previous paragraph");
	const char *paraend_gist =
		N_("Go just beyond end of paragraph; then of next paragraph");
#endif
#ifndef PICO_TINY
	const char *toprow_gist = N_("Go to first row in the viewport");
	const char *bottomrow_gist = N_("Go to last row in the viewport");
	const char *center_gist = N_("Center the line where the cursor is");
	const char *cycle_gist = N_("Push the cursor line to the center, then top, then bottom");
#endif
	const char *prevpage_gist = N_("Go one screenful up");
	const char *nextpage_gist = N_("Go one screenful down");
	const char *firstline_gist = N_("Go to the first line of the file");
	const char *lastline_gist = N_("Go to the last line of the file");
#ifndef PICO_TINY
	const char *scrollleft_gist = N_("Scroll the viewport a tabsize to the left");
	const char *scrollright_gist = N_("Scroll the viewport a tabsize to the right");
#endif
#if !defined(PICO_TINY) || defined(ENABLE_HELP)
	const char *scrollup_gist =
		N_("Scroll up one line without moving the cursor textually");
	const char *scrolldown_gist =
		N_("Scroll down one line without moving the cursor textually");
#endif
#ifdef ENABLE_MULTIBUFFER
	const char *prevfile_gist = N_("Switch to the previous file buffer");
	const char *nextfile_gist = N_("Switch to the next file buffer");
#endif
	const char *verbatim_gist = N_("Insert the next keystroke verbatim");
	const char *tab_gist = N_("Insert a tab at the cursor position (or indent marked lines)");
	const char *enter_gist = N_("Insert a newline at the cursor position");
	const char *delete_gist = N_("Delete the character under the cursor");
	const char *backspace_gist =
		N_("Delete the character to the left of the cursor");
#ifndef PICO_TINY
	const char *chopwordleft_gist =
		N_("Delete backward from cursor to word start");
	const char *chopwordright_gist =
		N_("Delete forward from cursor to next word start");
	const char *cuttilleof_gist =
		N_("Cut from the cursor position to the end of the file");
#endif
#ifdef ENABLE_JUSTIFY
	const char *justify_gist = N_("Justify the current paragraph");
	const char *fulljustify_gist = N_("Justify the entire file");
#endif
#ifndef PICO_TINY
	const char *wordcount_gist =
		N_("Count the number of lines, words, and characters");
	const char *suspend_gist = N_("Suspend the editor (return to the shell)");
#endif
	const char *refresh_gist = N_("Refresh (redraw) the current screen");
#ifdef ENABLE_WORDCOMPLETION
	const char *completion_gist = N_("Try and complete the current word");
#endif
#ifdef ENABLE_COMMENT
	const char *comment_gist =
		N_("Comment/uncomment the current line (or marked lines)");
#endif
	const char *savefile_gist = N_("Save file without prompting");
	const char *findprev_gist = N_("Search next occurrence backward");
	const char *findnext_gist = N_("Search next occurrence forward");
#ifndef PICO_TINY
	const char *recordmacro_gist = N_("Start/stop recording a macro");
	const char *runmacro_gist = N_("Run the last recorded macro");
	const char *anchor_gist = N_("Place or remove an anchor at the current line");
	const char *prevanchor_gist = N_("Jump backward to the nearest anchor");
	const char *nextanchor_gist = N_("Jump forward to the nearest anchor");
#endif
	const char *case_gist = N_("Toggle the case sensitivity of the search");
	const char *reverse_gist = N_("Reverse the direction of the search");
	const char *regexp_gist = N_("Toggle the use of regular expressions");
#ifdef ENABLE_HISTORIES
	const char *older_gist = N_("Recall the previous search/replace string");
	const char *newer_gist = N_("Recall the next search/replace string");
#endif
#ifndef PICO_TINY
	const char *dos_gist = N_("Toggle the use of DOS format");
	const char *append_gist = N_("Toggle appending");
	const char *prepend_gist = N_("Toggle prepending");
	const char *backup_gist = N_("Toggle backing up of the original file");
	const char *execute_gist = N_("Execute a function or an external command");
	const char *pipe_gist =
		N_("Pipe the current buffer (or marked region) to the command");
#ifdef ENABLE_HISTORIES
	const char *older_command_gist = N_("Recall the previous command");
	const char *newer_command_gist = N_("Recall the next command");
#endif
	const char *convert_gist = N_("Do not convert from DOS format");
#endif
#ifdef ENABLE_MULTIBUFFER
	const char *newbuffer_gist = N_("Toggle the use of a new buffer");
#endif
	const char *discardbuffer_gist = N_("Close buffer without saving it");
#ifdef ENABLE_BROWSER
	const char *tofiles_gist = N_("Go to file browser");
	const char *exitbrowser_gist = N_("Exit from the file browser");
	const char *firstfile_gist = N_("Go to the first file in the list");
	const char *lastfile_gist = N_("Go to the last file in the list");
	const char *backfile_gist = N_("Go to the previous file in the list");
	const char *forwardfile_gist = N_("Go to the next file in the list");
#ifndef PICO_TINY
	const char *browserlefthand_gist = N_("Go to lefthand column");
	const char *browserrighthand_gist = N_("Go to righthand column");
	const char *browsertoprow_gist = N_("Go to first row in this column");
	const char *browserbottomrow_gist = N_("Go to last row in this column");
#endif
	const char *browserwhereis_gist = N_("Search forward for a string");
	const char *browserwherewas_gist = N_("Search backward for a string");
	const char *browserrefresh_gist = N_("Refresh the file list");
	const char *gotodir_gist = N_("Go to directory");
#endif
#ifdef ENABLE_LINTER
	const char *lint_gist = N_("Invoke the linter, if available");
	const char *prevlint_gist = N_("Go to previous linter msg");
	const char *nextlint_gist = N_("Go to next linter msg");
#endif
#ifdef ENABLE_FORMATTER
	const char *formatter_gist =
		N_("Invoke a program to format/arrange/manipulate the buffer");
#endif
#endif /* ENABLE_HELP */

#ifdef ENABLE_HELP
#define WHENHELP(description)  description
#else
#define WHENHELP(description)  ""
#endif

	/* Start populating the different menus with functions. */
#ifdef ENABLE_HELP
	add_to_funcs(do_help, (MMOST|MBROWSER) & ~MFINDINHELP,
			/* TRANSLATORS: Try to keep the next thirteen strings at most 10 characters. */
			N_("Help"), WHENHELP(help_gist), TOGETHER);
#endif

	add_to_funcs(do_cancel, ((MMOST & ~MMAIN) | MYESNO),
			N_("Cancel"), WHENHELP(cancel_gist), BLANKAFTER);

	add_to_funcs(do_exit, MMAIN,
			exit_tag, WHENHELP(exit_gist), TOGETHER);
	/* Remember the entry for Exit, to be able to replace it with Close. */
	exitfunc = tailfunc;

#ifdef ENABLE_BROWSER
	add_to_funcs(do_exit, MBROWSER,
			close_tag, WHENHELP(exitbrowser_gist), TOGETHER);
#endif

#ifndef ENABLE_HELP
	add_to_funcs(full_refresh, MMAIN|MREPLACE, "Refresh", "x", 0);
#ifndef PICO_TINY
	add_to_funcs(full_refresh, MINSERTFILE|MEXECUTE, "Refresh", "x", 0);
#endif
#endif

	add_to_funcs(do_writeout, MMAIN,
			N_("Write Out"), WHENHELP(writeout_gist), TOGETHER);

	add_to_funcs(do_command_menu, MMAIN,
			N_("Command"), N_("Open the Escape command prompt"), BLANKAFTER);

#ifndef PICO_TINY
	add_to_funcs(copy_text, MMAIN,
			N_("Copy"), WHENHELP(copy_gist), TOGETHER);
#endif
	add_to_funcs(paste_text, MMAIN,
			N_("Paste"), WHENHELP(paste_gist), BLANKAFTER);

#ifndef PICO_TINY
	add_to_funcs(do_undo, MMAIN,
			/* TRANSLATORS: Try to keep the next four strings at most 12 characters. */
			N_("Undo"), WHENHELP(undo_gist), TOGETHER);
	add_to_funcs(do_redo, MMAIN,
			N_("Redo"), WHENHELP(redo_gist), BLANKAFTER);
#endif

#ifdef ENABLE_JUSTIFY
	/* In restricted mode, replace Insert with Justify, when possible;
	 * otherwise, show Insert anyway, to keep the help items paired. */
	if (!ISSET(RESTRICTED))
#endif
		add_to_funcs(do_insertfile, MMAIN,
				N_("Read File"), WHENHELP(readfile_gist), BLANKAFTER);
#ifdef ENABLE_JUSTIFY
	else
		add_to_funcs(do_justify, MMAIN,
				N_("Justify"), WHENHELP(justify_gist), BLANKAFTER);
#endif

#ifdef ENABLE_HELP
	/* The description ("x") and blank_after (0) are irrelevant,
	 * because the help viewer does not have a help text. */
	add_to_funcs(full_refresh, MHELP, N_("Refresh"), "x", 0);
	add_to_funcs(do_exit, MHELP, close_tag, "x", 0);
#endif

	add_to_funcs(do_search_forward, MMAIN|MHELP,
			N_("Where Is"), WHENHELP(whereis_gist), TOGETHER);

	add_to_funcs(do_replace, MMAIN,
			N_("Replace"), WHENHELP(replace_gist), TOGETHER);

#ifdef PICO_TINY
	add_to_funcs(do_search_backward, MHELP,
			"Where Was", WHENHELP(wherewas_gist), TOGETHER);

	add_to_funcs(do_findprevious, MMAIN|MHELP,
			"Previous", WHENHELP(findprev_gist), TOGETHER);
	add_to_funcs(do_findnext, MMAIN|MHELP,
			"Next", WHENHELP(findnext_gist), BLANKAFTER);
#endif

	add_to_funcs(cut_text, MMAIN,
			N_("Cut"), WHENHELP(cut_gist), TOGETHER);

	if (!ISSET(RESTRICTED)) {
#ifndef PICO_TINY
		add_to_funcs(do_execute, MMAIN,
				N_("Execute"), WHENHELP(execute_gist), TOGETHER);
#endif
#ifdef ENABLE_JUSTIFY
		add_to_funcs(do_justify, MMAIN,
				N_("Justify"), WHENHELP(justify_gist), BLANKAFTER);
#endif
	}

	add_to_funcs(report_cursor_position, MMAIN,
			/* TRANSLATORS: This refers to the position of the cursor. */
			N_("Location"), WHENHELP(cursorpos_gist), TOGETHER);

#if defined(PICO_TINY) || defined(ENABLE_JUSTIFY)
	/* Conditionally placing this one here or further on, to keep the
	 * help items nicely paired in most conditions. */
	add_to_funcs(do_gotolinecolumn, MMAIN,
			N_("Go To Line"), WHENHELP(gotoline_gist), BLANKAFTER);
#endif

#ifndef PICO_TINY
	add_to_funcs(do_mark, MMAIN,
			N_("Set Mark"), WHENHELP(mark_gist), TOGETHER);
#endif

	add_to_funcs(case_sens_void, MWHEREIS|MREPLACE,
			/* TRANSLATORS: Try to keep the next four strings at most 16 characters. */
			N_("Case sensitive"), WHENHELP(case_gist), TOGETHER);
	add_to_funcs(regexp_void, MWHEREIS|MREPLACE,
			N_("Reg.expression"), WHENHELP(regexp_gist), TOGETHER);
	add_to_funcs(backwards_void, MWHEREIS|MREPLACE,
			N_("Backwards"), WHENHELP(reverse_gist), BLANKAFTER);

	add_to_funcs(flip_replace, MWHEREIS,
			N_("Replace"), WHENHELP(replace_gist), BLANKAFTER);
	add_to_funcs(flip_replace, MREPLACE,
			N_("No Replace"), WHENHELP(whereis_gist), BLANKAFTER);

#ifdef ENABLE_HISTORIES
	add_to_funcs(get_older_item, MWHEREIS|MREPLACE|MREPLACEWITH|MWHEREISFILE,
			/* TRANSLATORS: Try to keep the next two strings at most 10 characters. */
			N_("Older"), WHENHELP(older_gist), TOGETHER);
	add_to_funcs(get_newer_item, MWHEREIS|MREPLACE|MREPLACEWITH|MWHEREISFILE,
			N_("Newer"), WHENHELP(newer_gist), BLANKAFTER);
#ifndef PICO_TINY
	add_to_funcs(get_older_item, MEXECUTE,
			N_("Older"), WHENHELP(older_command_gist), TOGETHER);
	add_to_funcs(get_newer_item, MEXECUTE,
			N_("Newer"), WHENHELP(newer_command_gist), BLANKAFTER);
#endif
#endif

#ifdef ENABLE_BROWSER
	add_to_funcs(goto_dir, MBROWSER,
			/* TRANSLATORS: Try to keep the next four strings at most 10 characters. */
			N_("Go To Dir"), WHENHELP(gotodir_gist), TOGETHER);
#ifdef ENABLE_HELP
	add_to_funcs(full_refresh, MBROWSER,
			N_("Refresh"), WHENHELP(browserrefresh_gist), BLANKAFTER);
#endif
	add_to_funcs(do_search_forward, MBROWSER,
			N_("Where Is"), WHENHELP(browserwhereis_gist), TOGETHER);
	add_to_funcs(do_search_backward, MBROWSER,
			N_("Where Was"), WHENHELP(browserwherewas_gist), TOGETHER);

	add_to_funcs(do_findprevious, MBROWSER,
			N_("Previous"), WHENHELP(findprev_gist), TOGETHER);
	add_to_funcs(do_findnext, MBROWSER,
			N_("Next"), WHENHELP(findnext_gist), BLANKAFTER);
#endif

#ifdef PICO_TINY
	add_to_funcs(to_prev_word, MMAIN,
			"Prev Word", WHENHELP(prevword_gist), TOGETHER);
	add_to_funcs(to_next_word, MMAIN,
			"Next Word", WHENHELP(nextword_gist), BLANKAFTER);
#else
	add_to_funcs(do_find_bracket, MMAIN,
			N_("To Bracket"), WHENHELP(bracket_gist), BLANKAFTER);

	add_to_funcs(do_search_backward, MMAIN|MHELP,
			/* TRANSLATORS: This starts a backward search. */
			N_("Where Was"), WHENHELP(wherewas_gist), TOGETHER);

	add_to_funcs(do_findprevious, MMAIN|MHELP,
			/* TRANSLATORS: This refers to searching the preceding occurrence. */
			N_("Previous"), WHENHELP(findprev_gist), TOGETHER);
	add_to_funcs(do_findnext, MMAIN|MHELP,
			N_("Next"), WHENHELP(findnext_gist), BLANKAFTER);
#endif

	add_to_funcs(do_left, MMAIN,
			/* TRANSLATORS: This means move the cursor one character back. */
			N_("Back"), WHENHELP(back_gist), TOGETHER);
	add_to_funcs(do_right, MMAIN,
			N_("Forward"), WHENHELP(forward_gist), TOGETHER);
#ifdef ENABLE_BROWSER
	add_to_funcs(do_left, MBROWSER,
			N_("Back"), WHENHELP(backfile_gist), TOGETHER);
	add_to_funcs(do_right, MBROWSER,
			N_("Forward"), WHENHELP(forwardfile_gist), TOGETHER);
#endif

#ifndef PICO_TINY
	add_to_funcs(to_prev_word, MMAIN,
			/* TRANSLATORS: Try to keep the next four strings at most 13 characters. */
			N_("Prev Word"), WHENHELP(prevword_gist), TOGETHER);
	add_to_funcs(to_next_word, MMAIN,
			N_("Next Word"), WHENHELP(nextword_gist), TOGETHER);
#endif
	add_to_funcs(do_home, MMAIN,
			/* TRANSLATORS: These two mean: "to beginning of line", "to end of line". */
			N_("Home"), WHENHELP(home_gist), TOGETHER);
	add_to_funcs(do_end, MMAIN,
			N_("End"), WHENHELP(end_gist), TOGETHER);
#ifndef PICO_TINY
	add_to_funcs(do_scroll_left, MMAIN,
			/* TRANSLATORS: Try to keep the next two strings at most 13 characters. */
			N_("Scroll Left"), WHENHELP(scrollleft_gist), TOGETHER);
	add_to_funcs(do_scroll_right, MMAIN,
			N_("Scroll Right"), WHENHELP(scrollright_gist), BLANKAFTER);
#endif

	add_to_funcs(do_up, MMAIN|MBROWSER|MHELP,
			/* TRANSLATORS: Try to keep the next two strings at most 10 characters. */
			N_("Prev Line"), WHENHELP(prevline_gist), TOGETHER);
	add_to_funcs(do_down, MMAIN|MBROWSER|MHELP,
			N_("Next Line"), WHENHELP(nextline_gist), TOGETHER);
#if !defined(PICO_TINY) || defined(ENABLE_HELP)
	add_to_funcs(do_scroll_up, MMAIN,
			/* TRANSLATORS: Try to keep the next four strings at most 13 characters. */
			N_("Scroll Up"), WHENHELP(scrollup_gist), TOGETHER);
	add_to_funcs(do_scroll_down, MMAIN,
			N_("Scroll Down"), WHENHELP(scrolldown_gist), BLANKAFTER);
#endif

	add_to_funcs(to_prev_block, MMAIN,
			N_("Prev Block"), WHENHELP(prevblock_gist), TOGETHER);
	add_to_funcs(to_next_block, MMAIN,
			N_("Next Block"), WHENHELP(nextblock_gist), TOGETHER);
#ifdef ENABLE_JUSTIFY
	add_to_funcs(to_para_begin, MMAIN|MGOTOLINE,
			/* TRANSLATORS: Try to keep these two strings at most 23 characters. */
			N_("Start of Paragraph"), WHENHELP(parabegin_gist), TOGETHER);
	add_to_funcs(to_para_end, MMAIN|MGOTOLINE,
			N_("End of Paragraph"), WHENHELP(paraend_gist), BLANKAFTER);
#endif

#ifndef PICO_TINY
	add_to_funcs(to_top_row, MMAIN,
			N_("Top Row"), WHENHELP(toprow_gist), TOGETHER);
	add_to_funcs(to_bottom_row, MMAIN,
			N_("Bottom Row"), WHENHELP(bottomrow_gist), BLANKAFTER);
#endif

	add_to_funcs(do_page_up, MMAIN|MHELP,
			/* TRANSLATORS: Try to keep the next four strings at most 10 characters. */
			N_("Prev Page"), WHENHELP(prevpage_gist), TOGETHER);
	add_to_funcs(do_page_down, MMAIN|MHELP,
			N_("Next Page"), WHENHELP(nextpage_gist), TOGETHER);

	add_to_funcs(to_first_line, MMAIN|MHELP|MGOTOLINE,
			N_("First Line"), WHENHELP(firstline_gist), TOGETHER);
	add_to_funcs(to_last_line, MMAIN|MHELP|MGOTOLINE,
			N_("Last Line"), WHENHELP(lastline_gist), BLANKAFTER);

#ifdef ENABLE_MULTIBUFFER
	add_to_funcs(switch_to_prev_buffer, MMAIN,
			/* TRANSLATORS: Try to keep these two strings at most 14 characters. */
			N_("Prev File"), WHENHELP(prevfile_gist), TOGETHER);
	add_to_funcs(switch_to_next_buffer, MMAIN,
			N_("Next File"), WHENHELP(nextfile_gist), BLANKAFTER);
#endif

#if !defined(PICO_TINY) && !defined(ENABLE_JUSTIFY)
	add_to_funcs(do_gotolinecolumn, MMAIN,
			N_("Go To Line"), WHENHELP(gotoline_gist), BLANKAFTER);
#endif

	add_to_funcs(do_tab, MMAIN,
			/* TRANSLATORS: The next four strings are names of keyboard keys. */
			N_("Tab"), WHENHELP(tab_gist), TOGETHER);
	add_to_funcs(do_enter, MMAIN,
			N_("Enter"), WHENHELP(enter_gist), BLANKAFTER);

	add_to_funcs(do_backspace, MMAIN,
			N_("Backspace"), WHENHELP(backspace_gist), TOGETHER);
	add_to_funcs(do_delete, MMAIN,
			N_("Delete"), WHENHELP(delete_gist), BLANKAFTER);

#ifndef PICO_TINY
	add_to_funcs(chop_previous_word, MMAIN,
			/* TRANSLATORS: The next two strings refer to deleting words. */
			N_("Chop Left"), WHENHELP(chopwordleft_gist), TOGETHER);
	add_to_funcs(chop_next_word, MMAIN,
			N_("Chop Right"), WHENHELP(chopwordright_gist), TOGETHER);
	add_to_funcs(cut_till_eof, MMAIN,
			N_("Cut Till End"), WHENHELP(cuttilleof_gist), BLANKAFTER);
#endif

#ifdef ENABLE_JUSTIFY
	add_to_funcs(do_full_justify, MMAIN,
			N_("Full Justify"), WHENHELP(fulljustify_gist), TOGETHER);
#endif

#ifndef PICO_TINY
	add_to_funcs(count_lines_words_and_characters, MMAIN,
			N_("Word Count"), WHENHELP(wordcount_gist), TOGETHER);
#else
	add_to_funcs(copy_text, MMAIN,
			N_("Copy"), WHENHELP(copy_gist), BLANKAFTER);
#endif

	add_to_funcs(do_verbatim_input, MMAIN,
			N_("Verbatim"), WHENHELP(verbatim_gist), BLANKAFTER);

#ifdef PICO_TINY
	add_to_funcs(do_search_backward, MMAIN,
			"Where Was", WHENHELP(wherewas_gist), BLANKAFTER);
#else
	add_to_funcs(do_indent, MMAIN,
			N_("Indent"), WHENHELP(indent_gist), TOGETHER);
	add_to_funcs(do_unindent, MMAIN,
			N_("Unindent"), WHENHELP(unindent_gist), BLANKAFTER);
#endif
#ifdef ENABLE_COMMENT
	add_to_funcs(do_comment, MMAIN,
			N_("Comment Lines"), WHENHELP(comment_gist), TOGETHER);
#endif
#ifdef ENABLE_WORDCOMPLETION
	add_to_funcs(complete_a_word, MMAIN,
			N_("Complete"), WHENHELP(completion_gist), BLANKAFTER);
#endif

#ifndef PICO_TINY
	add_to_funcs(record_macro, MMAIN,
			N_("Record"), WHENHELP(recordmacro_gist), TOGETHER);
	add_to_funcs(run_macro, MMAIN,
			N_("Run Macro"), WHENHELP(runmacro_gist), BLANKAFTER);

	add_to_funcs(zap_text, MMAIN,
			/* TRANSLATORS: This refers to deleting a line or marked region. */
			N_("Zap"), WHENHELP(zap_gist), BLANKAFTER);

	add_to_funcs(put_or_lift_anchor, MMAIN,
			N_("Anchor"), WHENHELP(anchor_gist), TOGETHER);
	add_to_funcs(to_prev_anchor, MMAIN,
			N_("Up to anchor"), WHENHELP(prevanchor_gist), TOGETHER);
	add_to_funcs(to_next_anchor, MMAIN,
			N_("Down to anchor"), WHENHELP(nextanchor_gist), BLANKAFTER);
#endif

#ifdef ENABLE_SPELLER
	add_to_funcs(do_spell, MMAIN,
			N_("Spell Check"), WHENHELP(spell_gist), TOGETHER);
#endif
#ifdef ENABLE_LINTER
	add_to_funcs(do_linter, MMAIN,
			N_("Linter"), WHENHELP(lint_gist), TOGETHER);
#endif
#ifdef ENABLE_FORMATTER
	add_to_funcs(do_formatter, MMAIN,
			N_("Formatter"), WHENHELP(formatter_gist), BLANKAFTER);
#endif
#ifndef PICO_TINY
	/* Although not allowed in restricted mode, keep execution rebindable. */
	if (ISSET(RESTRICTED))
		add_to_funcs(do_execute, MMAIN,
				N_("Execute"), WHENHELP(execute_gist), TOGETHER);

	add_to_funcs(do_suspend, MMAIN,
			N_("Suspend"), WHENHELP(suspend_gist), TOGETHER);
#endif

#ifdef ENABLE_HELP
	add_to_funcs(full_refresh, MMAIN,
			N_("Refresh"), WHENHELP(refresh_gist), BLANKAFTER);
#endif
#ifndef PICO_TINY
	add_to_funcs(do_center, MMAIN,
			N_("Center"), WHENHELP(center_gist), TOGETHER);
	add_to_funcs(do_cycle, MMAIN,
			N_("Cycle"), WHENHELP(cycle_gist), BLANKAFTER);
#endif

	add_to_funcs(do_savefile, MMAIN,
			N_("Save"), WHENHELP(savefile_gist), BLANKAFTER);

#ifdef ENABLE_MULTIBUFFER
	/* Include the new-buffer toggle only when it can actually be used. */
	if (!ISSET(RESTRICTED) && !ISSET(VIEW_MODE))
		add_to_funcs(flip_newbuffer, MINSERTFILE|MEXECUTE,
				N_("New Buffer"), WHENHELP(newbuffer_gist), TOGETHER);
#endif
#ifndef PICO_TINY
	add_to_funcs(flip_pipe, MEXECUTE,
			N_("Pipe Text"), WHENHELP(pipe_gist), BLANKAFTER);
#endif
#ifdef ENABLE_SPELLER
	add_to_funcs(do_spell, MEXECUTE,
			/* TRANSLATORS: Try to keep the next four strings at most 10 characters. */
			N_("Spell Check"), WHENHELP(spell_gist), TOGETHER);
#endif
#ifdef ENABLE_LINTER
	add_to_funcs(do_linter, MEXECUTE,
			N_("Linter"), WHENHELP(lint_gist), BLANKAFTER);
#endif
#ifdef ENABLE_JUSTIFY
	add_to_funcs(do_full_justify, MEXECUTE,
			N_("Full Justify"), WHENHELP(fulljustify_gist), TOGETHER);
#endif
#ifdef ENABLE_FORMATTER
	add_to_funcs(do_formatter, MEXECUTE,
			N_("Formatter"), WHENHELP(formatter_gist), BLANKAFTER);
#endif

#ifndef PICO_TINY
	add_to_funcs(dos_format, MWRITEFILE,
			N_("DOS Format"), WHENHELP(dos_gist), TOGETHER);

	/* If we're using restricted mode, the Append, Prepend, and Backup toggles
	 * are disabled.  The first and second are not useful as they only allow
	 * reduplicating the current file, and the third is not allowed as it
	 * would write to a file not specified on the command line. */
	if (!ISSET(RESTRICTED)) {
		add_to_funcs(back_it_up, MWRITEFILE,
				N_("Backup File"), WHENHELP(backup_gist), TOGETHER);

		add_to_funcs(append_it, MWRITEFILE,
				N_("Append"), WHENHELP(append_gist), TOGETHER);
		add_to_funcs(prepend_it, MWRITEFILE,
				N_("Prepend"), WHENHELP(prepend_gist), BLANKAFTER);
	}

	add_to_funcs(flip_convert, MINSERTFILE,
			N_("No Conversion"), WHENHELP(convert_gist), BLANKAFTER);

	/* Command execution is only available when not in restricted mode. */
	if (!ISSET(RESTRICTED) && !ISSET(VIEW_MODE))
		add_to_funcs(flip_execute, MINSERTFILE,
				N_("Execute Command"), WHENHELP(execute_gist), BLANKAFTER);

	add_to_funcs(cut_till_eof, MEXECUTE,
			N_("Cut Till End"), WHENHELP(cuttilleof_gist), BLANKAFTER);

	add_to_funcs(do_suspend, MEXECUTE,
			N_("Suspend"), WHENHELP(suspend_gist), BLANKAFTER);
#endif /* !PICO_TINY */

	add_to_funcs(discard_buffer, MWRITEFILE,
			N_("Discard buffer"), WHENHELP(discardbuffer_gist), BLANKAFTER);

#ifdef ENABLE_BROWSER
	/* The file browser is only available when not in restricted mode. */
	if (!ISSET(RESTRICTED))
		add_to_funcs(to_files, MWRITEFILE|MINSERTFILE,
				/* TRANSLATORS: This invokes the file browser. */
				N_("Browse"), WHENHELP(tofiles_gist), BLANKAFTER);

	add_to_funcs(do_page_up, MBROWSER,
			N_("Prev Page"), WHENHELP(prevpage_gist), TOGETHER);
	add_to_funcs(do_page_down, MBROWSER,
			N_("Next Page"), WHENHELP(nextpage_gist), TOGETHER);

	add_to_funcs(to_first_file, MBROWSER|MWHEREISFILE,
			N_("First File"), WHENHELP(firstfile_gist), TOGETHER);
	add_to_funcs(to_last_file, MBROWSER|MWHEREISFILE,
			N_("Last File"), WHENHELP(lastfile_gist), BLANKAFTER);

#ifndef PICO_TINY
	add_to_funcs(to_prev_word, MBROWSER,
			N_("Left Column"), WHENHELP(browserlefthand_gist), TOGETHER);
	add_to_funcs(to_next_word, MBROWSER,
			N_("Right Column"), WHENHELP(browserrighthand_gist), TOGETHER);
	add_to_funcs(to_prev_block, MBROWSER,
			N_("Top Row"), WHENHELP(browsertoprow_gist), TOGETHER);
	add_to_funcs(to_next_block, MBROWSER,
			N_("Bottom Row"), WHENHELP(browserbottomrow_gist), BLANKAFTER);
#endif
#endif /* ENABLE_BROWSER */

#ifdef ENABLE_LINTER
	add_to_funcs(do_page_up, MLINTER,
			/* TRANSLATORS: The next two strings may be up to 37 characters each. */
			N_("Previous Linter message"), WHENHELP(prevlint_gist), TOGETHER);
	add_to_funcs(do_page_down, MLINTER,
			N_("Next Linter message"), WHENHELP(nextlint_gist), TOGETHER);
#endif

#ifdef __linux__
#define SLASH_OR_DASH  (on_a_vt) ? "^-" : "^/"
#else
#define SLASH_OR_DASH  "^/"
#endif

	/* Link key combos to functions in certain menus. */
	if (ISSET(MODERN_BINDINGS))
		make_modern_bindings(FALSE);
	else
		make_classic_bindings();
	add_to_sclist(MMAIN, "Esc", COMMAND_KEY, do_command_menu);
	add_to_sclist((MMOST & ~MMAIN) | MYESNO, "Esc", COMMAND_KEY, do_cancel);
	add_to_sclist(MHELP|MBROWSER, "Esc", COMMAND_KEY, do_exit);
	add_to_sclist(MMOST|MBROWSER, "^M", '\r', do_enter);
	add_to_sclist(MMOST, "^I", '\t', do_tab);
	add_to_sclist(MMOST, "Bsp", KEY_BACKSPACE, do_backspace);
	add_to_sclist(MMOST, "Del", KEY_DC, do_delete);
#ifdef ENABLE_UTF8
	if (using_utf8) {
		add_to_sclist(MMOST|MBROWSER|MHELP, "\xE2\x97\x82", KEY_LEFT, do_left);
		add_to_sclist(MMOST|MBROWSER|MHELP, "\xE2\x96\xb8", KEY_RIGHT, do_right);
		add_to_sclist(MMAIN|MBROWSER|MHELP, "\xE2\x96\xb4", KEY_UP, do_up);
		add_to_sclist(MMAIN|MBROWSER|MHELP, "\xE2\x96\xbe", KEY_DOWN, do_down);
		add_to_sclist(MSOME, "^\xE2\x97\x82", CONTROL_LEFT, to_prev_word);
		add_to_sclist(MSOME, "^\xE2\x96\xb8", CONTROL_RIGHT, to_next_word);
#ifndef PICO_TINY
		add_to_sclist(MHELP, "M-\xE2\x96\xb4", ALT_UP, do_scroll_up);
		add_to_sclist(MHELP, "M-\xE2\x96\xbe", ALT_DOWN, do_scroll_down);
#endif
		add_to_sclist(MMAIN|MBROWSER|MLINTER, "^\xE2\x96\xb4", CONTROL_UP, to_prev_block);
		add_to_sclist(MMAIN|MBROWSER|MLINTER, "^\xE2\x96\xbe", CONTROL_DOWN, to_next_block);
	} else
#endif
	{
		add_to_sclist(MMOST|MBROWSER|MHELP, "Left", KEY_LEFT, do_left);
		add_to_sclist(MMOST|MBROWSER|MHELP, "Right", KEY_RIGHT, do_right);
		add_to_sclist(MMAIN|MBROWSER|MHELP, "Up", KEY_UP, do_up);
		add_to_sclist(MMAIN|MBROWSER|MHELP, "Down", KEY_DOWN, do_down);
		add_to_sclist(MSOME, "^Left", CONTROL_LEFT, to_prev_word);
		add_to_sclist(MSOME, "^Right", CONTROL_RIGHT, to_next_word);
#ifndef PICO_TINY
		add_to_sclist(MHELP, "M-Up", ALT_UP, do_scroll_up);
		add_to_sclist(MHELP, "M-Down", ALT_DOWN, do_scroll_down);
#endif
		add_to_sclist(MMAIN|MBROWSER|MLINTER, "^Up", CONTROL_UP, to_prev_block);
		add_to_sclist(MMAIN|MBROWSER|MLINTER, "^Down", CONTROL_DOWN, to_next_block);
	}
	add_to_sclist(MMAIN|MBROWSER|MHELP|MLINTER, "PgUp", KEY_PPAGE, do_page_up);
	add_to_sclist(MMAIN|MBROWSER|MHELP|MLINTER, "PgDn", KEY_NPAGE, do_page_down);
	add_to_sclist(MMOST, "Home", KEY_HOME, do_home);
	add_to_sclist(MMOST, "End", KEY_END, do_end);
	add_to_sclist(MHELP, "M-\\", 0, to_first_line);
	add_to_sclist(MHELP, "M-/", 0, to_last_line);
	add_to_sclist(MMAIN|MHELP, "^Home", CONTROL_HOME, to_first_line);
	add_to_sclist(MMAIN|MHELP, "^End", CONTROL_END, to_last_line);
	add_to_sclist(MBROWSER|MHELP, "M-B", 0, do_findprevious);
	add_to_sclist(MBROWSER|MHELP, "M-F", 0, do_findnext);
	add_to_sclist(MBROWSER|MHELP, "M-Q", 0, do_findprevious);
	add_to_sclist(MBROWSER|MHELP, "M-W", 0, do_findnext);
#ifndef PICO_TINY
	add_to_sclist(MMAIN, "M-U", 0, do_undo);
	add_to_sclist(MMAIN, "M-E", 0, do_redo);
#endif
	add_to_sclist(MMOST & ~MMAIN, "^B", 0, do_left);
	add_to_sclist(MMOST & ~MMAIN, "^F", 0, do_right);
	add_to_sclist(((MMOST & ~MMAIN) | MYESNO), "^C", 0, do_cancel);
#ifndef PICO_TINY
	add_to_sclist(MMAIN, "Sh-Tab", SHIFT_TAB, do_unindent);
	add_to_sclist(MMAIN, "M-Bsp", CONTROL_SHIFT_DELETE, chop_previous_word);
	add_to_sclist(MMAIN, "Sh-^Del", CONTROL_SHIFT_DELETE, chop_previous_word);
	add_to_sclist(MMAIN, "^Del", CONTROL_DELETE, chop_next_word);
	add_to_sclist((MMOST|MBROWSER|MHELP|MYESNO)&~MMAIN, "^L", 0, full_refresh);
#else
	add_to_sclist((MMOST|MBROWSER|MHELP|MYESNO)&~MMAIN, "^L", 0, full_refresh);
#endif
	add_to_sclist(MMOST|MBROWSER, "Enter", KEY_ENTER, do_enter);
	add_to_sclist(MMOST, "Tab", '\t', do_tab);
	add_to_sclist(MMOST, "Sh-Del", SHIFT_DELETE, do_backspace);
#if !defined(PICO_TINY) || defined(ENABLE_HELP)
	add_to_sclist(MHELP, "M--", 0, do_scroll_up);
	add_to_sclist(MHELP, "M-+", 0, do_scroll_down);
	add_to_sclist(MHELP, "M-_", 0, do_scroll_up);
	add_to_sclist(MHELP, "M-=", 0, do_scroll_down);
#endif

	add_to_sclist(MWHEREIS|MREPLACE, "M-C", 0, case_sens_void);
	add_to_sclist(MWHEREIS|MREPLACE, "M-R", 0, regexp_void);
	add_to_sclist(MWHEREIS|MREPLACE, "M-B", 0, backwards_void);
	add_to_sclist(MWHEREIS|MREPLACE, "^R", 0, flip_replace);
	/* Add this blind keystroke for long-time users. */
	add_to_sclist(MWHEREIS|MGOTOLINE, "^T", 0, flip_goto);
#ifdef ENABLE_HISTORIES
#ifdef ENABLE_UTF8
	if (using_utf8) {
		add_to_sclist(MENUS_WITH_OLDER_NEWER, "\xE2\x96\xb4", KEY_UP, get_older_item);
		add_to_sclist(MENUS_WITH_OLDER_NEWER, "\xE2\x96\xbe", KEY_DOWN, get_newer_item);
	} else
#endif
	{
		add_to_sclist(MENUS_WITH_OLDER_NEWER, "Up", KEY_UP, get_older_item);
		add_to_sclist(MENUS_WITH_OLDER_NEWER, "Down", KEY_DOWN, get_newer_item);
	}
#endif
#ifdef ENABLE_JUSTIFY
	add_to_sclist(MGOTOLINE, "^W", 0, to_para_begin);
	add_to_sclist(MGOTOLINE, "^O", 0, to_para_end);
#endif
	/* Some people are used to having these keystrokes in the Search menu. */
	add_to_sclist(MGOTOLINE|MWHEREIS|MFINDINHELP, "^Y", 0, to_first_line);
#ifdef ENABLE_BROWSER
	add_to_sclist(MWHEREISFILE, "^Y", 0, to_first_file);
	add_to_sclist(MWHEREISFILE, "^V", 0, to_last_file);
	add_to_sclist(MBROWSER|MWHEREISFILE, "M-\\", 0, to_first_file);
	add_to_sclist(MBROWSER|MWHEREISFILE, "M-/", 0, to_last_file);
	add_to_sclist(MBROWSER, "Home", KEY_HOME, to_first_file);
	add_to_sclist(MBROWSER, "End", KEY_END, to_last_file);
	add_to_sclist(MBROWSER, "^Home", CONTROL_HOME, to_first_file);
	add_to_sclist(MBROWSER, "^End", CONTROL_END, to_last_file);
	add_to_sclist(MBROWSER, SLASH_OR_DASH, 0, goto_dir);
	add_to_sclist(MBROWSER, "M-G", 0, goto_dir);
	add_to_sclist(MBROWSER, "^_", 0, goto_dir);
#endif
#if defined(ENABLE_BROWSER) || defined(ENABLE_HELP)
	add_to_sclist(MBROWSER|MHELP, "^C", 0, do_exit);
	add_to_sclist(MBROWSER|MHELP, "Bsp", KEY_BACKSPACE, do_page_up);
	add_to_sclist(MBROWSER|MHELP, "Sh-Del", SHIFT_DELETE, do_page_up);
	add_to_sclist(MBROWSER|MHELP, "Space", 0x20, do_page_down);
#endif
	if (!ISSET(PRESERVE))
		add_to_sclist(MWRITEFILE, "^Q", 0, discard_buffer);
#ifndef PICO_TINY
	add_to_sclist(MWRITEFILE, "M-D", 0, dos_format);
	/* Only when not in restricted mode, allow making backups,
	 * appending, prepending, and executing a command. */
	if (!ISSET(RESTRICTED) && !ISSET(VIEW_MODE)) {
		add_to_sclist(MWRITEFILE, "M-B", 0, back_it_up);
		add_to_sclist(MWRITEFILE, "M-A", 0, append_it);
		add_to_sclist(MWRITEFILE, "M-P", 0, prepend_it);
		add_to_sclist(MINSERTFILE|MEXECUTE, "^X", 0, flip_execute);
	}
	add_to_sclist(MINSERTFILE, "M-N", 0, flip_convert);
#endif
#ifdef ENABLE_MULTIBUFFER
	if (!ISSET(RESTRICTED) && !ISSET(VIEW_MODE)) {
		add_to_sclist(MINSERTFILE|MEXECUTE, "M-F", 0, flip_newbuffer);
#ifndef PICO_TINY
		add_to_sclist(MEXECUTE, "M-\\", 0, flip_pipe);
#endif
	}
#endif
#if defined(ENABLE_SPELLER) && !defined(PICO_TINY)
	if (!ISSET(PRESERVE))
		add_to_sclist(MEXECUTE, "^S", 0, do_spell);
	add_to_sclist(MEXECUTE, "^T", 0, do_spell);
#endif
#ifdef ENABLE_LINTER
	add_to_sclist(MEXECUTE, "^Y", 0, do_linter);
#endif
#ifdef ENABLE_FORMATTER
	add_to_sclist(MEXECUTE, "^O", 0, do_formatter);
#endif
#ifndef PICO_TINY
	add_to_sclist(MEXECUTE, "^Z", 0, do_suspend);
#endif
#ifdef ENABLE_BROWSER
	/* Only when not in restricted mode, allow entering the file browser. */
	if (!ISSET(RESTRICTED))
		add_to_sclist(MWRITEFILE|MINSERTFILE, "^T", 0, to_files);
	/* Allow exiting the file browser with the same key as used for entry. */
	add_to_sclist(MBROWSER, "^T", 0, do_exit);
#endif
#ifdef ENABLE_HELP
	/* Allow exiting the help viewer with the same keys as used for entry. */
	add_to_sclist(MHELP, "^G", 0, do_exit);
	add_to_sclist(MHELP, "F1", KEY_F(1), do_exit);
	add_to_sclist(MHELP, "Home", KEY_HOME, to_first_line);
	add_to_sclist(MHELP, "End", KEY_END, to_last_line);
#endif
#ifdef ENABLE_LINTER
	add_to_sclist(MLINTER, "^X", 0, do_cancel);
#endif
	add_to_sclist(MMOST & ~MFINDINHELP, "F1", KEY_F(1), do_help);
	add_to_sclist(MMAIN|MBROWSER|MHELP, "F2", KEY_F(2), do_exit);
	add_to_sclist(MMAIN, "F3", KEY_F(3), do_writeout);
	add_to_sclist(MBROWSER|MHELP, "F6", KEY_F(6), do_search_forward);
	add_to_sclist(MBROWSER|MHELP|MLINTER, "F7", KEY_F(7), do_page_up);
	add_to_sclist(MBROWSER|MHELP|MLINTER, "F8", KEY_F(8), do_page_down);
	add_to_sclist(MMOST, "", CONTROL_SHIFT_C, copy_text);
	add_to_sclist(MMOST, "", CONTROL_SHIFT_V, paste_text);
#ifndef PICO_TINY
	add_to_sclist((MMOST & ~MMAIN) | MYESNO, "", KEY_CANCEL, do_cancel);
	add_to_sclist(MMAIN, "", START_OF_PASTE, suck_up_input_and_paste_it);
	add_to_sclist(MMOST, "", START_OF_PASTE, do_nothing);
	add_to_sclist(MMOST, "", END_OF_PASTE, do_nothing);
#else
	add_to_sclist(MMOST|MBROWSER|MHELP|MYESNO, "", KEY_FRESH, full_refresh);
#endif
}

#ifndef PICO_TINY
/* Return the textual description that corresponds to the given flag. */
const char *epithet_of_flag(int flag)
{
	switch (flag) {
		case ZERO:
			/* TRANSLATORS: The next thirteen strings are toggle descriptions;
			 * they are best kept shorter than 40 characters, but may be longer. */
			return N_("Hidden interface");
		case NO_HELP:
			return N_("Help mode");
		case CONSTANT_SHOW:
			return N_("Constant cursor position display");
		case LINE_NUMBERS:
			return N_("Line numbering");
		case WHITESPACE_DISPLAY:
			return N_("Whitespace display");
		case NO_SYNTAX:
			return N_("Color syntax highlighting");
		case SOFTWRAP:
			return N_("Soft wrapping of overlong lines");
		case BREAK_LONG_LINES:
			return N_("Hard wrapping of overlong lines");
		case TABS_TO_SPACES:
			return N_("Conversion of typed tabs to spaces");
		case AUTOINDENT:
			return N_("Auto indent");
		case SMART_HOME:
			return N_("Smart home key");
		case CUT_FROM_CURSOR:
			return N_("Cut to end");
		case USE_MOUSE:
			return N_("Mouse support");
		default:
			return "Ehm...";
	}
}
#endif /* !PICO_TINY */
