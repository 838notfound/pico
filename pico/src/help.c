/**************************************************************************
 *   help.c  --  This file is part of GNU pico.                           *
 *                                                                        *
 *   Copyright (C) 2000-2011, 2013-2026 Free Software Foundation, Inc.    *
 *   Copyright (C) 2017 Rishabh Dave                                      *
 *   Copyright (C) 2014-2020, 2026 Benno Schulenberg                      *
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

#ifdef ENABLE_HELP

#include <errno.h>
#include <string.h>

static char *help_text = NULL;
		/* The text displayed in the help window. */
static const char *start_of_body = NULL;
		/* The point in the help text just after the title. */
static char *end_of_intro = NULL;
		/* The point in the help text where the shortcut descriptions begin. */
static size_t location;
		/* The offset (in bytes) of the topleft of the shown help text. */

/* Allocate space for the help text for the current menu,
 * and concatenate the different pieces of text into it. */
void help_init(void)
{
	const char *htx[3];
		/* Holds the introductory part of the help text -- broken into three
		 * chunks to avoid a single string getting too long for the compiler. */
	size_t textsize = 0;
	const funcstruct *f;
	const keystruct *s;
	char *ptr;

	/* Pick the introduction appropriate for the current menu. */
	if (currmenu & (MWHEREIS|MREPLACE)) {
		htx[0] = N_("Search Command Help Text\n\n "
				"Enter the words or characters you would like to "
				"search for, and then press Enter.  If there is a "
				"match for the text you entered, the screen will be "
				"updated to the location of the nearest match for the "
				"search string.\n\n The previous search string will be "
				"shown in brackets after the search prompt.  Hitting "
				"Enter without entering any text will perform the "
				"previous search.  ");
		htx[1] = N_("If you have selected text with the mark and then "
				"search to replace, only matches in the selected text "
				"will be replaced.\n\n The following function keys are "
				"available in Search mode:\n\n");
		htx[2] = NULL;
	} else if (currmenu == MREPLACEWITH) {
		htx[0] = N_("=== Replacement ===\n\n "
				"Type the characters that should replace what you "
				"typed at the previous prompt, and press Enter.\n\n");
		htx[1] = N_(" The following function keys "
				"are available at this prompt:\n\n");
		htx[2] = NULL;
	} else if (currmenu == MGOTOLINE) {
		htx[0] = N_("Go To Line Help Text\n\n "
				"Enter the line number that you wish to go to and hit "
				"Enter.  If there are fewer lines of text than the "
				"number you entered, you will be brought to the last "
				"line of the file.\n\n The following function keys are "
				"available in Go To Line mode:\n\n");
		htx[1] = NULL;
		htx[2] = NULL;
	} else if (currmenu == MINSERTFILE) {
		htx[0] = N_("Insert File Help Text\n\n "
				"Type in the name of a file to be inserted into the "
				"current file buffer at the current cursor "
				"location.\n\n If you have compiled pico with multiple "
				"file buffer support, and enable multiple file buffers "
				"with the -F or --multibuffer command line flags, the "
				"M-F toggle, or a picorc file, inserting a file "
				"will cause it to be loaded into a separate buffer "
				"(use M-, and M-. to switch between file buffers).  ");
		htx[1] = N_("If you need another blank buffer, do not enter "
				"any filename, or type in a nonexistent filename at "
				"the prompt and press Enter.\n\n The following "
				"function keys are available in Insert File mode:\n\n");
		htx[2] = NULL;
	} else if (currmenu == MWRITEFILE) {
		htx[0] = N_("Write File Help Text\n\n "
				"Type the name that you wish to save the current file "
				"as and press Enter to save the file.\n\n If you have "
				"selected text with the mark, you will be prompted to "
				"save only the selected portion to a separate file.  To "
				"reduce the chance of overwriting the current file with "
				"just a portion of it, the current filename is not the "
				"default in this mode.\n\n The following function keys "
				"are available in Write File mode:\n\n");
		htx[1] = NULL;
		htx[2] = NULL;
#ifdef ENABLE_BROWSER
	} else if (currmenu == MBROWSER) {
		htx[0] = N_("File Browser Help Text\n\n "
				"The file browser is used to visually browse the "
				"directory structure to select a file for reading "
				"or writing.  You may use the arrow keys or Page Up/"
				"Down to browse through the files, and S or Enter to "
				"choose the selected file or enter the selected "
				"directory.  To move up one level, select the "
				"directory called \"..\" at the top of the file "
				"list.\n\n The following function keys are available "
				"in the file browser:\n\n");
		htx[1] = NULL;
		htx[2] = NULL;
	} else if (currmenu == MWHEREISFILE) {
		htx[0] = N_("Browser Search Command Help Text\n\n "
				"Enter the words or characters you would like to "
				"search for, and then press Enter.  If there is a "
				"match for the text you entered, the screen will be "
				"updated to the location of the nearest match for the "
				"search string.\n\n The previous search string will be "
				"shown in brackets after the search prompt.  Hitting "
				"Enter without entering any text will perform the "
				"previous search.\n\n");
		htx[1] = N_(" The following function keys "
				"are available at this prompt:\n\n");
		htx[2] = NULL;
	} else if (currmenu == MGOTODIR) {
		htx[0] = N_("Browser Go To Directory Help Text\n\n "
				"Enter the name of the directory you would like to "
				"browse to.\n\n If tab completion has not been "
				"disabled, you can use the Tab key to (attempt to) "
				"automatically complete the directory name.\n\n The "
				"following function keys are available in Browser Go "
				"To Directory mode:\n\n");
		htx[1] = NULL;
		htx[2] = NULL;
#endif
#ifndef PICO_TINY
	} else if (currmenu == MEXECUTE) {
		htx[0] = N_("Execute Command Help Text\n\n "
				"This mode allows you to insert the output of a "
				"command run by the shell into the current buffer (or "
				"into a new buffer).  If the command is preceded by '|' "
				"(the pipe symbol), the current contents of the buffer "
				"(or marked region) will be piped to the command.  ");
		htx[1] = N_("If you just need another blank buffer, do not enter any "
				"command.\n\n You can also pick one of four tools, or cut a "
				"large piece of the buffer, or put the editor to sleep.\n\n");
		htx[2] = N_(" The following function keys "
				"are available at this prompt:\n\n");
#endif
#ifdef ENABLE_SPELLER
	} else if (currmenu == MSPELL) {
		htx[0] = N_("=== Spelling correction ===\n\n "
				"The spell checker has examined the spelling of all text "
				"in the current buffer or marked region.  An unknown word "
				"has been encountered -- it is highlighted and a replacement "
				"can now be edited.  After this you will be asked whether "
				"to replace each instance of that unknown word.\n\n");
		htx[1] = N_(" The following function keys "
				"are available at this prompt:\n\n");
		htx[2] = NULL;
#endif
#ifdef ENABLE_LINTER
	} else if (currmenu == MLINTER) {
		htx[0] = N_("=== Linter ===\n\n "
				"In this mode, the status bar shows an error message or "
				"warning, and the cursor is put at the corresponding "
				"position in the file.  With PageUp and PageDown you "
				"can switch to earlier and later messages.\n\n");
		htx[1] = N_(" The following function keys are "
				"available in Linter mode:\n\n");
		htx[2] = NULL;
#endif
	} else {
		htx[0] = N_("pico Legacy Help Guide\n\n "
				"pico runs in full-screen barless mode by default.  Syntax "
				"highlighting loads automatically from /usr/share/nano/*.nanorc.\n\n "
				"Configure options in ~/.config/pico/pico.conf, e.g.:\n "
				"  accent = cyan         (accent color for line numbers & Esc arrow)\n "
				"  linenumbers = true    (show line numbers at left; off by default)\n "
				"  tabsize = 4           (spaces per tab)\n\n ");
		htx[1] = N_("Direct shortcuts ('^' = Ctrl, 'M-' = Alt, 'Sh-' = Shift) are "
				"reserved for core actions and essential text editing and "
				"navigation (arrows, Home/End, PgUp/PgDn, Backspace/Delete, "
				"and Shift/Ctrl modifiers for selection and word/line moves).\n\n ");
		htx[2] = N_("For all other features, press Esc to open the command bar "
				"(right arrow on the bottom line) and press a single command key "
				"immediately (no Enter needed), or press 1-4 for a sub-page "
				"(0/Backspace goes back, Esc cancels).\n\n"
				"Direct Keyboard Shortcuts:\n\n");
	}

	/* Translate the introduction and determine its total size. */
	for (int k = 0; k < 3 && htx[k]; k++) {
		htx[k] = _(htx[k]);
		textsize += strlen(htx[k]);
	}

	/* Calculate the length of the descriptions of the shortcuts.
	 * Each entry has one or two keystrokes, which fill 17 cells,
	 * plus translated text, plus one or two \n's. */
	for (f = allfuncs; f != NULL; f = f->next)
		if (f->menus & currmenu)
			textsize += strlen(_(f->phrase)) + 21;

	size_t cmd_count = 0;
	const cmdentry *cmds = get_command_table(&cmd_count);
	const char *cmd_banner = _("\nEscape Commands (press Esc, optionally 1-4 for page, then key):\n");
	if (currmenu == MMAIN) {
		const char *last_cat = NULL;
		textsize += strlen(cmd_banner) + 4;
		for (size_t i = 0; i < cmd_count; i++) {
			if (last_cat == NULL || strcmp(last_cat, cmds[i].category) != 0) {
				last_cat = cmds[i].category;
				textsize += strlen(_(last_cat)) + 8;
			}
			textsize += strlen(_(cmds[i].description)) + 28;
		}
	}

	/* Allocate memory for the help text. */
	help_text = nmalloc(textsize + 1);

	/* Now add the text we want. */
	strcpy(help_text, htx[0]);
	if (htx[1])
		strcat(help_text, htx[1]);
	if (htx[2])
		strcat(help_text, htx[2]);

	/* Remember this end-of-introduction, start-of-shortcuts. */
	end_of_intro = help_text + strlen(help_text);
	ptr = end_of_intro;

	/* Now add the shortcuts and their descriptions. */
	for (f = allfuncs; f != NULL; f = f->next) {
		int tally = 0;

		if ((f->menus & currmenu) == 0)
			continue;

		if (currmenu == MMAIN && first_sc_for(MMAIN, f->func) == NULL)
			continue;

		/* Show the first two shortcuts (if any) for each function. */
		for (s = sclist; s != NULL; s = s->next) {
			if ((s->menus & currmenu) && s->func == f->func && s->keystr[0]) {
				/* Make the first column 7 cells wide and the second 10. */
				if (++tally == 1) {
					sprintf(ptr, "%s                ", s->keystr);
					/* Unicode arrows take three bytes instead of one. */
					ptr += (strstr(s->keystr, "\xE2") ? 9 : 7);
				} else {
					sprintf(ptr, "(%s)       ", s->keystr);
					ptr += (strstr(s->keystr, "\xE2") ? 12 : 10);
					break;
				}
			}
		}

		if (tally == 0)
			ptr += sprintf(ptr, "\t\t ");
		else if (tally == 1)
			ptr += 10;

		/* The shortcut's description. */
		ptr += sprintf(ptr, "%s\n", _(f->phrase));

		if (f->blank_after)
			ptr += sprintf(ptr, "\n");
	}

	if (currmenu == MMAIN) {
		const char *last_cat = NULL;
		ptr += sprintf(ptr, "%s", cmd_banner);
		for (size_t i = 0; i < cmd_count; i++) {
			char seqbuf[16];
			if (last_cat == NULL || strcmp(last_cat, cmds[i].category) != 0) {
				last_cat = cmds[i].category;
				ptr += sprintf(ptr, "\n%s:\n", _(last_cat));
			}
			if (cmds[i].page == 0)
				snprintf(seqbuf, sizeof(seqbuf), "Esc %c", cmds[i].key);
			else
				snprintf(seqbuf, sizeof(seqbuf), "Esc %d %c", cmds[i].page, cmds[i].key);
			ptr += sprintf(ptr, "  %-15s%s\n", seqbuf, _(cmds[i].description));
		}
	}
}

/* Hard-wrap the concatenated help text, and write it into a new buffer. */
void wrap_help_text_into_buffer(void)
{
	/* Avoid overtight and overwide paragraphs in the introductory text. */
	size_t wrapping_point = ((COLS < 40) ? 40 : (COLS > 74) ? 74 : COLS) - sidebar;
	const char *ptr = start_of_body;
	size_t sum = 0;

	make_new_buffer();

	/* Ensure there is a blank line at the top of the text, for esthetics. */
	if ((ISSET(MINIBAR) || !ISSET(EMPTY_LINE)) && LINES > 6) {
		openfile->current->data = reuse_with_copy(openfile->current->data, " ");
		openfile->current->next = make_new_node(openfile->current);
		openfile->current = openfile->current->next;
	}

	/* Copy the help text into the just-created new buffer. */
	while (*ptr) {
		int length, shim;
		char *oneline;

		if (ptr == end_of_intro)
			wrapping_point = ((COLS < 40) ? 40 : COLS) - sidebar;

		if (ptr < end_of_intro || *(ptr - 1) == '\n') {
			length = break_line(ptr, wrapping_point, TRUE);
			oneline = nmalloc(length + 1);
			shim = (*(ptr + length - 1) == ' ') ? 0 : 1;
			snprintf(oneline, length + shim, "%s", ptr);
		} else {
			length = break_line(ptr, ((COLS < 40) ? 22 : COLS - 18) - sidebar, TRUE);
			oneline = nmalloc(length + 5);
			snprintf(oneline, length + 5, "\t\t  %s", ptr);
		}

		free(openfile->current->data);
		openfile->current->data = oneline;

		ptr += length;
		if (*ptr != '\n')
			ptr--;

		/* Create a new line, and then one more for each extra \n. */
		do {
			openfile->current->next = make_new_node(openfile->current);
			openfile->current = openfile->current->next;
			openfile->current->data = copy_of("");
		} while (*(++ptr) == '\n');
	}

	openfile->filebot = openfile->current;
	openfile->current = openfile->filetop;

	remove_magicline();
#ifdef ENABLE_COLOR
	find_and_prime_applicable_syntax();
#endif
	prepare_for_display();

	/* Move to the position in the file where we were before. */
	while (TRUE) {
		sum += strlen(openfile->current->data);
		if (sum > location)
			break;
		openfile->current = openfile->current->next;
	}

	openfile->edittop = openfile->current;
}

/* Assemble the full legacy help guide text, display it inside pico,
 * and allow scrolling and searching through it. */
static void show_legacy_help(int target_menu, bool return_to_table)
{
	int kbinput = ERR;
	functionptrtype function;
	int caller_menu = currmenu;
#ifdef ENABLE_LINENUMBERS
	int was_margin = margin;
#endif
	ssize_t was_tabsize = tabsize;
#ifndef PICO_TINY
	bool was_lighted = spotlighted;
#endif
#ifdef ENABLE_COLOR
	char *was_syntax = syntaxstr;
#endif
	char *saved_answer = (answer) ? copy_of(answer) : NULL;
	unsigned stash[sizeof(flags) / sizeof(flags[0])];
	linestruct *line;
	int length;

	memcpy(stash, flags, sizeof(flags));

	if (ISSET(NO_HELP) || ISSET(ZERO)) {
		UNSET(NO_HELP);
		UNSET(ZERO);
		window_init();
	} else
		blank_statusbar();

	UNSET(BACKWARDS_SEARCH);
	UNSET(CASE_SENSITIVE);
	UNSET(USE_REGEXP);
	UNSET(WHITESPACE_DISPLAY);

#ifdef ENABLE_LINENUMBERS
	editwincols = COLS - sidebar;
	margin = 0;
#endif
	tabsize = 8;
#ifndef PICO_TINY
	spotlighted = FALSE;
#endif
#ifdef ENABLE_COLOR
	syntaxstr = "picohelp";
#endif
	curs_set(0);

	/* Temporarily generate legacy guide for the target menu (typically MMAIN). */
	currmenu = target_menu;
	help_init();

	inhelp = TRUE;
	location = 0;
	didfind = 0;

	bottombars(MHELP);

	length = break_line(help_text, HIGHEST_POSITIVE, TRUE);
	title = measured_copy(help_text, length);
	titlebar(title);

	start_of_body = help_text + length;
	while (*start_of_body == '\n')
		start_of_body++;

	wrap_help_text_into_buffer();
	edit_refresh();

	while (TRUE) {
		lastmessage = VACUUM;
		focusing = TRUE;

		kbinput = get_kbinput(midwin, didfind == 1 || ISSET(SHOW_CURSOR));
		didfind = 0;

#ifndef PICO_TINY
		spotlighted = FALSE;
#endif
		function = interpret(kbinput);

		if (ISSET(SHOW_CURSOR) && (function == do_left || function == do_right ||
									function == do_up || function == do_down)) {
			function();
		} else if (function == do_up || function == do_scroll_up) {
			do_scroll_up();
		} else if (function == do_down || function == do_scroll_down) {
			if (openfile->edittop->lineno + editwinrows - 1 < openfile->filebot->lineno)
				do_scroll_down();
		} else if (function == do_page_up || function == do_page_down ||
					function == to_first_line || function == to_last_line) {
			function();
		} else if (function == do_search_backward || function == do_search_forward ||
					function == do_findprevious || function == do_findnext) {
			function();
			bottombars(MHELP);
		} else if (kbinput == '/') {
			do_search_forward();
			bottombars(MHELP);
#ifdef ENABLE_PICORC
		} else if (function == (functionptrtype)implant) {
			implant(first_sc_for(MHELP, function)->expansion);
#endif
#ifdef ENABLE_MOUSE
		} else if (kbinput == KEY_MOUSE) {
			int dummy_row, dummy_col;
			get_mouseinput(&dummy_row, &dummy_col);
#endif
#ifndef PICO_TINY
		} else if (kbinput == START_OF_PASTE) {
			while (get_kbinput(midwin, BLIND) != END_OF_PASTE)
				;
			statusline(AHEM, _("Paste is ignored"));
		} else if (kbinput == THE_WINDOW_RESIZED) {
			;
#endif
		} else if (function == full_refresh) {
			full_refresh();
		} else if (function == do_exit || kbinput == COMMAND_KEY ||
					kbinput == 'q' || kbinput == 'Q') {
			break;
		} else
			unbound_key(kbinput);

		edit_refresh();

		location = 0;
		line = openfile->filetop;
		while (line != openfile->edittop) {
			location += strlen(line->data);
			line = line->next;
		}
	}

	close_buffer();

	memcpy(flags, stash, sizeof(flags));

#ifdef ENABLE_LINENUMBERS
	margin = was_margin;
	editwincols = COLS - margin - sidebar;
#endif
	tabsize = was_tabsize;
#ifndef PICO_TINY
	spotlighted = was_lighted;
#endif
#ifdef ENABLE_COLOR
	syntaxstr = was_syntax;
	have_palette = FALSE;
#endif

	free(title);
	title = NULL;
	free(answer);
	answer = saved_answer;
	free(help_text);
	help_text = NULL;
	inhelp = FALSE;

	curs_set(0);

	if (ISSET(NO_HELP) || ISSET(ZERO))
		window_init();
	else
		blank_statusbar();

	bottombars(caller_menu);

	if (!return_to_table) {
#ifdef ENABLE_BROWSER
		if (caller_menu & (MBROWSER|MGOTODIR|MWHEREISFILE))
			browser_refresh();
		else
#endif
		{
			titlebar(NULL);
			edit_refresh();
		}
	}
}

typedef struct helprow {
	const char *shortcut;
	const char *name;
	const char *description;
	const char *keywords;
	void (*func)(void);
	int toggle;
	bool is_guide;
	bool restricted_forbidden;
} helprow;

/* Return TRUE when every whitespace-separated token in query matches at least one
 * searchable column/keyword of row (case-insensitive). */
static bool helprow_matches(const helprow *row, const char *query)
{
	char buf[128];
	char *p = buf;

	if (query == NULL || *query == '\0')
		return TRUE;

	snprintf(buf, sizeof(buf), "%s", query);

	while (*p) {
		while (*p && (*p == ' ' || *p == '\t'))
			p++;
		if (*p == '\0')
			break;

		char *tok = p;
		while (*p && *p != ' ' && *p != '\t')
			p++;
		if (*p)
			*p++ = '\0';

		if (mbstrcasestr(row->shortcut, tok) == NULL &&
					mbstrcasestr(_(row->name), tok) == NULL &&
					mbstrcasestr(_(row->description), tok) == NULL &&
					mbstrcasestr(row->keywords, tok) == NULL)
			return FALSE;
	}

	return TRUE;
}

/* Draw the searchable help command table into midwin. */
static void draw_help_table(const helprow *all_rows, const size_t *filtered,
				size_t matched, size_t total, size_t selected, size_t top_idx,
				const char *query, bool searching, int *cur_row, int *cur_col)
{
	int max_rows = (editwinrows > 0) ? editwinrows : LINES;
	int key_w = (COLS < 50) ? 13 : 17;
	int name_w = (COLS < 50) ? 8 : 10;
	int desc_start = 2 + key_w + 1 + name_w + 1;
	int desc_w = (COLS > desc_start + 1) ? (COLS - desc_start - 1) : 0;

	werase(midwin);

	/* Row 0: Title bar & quick actions (accent foreground only, no fill). */
	wmove(midwin, 0, 0);
	wattron(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
	waddnstr(midwin, " pico Help", actual_x(" pico Help", COLS - 1));
	wattroff(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);

	if (COLS > 36) {
		const char *items[][2] = {
			{ "g", " Legacy Guide (pico)" },
			{ "/", " Search" },
			{ "Enter", " Run" },
			{ "Esc/q", " Close" },
		};
		int x = 11;

		waddstr(midwin, "  ");
		x += 2;
		for (size_t i = 0; i < 4; i++) {
			int klen = (int)strlen(items[i][0]) + 2;
			int tlen = (int)strlen(items[i][1]);
			if (x + klen + tlen + 2 >= COLS)
				break;
			wattron(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
			wprintw(midwin, "[%s]", items[i][0]);
			wattroff(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
			waddstr(midwin, items[i][1]);
			x += klen + tlen;
			if (i + 1 < 4 && x + 2 < COLS) {
				waddstr(midwin, "  ");
				x += 2;
			}
		}
	}

	/* Row 1: Search bar and match counter. */
	if (max_rows > 1) {
		char countbuf[32];
		snprintf(countbuf, sizeof(countbuf), "%zu/%zu", matched, total);
		int countlen = (int)strlen(countbuf);
		int limit = (COLS > countlen + 4) ? (COLS - countlen - 2) : COLS - 1;

		wmove(midwin, 1, 0);
		if (searching) {
			wattron(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
			waddstr(midwin, " / ");
			wattroff(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
			int avail = (limit > 3) ? (limit - 3) : 0;
			int qbytes = actual_x(query, avail);
			waddnstr(midwin, query, qbytes);
			*cur_row = 1;
			*cur_col = 3 + wideness(query, (size_t)qbytes);
			if (*cur_col >= COLS)
				*cur_col = COLS - 1;
		} else if (*query != '\0') {
			wattron(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
			waddstr(midwin, " Filter: ");
			wattroff(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
			int avail = (limit > 9) ? (limit - 9) : 0;
			int qbytes = actual_x(query, avail);
			waddnstr(midwin, query, qbytes);
			int used = 9 + wideness(query, (size_t)qbytes);
			if (used + 22 < limit)
				waddstr(midwin, "  (/ edit, Esc clear)");
			*cur_row = 1;
			*cur_col = 0;
		} else {
			const char *hint = _(" Press / to search (e.g. exit, save, line)  |  g for Legacy Guide");
			waddnstr(midwin, hint, actual_x(hint, limit));
			*cur_row = 1;
			*cur_col = 0;
		}

		if (COLS > countlen + 4) {
			wattron(midwin, interface_color_pair[ACCENT_COLOR]);
			mvwaddstr(midwin, 1, COLS - countlen - 1, countbuf);
			wattroff(midwin, interface_color_pair[ACCENT_COLOR]);
		}
	}

	/* Row 2: Column headers. */
	if (max_rows > 2) {
		wmove(midwin, 2, 0);
		wattron(midwin, A_BOLD);
		waddstr(midwin, "  ");
		wprintw(midwin, "%-*s %-*s ", key_w, _("Shortcut"), name_w, _("Command"));
		if (desc_w > 0)
			waddnstr(midwin, _("Description"), actual_x(_("Description"), desc_w));
		wattroff(midwin, A_BOLD);
	}

	/* Row 3: Horizontal separator. */
	if (max_rows > 3) {
		const char *rule = using_utf8 ? "\xE2\x94\x80" : "-";
		wmove(midwin, 3, 0);
		wattron(midwin, interface_color_pair[ACCENT_COLOR]);
		for (int c = 0; c < COLS; c++)
			waddstr(midwin, rule);
		wattroff(midwin, interface_color_pair[ACCENT_COLOR]);
	}

	/* Rows 4+: Table body. */
	if (max_rows > 4) {
		if (matched == 0) {
			const char *empty_msg = _("  No matching commands. Press Esc to clear filter or Backspace to edit.");
			mvwaddnstr(midwin, 4, 0, empty_msg, actual_x(empty_msg, COLS - 1));
		} else {
			int vis_rows = max_rows - 4;
			const char *cursor_sym = using_utf8 ? "\xE2\x96\xb8 " : "> ";

			for (int v = 0; v < vis_rows && (top_idx + (size_t)v) < matched; v++) {
				size_t pos = top_idx + (size_t)v;
				const helprow *item = &all_rows[filtered[pos]];
				bool active = (pos == selected);
				int r = 4 + v;

				wmove(midwin, r, 0);
				if (active) {
					wattron(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
					waddstr(midwin, cursor_sym);
				} else {
					waddstr(midwin, "  ");
					wattron(midwin, interface_color_pair[ACCENT_COLOR]);
				}

				int skbytes = actual_x(item->shortcut, key_w);
				waddnstr(midwin, item->shortcut, skbytes);
				for (int pad = wideness(item->shortcut, (size_t)skbytes); pad < key_w + 1; pad++)
					waddch(midwin, ' ');

				if (active)
					wattroff(midwin, interface_color_pair[ACCENT_COLOR] | A_BOLD);
				else
					wattroff(midwin, interface_color_pair[ACCENT_COLOR]);

				if (active)
					wattron(midwin, A_BOLD);

				const char *nm = _(item->name);
				int nmbytes = actual_x(nm, name_w);
				waddnstr(midwin, nm, nmbytes);
				for (int pad = wideness(nm, (size_t)nmbytes); pad < name_w + 1; pad++)
					waddch(midwin, ' ');

				if (desc_w > 0) {
					const char *desc = _(item->description);
					waddnstr(midwin, desc, actual_x(desc, desc_w));
				}

				if (active)
					wattroff(midwin, A_BOLD);
			}
		}
	}

	if (searching)
		wmove(midwin, *cur_row, *cur_col);

	wrefresh(midwin);
}

/* Open the new searchable Help command table UI. */
static void show_help_table(void)
{
	enum { MAX_HELP_ROWS = 128 };
	helprow rows[MAX_HELP_ROWS];
	char esc_keys[MAX_HELP_ROWS][16];
	size_t total = 0;

	/* First item near the start of the table: open the legacy guide in pico. */
	rows[total++] = (helprow){
		"g", N_("Guide"),
		N_("Open legacy help guide (full manual & all keyboard shortcuts) in pico"),
		"guide legacy help manual doc full shortcuts keyboard remaining pico",
		NULL, 0, TRUE, FALSE
	};

	/* Core shortcuts (kept concise; remaining editing/nav shortcuts live in Legacy Guide). */
	rows[total++] = (helprow){
		"Ctrl+X / Esc q", N_("Quit"),
		N_("Quit pico or close the current buffer"),
		"quit exit close leave bye end terminate abort ctrl-x q",
		do_exit, 0, FALSE, FALSE
	};
	rows[total++] = (helprow){
		"Ctrl+O / Esc w", N_("Write"),
		N_("Write out buffer to file (Save As / prompt)"),
		"write writeout save saveas export file disk ctrl-o w",
		do_writeout, 0, FALSE, FALSE
	};
#ifndef PICO_TINY
	rows[total++] = (helprow){
		"Ctrl+C / Esc c", N_("Copy"),
		N_("Copy line or marked selection to system clipboard"),
		"copy yank clipboard duplicate clone selection ctrl-c c",
		copy_text, 0, FALSE, FALSE
	};
#endif
	rows[total++] = (helprow){
		"Ctrl+V / Esc v", N_("Paste"),
		N_("Paste text from system clipboard"),
		"paste insert yank clipboard put ctrl-v v",
		paste_text, 0, FALSE, FALSE
	};
#ifndef PICO_TINY
	rows[total++] = (helprow){
		"Ctrl+Z / Esc u", N_("Undo"),
		N_("Undo the last editing change"),
		"undo revert back cancel edit history ctrl-z u",
		do_undo, 0, FALSE, FALSE
	};
	rows[total++] = (helprow){
		"Ctrl+Y / Esc y", N_("Redo"),
		N_("Redo the last undone editing change"),
		"redo repeat forward history ctrl-y y",
		do_redo, 0, FALSE, FALSE
	};
#endif
	rows[total++] = (helprow){
		"Ctrl+G / Esc ?", N_("Help"),
		N_("Open this searchable command help table"),
		"help commands manual search reference docs ctrl-g",
		do_help, 0, FALSE, FALSE
	};
	rows[total++] = (helprow){
		"Esc", N_("Command"),
		N_("Open bottom command bar (Esc + key, or 1-4 for sub-pages)"),
		"escape command menu prompt bar arrow page",
		do_command_menu, 0, FALSE, FALSE
	};

	/* Populate all remaining Escape commands from the unified command table. */
	size_t cmd_count = 0;
	const cmdentry *cmds = get_command_table(&cmd_count);
	for (size_t i = 0; i < cmd_count && total < MAX_HELP_ROWS; i++) {
		if (cmds[i].page == 0 && strchr("?qwcvuy", cmds[i].key) != NULL)
			continue;

		if (cmds[i].page == 0)
			snprintf(esc_keys[total], sizeof(esc_keys[total]), "Esc %c", cmds[i].key);
		else
			snprintf(esc_keys[total], sizeof(esc_keys[total]), "Esc %d %c", cmds[i].page, cmds[i].key);

		rows[total] = (helprow){
			esc_keys[total],
			cmds[i].short_label,
			cmds[i].description,
			cmds[i].keywords,
			cmds[i].func,
			cmds[i].toggle,
			FALSE,
			cmds[i].restricted_forbidden
		};
		total++;
	}

	size_t *filtered = nmalloc(total * sizeof(size_t));
	char query[128] = "";
	size_t qlen = 0;
	size_t matched = 0;
	size_t selected = 0;
	size_t top_idx = 0;
	bool searching = FALSE;
	int oldmenu = currmenu;
	helprow pending = {0};
	bool have_pending = FALSE;

	lastmessage = VACUUM;
	if (ISSET(ZERO) || LINES == 1)
		blank_statusbar();

	currmenu = MHELP;

	while (TRUE) {
		matched = 0;
		for (size_t i = 0; i < total; i++)
			if (helprow_matches(&rows[i], query))
				filtered[matched++] = i;

		if (matched == 0) {
			selected = 0;
			top_idx = 0;
		} else {
			if (selected >= matched)
				selected = matched - 1;
			size_t vis_rows = (editwinrows > 4) ? (size_t)(editwinrows - 4) : 1;
			if (selected < top_idx)
				top_idx = selected;
			else if (selected >= top_idx + vis_rows)
				top_idx = selected - vis_rows + 1;
		}

		int cur_row = 1, cur_col = 0;
		draw_help_table(rows, filtered, matched, total, selected, top_idx,
					query, searching, &cur_row, &cur_col);

		int kbinput = get_kbinput(midwin, searching ? VISIBLE : BLIND);

#ifndef PICO_TINY
		if (kbinput == THE_WINDOW_RESIZED)
			continue;
		if (kbinput == START_OF_PASTE) {
			while (get_kbinput(midwin, BLIND) != END_OF_PASTE)
				;
			continue;
		}
#endif

		/* Ctrl+X or Ctrl+C closes the help table from either browse or search mode. */
		if (kbinput == 0x18 || kbinput == 0x03)
			break;

		if (searching) {
			if (kbinput == COMMAND_KEY) {
				if (qlen > 0) {
					qlen = 0;
					query[0] = '\0';
					selected = 0;
					top_idx = 0;
				}
				searching = FALSE;
			} else if (kbinput == '\r' || kbinput == '\n' || kbinput == KEY_ENTER) {
				searching = FALSE;
			} else if (kbinput == KEY_BACKSPACE || kbinput == '\b' || kbinput == DEL_CODE) {
				if (qlen > 0) {
					qlen--;
					while (qlen > 0 && (query[qlen] & 0xC0) == 0x80)
						qlen--;
					query[qlen] = '\0';
					selected = 0;
					top_idx = 0;
				}
			} else if (kbinput == 0x15) {  /* Ctrl+U clears filter text. */
				qlen = 0;
				query[0] = '\0';
				selected = 0;
				top_idx = 0;
			} else if (kbinput == KEY_UP) {
				if (selected > 0)
					selected--;
			} else if (kbinput == KEY_DOWN) {
				if (selected + 1 < matched)
					selected++;
			} else if (!meta_key && 0x20 <= kbinput && kbinput <= 0x7E) {
				if (qlen + 1 < sizeof(query)) {
					query[qlen++] = (char)kbinput;
					query[qlen] = '\0';
					selected = 0;
					top_idx = 0;
				}
			}
			continue;
		}

		if (kbinput == '/' || kbinput == 0x06) {
			searching = TRUE;
		} else if (kbinput == 'g' || kbinput == 'G') {
			show_legacy_help(oldmenu, TRUE);
			currmenu = MHELP;
		} else if (kbinput == COMMAND_KEY) {
			if (qlen > 0) {
				qlen = 0;
				query[0] = '\0';
				selected = 0;
				top_idx = 0;
			} else
				break;
		} else if (kbinput == 'q' || kbinput == 'Q') {
			break;
		} else if (kbinput == KEY_UP || kbinput == 'k') {
			if (selected > 0)
				selected--;
		} else if (kbinput == KEY_DOWN || kbinput == 'j') {
			if (selected + 1 < matched)
				selected++;
		} else if (kbinput == KEY_PPAGE) {
			size_t step = (editwinrows > 5) ? (size_t)(editwinrows - 5) : 1;
			selected = (selected > step) ? (selected - step) : 0;
		} else if (kbinput == KEY_NPAGE) {
			size_t step = (editwinrows > 5) ? (size_t)(editwinrows - 5) : 1;
			if (matched > 0)
				selected = (selected + step < matched) ? (selected + step) : (matched - 1);
		} else if (kbinput == KEY_HOME) {
			selected = 0;
		} else if (kbinput == KEY_END) {
			if (matched > 0)
				selected = matched - 1;
		} else if ((kbinput == '\r' || kbinput == '\n' || kbinput == KEY_ENTER) && matched > 0) {
			const helprow *chosen = &rows[filtered[selected]];
			if (chosen->is_guide) {
				show_legacy_help(oldmenu, TRUE);
				currmenu = MHELP;
			} else if (chosen->func != do_help) {
				pending = *chosen;
				have_pending = TRUE;
				break;
			}
		}
	}

	free(filtered);
	curs_set(0);

	currmenu = oldmenu;
	bottombars(oldmenu);

#ifdef ENABLE_BROWSER
	if (oldmenu & (MBROWSER|MGOTODIR|MWHEREISFILE))
		browser_refresh();
	else
#endif
	{
		titlebar(NULL);
		edit_refresh();
		if (ISSET(ZERO) || LINES == 1) {
			wredrawln(midwin, editwinrows - 1, 1);
			wnoutrefresh(midwin);
		}
	}

	if (have_pending) {
		if (ISSET(RESTRICTED) && pending.restricted_forbidden) {
			statusline(AHEM, _("Command disabled in restricted mode"));
			return;
		}
#ifndef PICO_TINY
		if (pending.toggle != 0) {
			toggle_this(pending.toggle);
			if (pending.toggle == CUT_FROM_CURSOR)
				keep_cutbuffer = FALSE;
			return;
		}
#endif
		if (pending.func != NULL) {
			if (ISSET(VIEW_MODE) && changes_something(pending.func)) {
				print_view_warning();
				return;
			}
			pending.func();
		}
	}
}

#endif /* ENABLE_HELP */

/* Start the help viewer, or indicate that there is no help. */
void do_help(void)
{
#ifdef ENABLE_HELP
	if (currmenu == MMAIN)
		show_help_table();
	else
		show_legacy_help(currmenu, FALSE);
#else
	if (currmenu & (MMAIN|MBROWSER))
		statusbar(_("^F = Ctrl+F    M-F = Alt+F"));
	else
		beep();
#endif
}
