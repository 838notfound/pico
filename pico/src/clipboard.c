/**************************************************************************
 *   clipboard.c  --  This file is part of GNU pico.                      *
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

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#ifdef HAVE_LIBWAYLAND_CLIENT
#include <wayland-client.h>
#include "wlr-data-control-client-protocol.h"
#endif

#if defined(HAVE_DLFCN_H) && defined(HAVE_X11_XLIB_H)
#include <dlfcn.h>
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#define HAVE_NATIVE_X11 1
#endif

static const char b64_table[] =
	"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

/* Encode raw bytes into a newly allocated base64 string. */
static char *base64_encode(const char *data, size_t len)
{
	size_t out_len = ((len + 2) / 3) * 4;
	char *out = nmalloc(out_len + 1);
	size_t i = 0, j = 0;

	while (i < len) {
		unsigned int a = (unsigned char)data[i++];
		unsigned int b = (i < len) ? (unsigned char)data[i++] : 0;
		unsigned int c = (i < len) ? (unsigned char)data[i++] : 0;
		unsigned int triple = (a << 16) | (b << 8) | c;

		out[j++] = b64_table[(triple >> 18) & 0x3F];
		out[j++] = b64_table[(triple >> 12) & 0x3F];
		out[j++] = b64_table[(triple >> 6) & 0x3F];
		out[j++] = b64_table[triple & 0x3F];
	}
	if (len % 3 == 1) {
		out[out_len - 2] = '=';
		out[out_len - 1] = '=';
	} else if (len % 3 == 2) {
		out[out_len - 1] = '=';
	}
	out[out_len] = '\0';
	return out;
}

static int b64_val(unsigned char c)
{
	if ('A' <= c && c <= 'Z')
		return c - 'A';
	if ('a' <= c && c <= 'z')
		return c - 'a' + 26;
	if ('0' <= c && c <= '9')
		return c - '0' + 52;
	if (c == '+')
		return 62;
	if (c == '/')
		return 63;
	return -1;
}

/* Decode a base64 string into a newly allocated NUL-terminated buffer. */
static char *base64_decode(const char *in, size_t len, size_t *out_len)
{
	char *out = nmalloc((len / 4) * 3 + 4);
	size_t i = 0, j = 0;
	int vals[4];
	int count = 0;

	while (i < len) {
		unsigned char ch = (unsigned char)in[i++];
		if (ch == '=' || ch == '\r' || ch == '\n' || ch == ' ')
			continue;
		int v = b64_val(ch);
		if (v < 0)
			continue;
		vals[count++] = v;
		if (count == 4) {
			out[j++] = (char)((vals[0] << 2) | (vals[1] >> 4));
			out[j++] = (char)(((vals[1] & 0x0F) << 4) | (vals[2] >> 2));
			out[j++] = (char)(((vals[2] & 0x03) << 6) | vals[3]);
			count = 0;
		}
	}
	if (count == 2) {
		out[j++] = (char)((vals[0] << 2) | (vals[1] >> 4));
	} else if (count == 3) {
		out[j++] = (char)((vals[0] << 2) | (vals[1] >> 4));
		out[j++] = (char)(((vals[1] & 0x0F) << 4) | (vals[2] >> 2));
	}
	out[j] = '\0';
	if (out_len)
		*out_len = j;
	return out;
}

/* Serialize cutbuffer into a newly allocated UTF-8 string. */
static char *cutbuffer_to_string(size_t *out_len)
{
	size_t total = 0;

	for (linestruct *line = cutbuffer; line != NULL; line = line->next) {
		total += strlen(line->data);
		if (line->next != NULL)
			total += 1;
	}

	char *buf = nmalloc(total + 1);
	size_t pos = 0;

	for (linestruct *line = cutbuffer; line != NULL; line = line->next) {
		size_t len = strlen(line->data);
		if (len > 0) {
			memcpy(buf + pos, line->data, len);
			pos += len;
		}
		if (line->next != NULL)
			buf[pos++] = '\n';
	}
	buf[pos] = '\0';
	if (out_len)
		*out_len = pos;
	return buf;
}

/* Replace cutbuffer with lines parsed from a UTF-8 string. */
static void string_to_cutbuffer(const char *text, size_t len)
{
	free_lines(cutbuffer);
	cutbuffer = NULL;
	cutbottom = NULL;

	if (text == NULL || len == 0)
		return;

	linestruct *first = NULL;
	linestruct *prev = NULL;
	size_t start = 0;

	for (size_t i = 0; i <= len; i++) {
		if (i == len || text[i] == '\n') {
			size_t line_len = i - start;

			if (line_len > 0 && text[start + line_len - 1] == '\r')
				line_len--;

			linestruct *node = make_new_node(prev);
			node->data = nmalloc(line_len + 1);
			for (size_t k = 0; k < line_len; k++)
				node->data[k] = (text[start + k] == '\0') ? ' ' : text[start + k];
			node->data[line_len] = '\0';

			if (prev)
				prev->next = node;
			else
				first = node;
			prev = node;
			start = i + 1;
		}
	}

	cutbuffer = first;
	cutbottom = prev;
	keep_cutbuffer = FALSE;
}

/* Write all bytes to fd safely, ignoring EINTR. */
static void write_all_fd(int fd, const char *data, size_t len)
{
	size_t written = 0;

	while (written < len) {
		ssize_t n = write(fd, data + written, len - written);
		if (n < 0) {
			if (errno == EINTR || errno == EAGAIN)
				continue;
			break;
		}
		written += (size_t)n;
	}
}

/* Read up to 16 MiB from fd with a per-chunk timeout. */
static bool read_all_fd(int fd, char **out_data, size_t *out_len, int timeout_ms)
{
	size_t cap = 4096;
	size_t len = 0;
	char *buf = nmalloc(cap);
	struct pollfd pfd = { .fd = fd, .events = POLLIN };

	while (TRUE) {
		int pr = poll(&pfd, 1, timeout_ms);
		if (pr < 0) {
			if (errno == EINTR)
				continue;
			break;
		}
		if (pr == 0)
			break;

		if (len + 1024 >= cap) {
			if (cap >= 16 * 1024 * 1024)
				break;
			cap *= 2;
			buf = nrealloc(buf, cap);
		}
		ssize_t n = read(fd, buf + len, cap - len - 1);
		if (n < 0) {
			if (errno == EINTR)
				continue;
			break;
		}
		if (n == 0)
			break;
		len += (size_t)n;
	}
	buf[len] = '\0';
	*out_data = buf;
	*out_len = len;
	return TRUE;
}

/* Redirect stdio to /dev/null in a background clipboard helper process. */
static void detach_helper_stdio(void)
{
	setsid();
	int devnull = open("/dev/null", O_RDWR);
	if (devnull >= 0) {
		dup2(devnull, STDIN_FILENO);
		dup2(devnull, STDOUT_FILENO);
		dup2(devnull, STDERR_FILENO);
		if (devnull > STDERR_FILENO)
			close(devnull);
	}
	signal(SIGPIPE, SIG_IGN);
}

#ifdef HAVE_LIBWAYLAND_CLIENT

struct wl_clip_state {
	struct wl_seat *seat;
	struct zwlr_data_control_manager_v1 *manager;
	struct zwlr_data_control_device_v1 *device;
	struct zwlr_data_control_offer_v1 *pending_offer;
	char *pending_mime;
	int pending_prio;
	struct zwlr_data_control_offer_v1 *selection_offer;
	char *selection_mime;
};

static int mime_priority(const char *mime)
{
	if (strcmp(mime, "text/plain;charset=utf-8") == 0)
		return 4;
	if (strcmp(mime, "UTF8_STRING") == 0)
		return 3;
	if (strcmp(mime, "text/plain") == 0)
		return 2;
	if (strcmp(mime, "STRING") == 0)
		return 1;
	return 0;
}

static void wl_registry_global(void *data, struct wl_registry *registry,
		uint32_t name, const char *interface, uint32_t version)
{
	struct wl_clip_state *st = data;

	if (strcmp(interface, "wl_seat") == 0 && st->seat == NULL) {
		st->seat = wl_registry_bind(registry, name, &wl_seat_interface, 1);
	} else if (strcmp(interface, zwlr_data_control_manager_v1_interface.name) == 0 &&
				st->manager == NULL) {
		uint32_t v = version < 2 ? version : 2;
		st->manager = wl_registry_bind(registry, name,
				&zwlr_data_control_manager_v1_interface, v);
	}
}

static void wl_registry_global_remove(void *data, struct wl_registry *registry, uint32_t name)
{
	(void)data;
	(void)registry;
	(void)name;
}

static const struct wl_registry_listener registry_listener = {
	.global = wl_registry_global,
	.global_remove = wl_registry_global_remove,
};

static void offer_handle_offer(void *data, struct zwlr_data_control_offer_v1 *offer,
		const char *mime_type)
{
	struct wl_clip_state *st = data;

	if (offer != st->pending_offer)
		return;

	int prio = mime_priority(mime_type);
	if (prio > st->pending_prio) {
		free(st->pending_mime);
		st->pending_mime = copy_of(mime_type);
		st->pending_prio = prio;
	}
}

static const struct zwlr_data_control_offer_v1_listener offer_listener = {
	.offer = offer_handle_offer,
};

static void device_handle_data_offer(void *data, struct zwlr_data_control_device_v1 *device,
		struct zwlr_data_control_offer_v1 *id)
{
	struct wl_clip_state *st = data;
	(void)device;

	if (st->pending_offer && st->pending_offer != st->selection_offer)
		zwlr_data_control_offer_v1_destroy(st->pending_offer);
	free(st->pending_mime);

	st->pending_offer = id;
	st->pending_mime = NULL;
	st->pending_prio = 0;

	if (id)
		zwlr_data_control_offer_v1_add_listener(id, &offer_listener, st);
}

static void device_handle_selection(void *data, struct zwlr_data_control_device_v1 *device,
		struct zwlr_data_control_offer_v1 *id)
{
	struct wl_clip_state *st = data;
	(void)device;

	if (st->selection_offer && st->selection_offer != id)
		zwlr_data_control_offer_v1_destroy(st->selection_offer);
	free(st->selection_mime);
	st->selection_offer = NULL;
	st->selection_mime = NULL;

	if (id != NULL && id == st->pending_offer) {
		st->selection_offer = id;
		st->selection_mime = st->pending_mime;
		st->pending_offer = NULL;
		st->pending_mime = NULL;
		st->pending_prio = 0;
	} else if (id != NULL) {
		zwlr_data_control_offer_v1_destroy(id);
	}
}

static void device_handle_finished(void *data, struct zwlr_data_control_device_v1 *device)
{
	(void)data;
	(void)device;
}

static void device_handle_primary_selection(void *data, struct zwlr_data_control_device_v1 *device,
		struct zwlr_data_control_offer_v1 *id)
{
	struct wl_clip_state *st = data;
	(void)device;

	if (id != NULL && id == st->pending_offer) {
		st->pending_offer = NULL;
		free(st->pending_mime);
		st->pending_mime = NULL;
		st->pending_prio = 0;
	}
	if (id != NULL)
		zwlr_data_control_offer_v1_destroy(id);
}

static const struct zwlr_data_control_device_v1_listener device_listener = {
	.data_offer = device_handle_data_offer,
	.selection = device_handle_selection,
	.finished = device_handle_finished,
	.primary_selection = device_handle_primary_selection,
};

struct wl_source_ctx {
	const char *data;
	size_t len;
	bool cancelled;
};

static void source_handle_send(void *data, struct zwlr_data_control_source_v1 *source,
		const char *mime_type, int32_t fd)
{
	struct wl_source_ctx *ctx = data;
	(void)source;
	(void)mime_type;

	write_all_fd(fd, ctx->data, ctx->len);
	close(fd);
}

static void source_handle_cancelled(void *data, struct zwlr_data_control_source_v1 *source)
{
	struct wl_source_ctx *ctx = data;
	(void)source;

	ctx->cancelled = TRUE;
}

static const struct zwlr_data_control_source_v1_listener source_listener = {
	.send = source_handle_send,
	.cancelled = source_handle_cancelled,
};

/* Write clipboard via native Wayland wlr-data-control protocol. */
static bool wayland_native_write(const char *data, size_t len)
{
	int status_pipe[2];
	if (pipe(status_pipe) != 0)
		return FALSE;

	pid_t pid = fork();
	if (pid < 0) {
		close(status_pipe[0]);
		close(status_pipe[1]);
		return FALSE;
	}

	if (pid == 0) {
		close(status_pipe[0]);
		pid_t grand = fork();
		if (grand < 0) {
			char fail = '0';
			write_all_fd(status_pipe[1], &fail, 1);
			close(status_pipe[1]);
			_exit(1);
		}
		if (grand > 0) {
			close(status_pipe[1]);
			_exit(0);
		}

		detach_helper_stdio();

		struct wl_display *display = wl_display_connect(NULL);
		if (!display) {
			char fail = '0';
			write_all_fd(status_pipe[1], &fail, 1);
			close(status_pipe[1]);
			_exit(1);
		}

		struct wl_clip_state st = {0};
		struct wl_registry *registry = wl_display_get_registry(display);
		wl_registry_add_listener(registry, &registry_listener, &st);
		wl_display_roundtrip(display);

		if (!st.seat || !st.manager) {
			char fail = '0';
			write_all_fd(status_pipe[1], &fail, 1);
			close(status_pipe[1]);
			wl_registry_destroy(registry);
			wl_display_disconnect(display);
			_exit(1);
		}

		st.device = zwlr_data_control_manager_v1_get_data_device(st.manager, st.seat);
		struct zwlr_data_control_source_v1 *source =
				zwlr_data_control_manager_v1_create_data_source(st.manager);

		struct wl_source_ctx ctx = { .data = data, .len = len, .cancelled = FALSE };
		zwlr_data_control_source_v1_add_listener(source, &source_listener, &ctx);
		zwlr_data_control_source_v1_offer(source, "text/plain;charset=utf-8");
		zwlr_data_control_source_v1_offer(source, "text/plain");
		zwlr_data_control_source_v1_offer(source, "UTF8_STRING");
		zwlr_data_control_source_v1_offer(source, "STRING");

		zwlr_data_control_device_v1_set_selection(st.device, source);
		wl_display_roundtrip(display);

		char ok = '1';
		write_all_fd(status_pipe[1], &ok, 1);
		close(status_pipe[1]);

		while (!ctx.cancelled && wl_display_dispatch(display) != -1)
			;

		zwlr_data_control_source_v1_destroy(source);
		zwlr_data_control_device_v1_destroy(st.device);
		zwlr_data_control_manager_v1_destroy(st.manager);
		wl_seat_destroy(st.seat);
		wl_registry_destroy(registry);
		wl_display_disconnect(display);
		_exit(0);
	}

	close(status_pipe[1]);
	char status_byte = '0';
	ssize_t r;
	while ((r = read(status_pipe[0], &status_byte, 1)) < 0 && errno == EINTR)
		;
	close(status_pipe[0]);

	int wst = 0;
	while (waitpid(pid, &wst, 0) < 0 && errno == EINTR)
		;

	return r == 1 && status_byte == '1';
}

/* Read clipboard via native Wayland wlr-data-control protocol. */
static bool wayland_native_read(char **out_data, size_t *out_len)
{
	struct wl_display *display = wl_display_connect(NULL);
	if (!display)
		return FALSE;

	struct wl_clip_state st = {0};
	struct wl_registry *registry = wl_display_get_registry(display);
	wl_registry_add_listener(registry, &registry_listener, &st);
	wl_display_roundtrip(display);

	if (!st.seat || !st.manager) {
		if (st.manager)
			zwlr_data_control_manager_v1_destroy(st.manager);
		if (st.seat)
			wl_seat_destroy(st.seat);
		wl_registry_destroy(registry);
		wl_display_disconnect(display);
		return FALSE;
	}

	st.device = zwlr_data_control_manager_v1_get_data_device(st.manager, st.seat);
	zwlr_data_control_device_v1_add_listener(st.device, &device_listener, &st);
	wl_display_roundtrip(display);

	bool ok = FALSE;
	if (st.selection_offer && st.selection_mime) {
		int pfd[2];
		if (pipe(pfd) == 0) {
			zwlr_data_control_offer_v1_receive(st.selection_offer, st.selection_mime, pfd[1]);
			close(pfd[1]);
			wl_display_flush(display);
			ok = read_all_fd(pfd[0], out_data, out_len, 500);
			close(pfd[0]);
		}
	}

	if (st.pending_offer && st.pending_offer != st.selection_offer)
		zwlr_data_control_offer_v1_destroy(st.pending_offer);
	free(st.pending_mime);
	if (st.selection_offer)
		zwlr_data_control_offer_v1_destroy(st.selection_offer);
	free(st.selection_mime);
	zwlr_data_control_device_v1_destroy(st.device);
	zwlr_data_control_manager_v1_destroy(st.manager);
	wl_seat_destroy(st.seat);
	wl_registry_destroy(registry);
	wl_display_disconnect(display);

	return ok;
}

#endif /* HAVE_LIBWAYLAND_CLIENT */

#ifdef HAVE_NATIVE_X11

struct x11_syms {
	void *lib;
	Display *(*open_display)(const char *);
	int (*close_display)(Display *);
	Window (*default_root)(Display *);
	Window (*create_simple_window)(Display *, Window, int, int, unsigned int,
			unsigned int, unsigned int, unsigned long, unsigned long);
	int (*destroy_window)(Display *, Window);
	Atom (*intern_atom)(Display *, const char *, Bool);
	int (*set_selection_owner)(Display *, Atom, Window, Time);
	Window (*get_selection_owner)(Display *, Atom);
	int (*convert_selection)(Display *, Atom, Atom, Atom, Window, Time);
	int (*next_event)(Display *, XEvent *);
	int (*pending)(Display *);
	int (*get_window_property)(Display *, Window, Atom, long, long, Bool, Atom,
			Atom *, int *, unsigned long *, unsigned long *, unsigned char **);
	int (*change_property)(Display *, Window, Atom, Atom, int, int,
			const unsigned char *, int);
	int (*send_event)(Display *, Window, Bool, long, XEvent *);
	int (*free_ptr)(void *);
	int (*flush)(Display *);
	int (*connection_number)(Display *);
};

static bool load_x11_syms(struct x11_syms *x)
{
	memset(x, 0, sizeof(*x));
	x->lib = dlopen("libX11.so.6", RTLD_LAZY);
	if (!x->lib)
		return FALSE;

	x->open_display = dlsym(x->lib, "XOpenDisplay");
	x->close_display = dlsym(x->lib, "XCloseDisplay");
	x->default_root = dlsym(x->lib, "XDefaultRootWindow");
	x->create_simple_window = dlsym(x->lib, "XCreateSimpleWindow");
	x->destroy_window = dlsym(x->lib, "XDestroyWindow");
	x->intern_atom = dlsym(x->lib, "XInternAtom");
	x->set_selection_owner = dlsym(x->lib, "XSetSelectionOwner");
	x->get_selection_owner = dlsym(x->lib, "XGetSelectionOwner");
	x->convert_selection = dlsym(x->lib, "XConvertSelection");
	x->next_event = dlsym(x->lib, "XNextEvent");
	x->pending = dlsym(x->lib, "XPending");
	x->get_window_property = dlsym(x->lib, "XGetWindowProperty");
	x->change_property = dlsym(x->lib, "XChangeProperty");
	x->send_event = dlsym(x->lib, "XSendEvent");
	x->free_ptr = dlsym(x->lib, "XFree");
	x->flush = dlsym(x->lib, "XFlush");
	x->connection_number = dlsym(x->lib, "XConnectionNumber");

	if (!x->open_display || !x->close_display || !x->default_root ||
			!x->create_simple_window || !x->destroy_window || !x->intern_atom ||
			!x->set_selection_owner || !x->get_selection_owner ||
			!x->convert_selection || !x->next_event || !x->pending ||
			!x->get_window_property || !x->change_property ||
			!x->send_event || !x->free_ptr || !x->flush || !x->connection_number) {
		dlclose(x->lib);
		x->lib = NULL;
		return FALSE;
	}
	return TRUE;
}

static bool x11_native_write(const char *data, size_t len)
{
	int status_pipe[2];
	if (pipe(status_pipe) != 0)
		return FALSE;

	pid_t pid = fork();
	if (pid < 0) {
		close(status_pipe[0]);
		close(status_pipe[1]);
		return FALSE;
	}

	if (pid == 0) {
		close(status_pipe[0]);
		pid_t grand = fork();
		if (grand < 0) {
			char fail = '0';
			write_all_fd(status_pipe[1], &fail, 1);
			close(status_pipe[1]);
			_exit(1);
		}
		if (grand > 0) {
			close(status_pipe[1]);
			_exit(0);
		}

		detach_helper_stdio();

		struct x11_syms x;
		if (!load_x11_syms(&x)) {
			char fail = '0';
			write_all_fd(status_pipe[1], &fail, 1);
			close(status_pipe[1]);
			_exit(1);
		}

		Display *dpy = x.open_display(NULL);
		if (!dpy) {
			char fail = '0';
			write_all_fd(status_pipe[1], &fail, 1);
			close(status_pipe[1]);
			dlclose(x.lib);
			_exit(1);
		}

		Window root = x.default_root(dpy);
		Window win = x.create_simple_window(dpy, root, 0, 0, 1, 1, 0, 0, 0);
		Atom clipboard = x.intern_atom(dpy, "CLIPBOARD", False);
		Atom targets = x.intern_atom(dpy, "TARGETS", False);
		Atom utf8 = x.intern_atom(dpy, "UTF8_STRING", False);
		Atom text_atom = x.intern_atom(dpy, "TEXT", False);

		x.set_selection_owner(dpy, clipboard, win, CurrentTime);
		x.flush(dpy);
		if (x.get_selection_owner(dpy, clipboard) != win) {
			char fail = '0';
			write_all_fd(status_pipe[1], &fail, 1);
			close(status_pipe[1]);
			x.destroy_window(dpy, win);
			x.close_display(dpy);
			dlclose(x.lib);
			_exit(1);
		}

		char ok = '1';
		write_all_fd(status_pipe[1], &ok, 1);
		close(status_pipe[1]);

		XEvent ev;
		for (;;) {
			x.next_event(dpy, &ev);
			if (ev.type == SelectionClear)
				break;
			if (ev.type == SelectionRequest) {
				XSelectionRequestEvent *req = &ev.xselectionrequest;
				XEvent resp;
				memset(&resp, 0, sizeof(resp));
				resp.xselection.type = SelectionNotify;
				resp.xselection.display = req->display;
				resp.xselection.requestor = req->requestor;
				resp.xselection.selection = req->selection;
				resp.xselection.target = req->target;
				resp.xselection.time = req->time;
				resp.xselection.property = None;

				Atom prop = req->property != None ? req->property : req->target;
				if (req->target == targets) {
					Atom offered[4] = { targets, utf8, text_atom, XA_STRING };
					x.change_property(dpy, req->requestor, prop, XA_ATOM, 32,
							PropModeReplace, (const unsigned char *)offered, 4);
					resp.xselection.property = prop;
				} else if (req->target == utf8 || req->target == text_atom ||
							req->target == XA_STRING) {
					x.change_property(dpy, req->requestor, prop, req->target, 8,
							PropModeReplace, (const unsigned char *)data, (int)len);
					resp.xselection.property = prop;
				}
				x.send_event(dpy, req->requestor, False, 0, &resp);
				x.flush(dpy);
			}
		}

		x.destroy_window(dpy, win);
		x.close_display(dpy);
		dlclose(x.lib);
		_exit(0);
	}

	close(status_pipe[1]);
	char status_byte = '0';
	ssize_t r;
	while ((r = read(status_pipe[0], &status_byte, 1)) < 0 && errno == EINTR)
		;
	close(status_pipe[0]);

	int wst = 0;
	while (waitpid(pid, &wst, 0) < 0 && errno == EINTR)
		;

	return r == 1 && status_byte == '1';
}

static bool x11_native_read(char **out_data, size_t *out_len)
{
	struct x11_syms x;
	if (!load_x11_syms(&x))
		return FALSE;

	Display *dpy = x.open_display(NULL);
	if (!dpy) {
		dlclose(x.lib);
		return FALSE;
	}

	Atom clipboard = x.intern_atom(dpy, "CLIPBOARD", False);
	if (x.get_selection_owner(dpy, clipboard) == None) {
		x.close_display(dpy);
		dlclose(x.lib);
		return FALSE;
	}

	Window root = x.default_root(dpy);
	Window win = x.create_simple_window(dpy, root, 0, 0, 1, 1, 0, 0, 0);
	Atom utf8 = x.intern_atom(dpy, "UTF8_STRING", False);
	Atom incr = x.intern_atom(dpy, "INCR", False);
	Atom prop = x.intern_atom(dpy, "PICO_CLIP", False);
	Atom try_targets[2] = { utf8, XA_STRING };
	bool ok = FALSE;

	for (int t = 0; t < 2 && !ok; t++) {
		x.convert_selection(dpy, clipboard, try_targets[t], prop, win, CurrentTime);
		x.flush(dpy);

		int xfd = x.connection_number(dpy);
		bool got_notify = FALSE;
		XEvent ev;

		for (int attempt = 0; attempt < 25 && !got_notify; attempt++) {
			while (x.pending(dpy) > 0) {
				x.next_event(dpy, &ev);
				if (ev.type == SelectionNotify) {
					got_notify = TRUE;
					break;
				}
			}
			if (!got_notify) {
				struct pollfd pfd = { .fd = xfd, .events = POLLIN };
				if (poll(&pfd, 1, 20) <= 0)
					continue;
			}
		}

		if (got_notify && ev.xselection.property != None) {
			Atom actual_type = None;
			int actual_format = 0;
			unsigned long nitems = 0, bytes_after = 0;
			unsigned char *prop_data = NULL;

			if (x.get_window_property(dpy, win, prop, 0, 4 * 1024 * 1024, True,
					AnyPropertyType, &actual_type, &actual_format,
					&nitems, &bytes_after, &prop_data) == Success && prop_data) {
				if (actual_type != incr && actual_format == 8) {
					*out_data = nmalloc(nitems + 1);
					if (nitems > 0)
						memcpy(*out_data, prop_data, nitems);
					(*out_data)[nitems] = '\0';
					*out_len = nitems;
					ok = TRUE;
				}
				x.free_ptr(prop_data);
			}
		}
	}

	x.destroy_window(dpy, win);
	x.close_display(dpy);
	dlclose(x.lib);
	return ok;
}

#endif /* HAVE_NATIVE_X11 */

/* Run an external command with text piped to its stdin. Returns TRUE on exit 0. */
static bool run_clipboard_write(char *const argv[], const char *data, size_t len)
{
	int pipefd[2];
	if (pipe(pipefd) != 0)
		return FALSE;

	pid_t pid = fork();
	if (pid < 0) {
		close(pipefd[0]);
		close(pipefd[1]);
		return FALSE;
	}

	if (pid == 0) {
		close(pipefd[1]);
		dup2(pipefd[0], STDIN_FILENO);
		close(pipefd[0]);

		int devnull = open("/dev/null", O_RDWR);
		if (devnull >= 0) {
			dup2(devnull, STDOUT_FILENO);
			dup2(devnull, STDERR_FILENO);
			if (devnull > STDERR_FILENO)
				close(devnull);
		}
		execvp(argv[0], argv);
		_exit(127);
	}

	close(pipefd[0]);
	void (*old_sigpipe)(int) = signal(SIGPIPE, SIG_IGN);
	write_all_fd(pipefd[1], data, len);
	close(pipefd[1]);
	signal(SIGPIPE, old_sigpipe);

	int status = 0;
	while (waitpid(pid, &status, 0) < 0 && errno == EINTR)
		;

	return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

/* Run an external command and capture its stdout. Returns TRUE on exit 0. */
static bool run_clipboard_read(char *const argv[], char **out_data, size_t *out_len)
{
	int pipefd[2];
	if (pipe(pipefd) != 0)
		return FALSE;

	pid_t pid = fork();
	if (pid < 0) {
		close(pipefd[0]);
		close(pipefd[1]);
		return FALSE;
	}

	if (pid == 0) {
		close(pipefd[0]);
		dup2(pipefd[1], STDOUT_FILENO);
		close(pipefd[1]);

		int devnull = open("/dev/null", O_RDWR);
		if (devnull >= 0) {
			dup2(devnull, STDIN_FILENO);
			dup2(devnull, STDERR_FILENO);
			if (devnull > STDERR_FILENO)
				close(devnull);
		}
		execvp(argv[0], argv);
		_exit(127);
	}

	close(pipefd[1]);
	read_all_fd(pipefd[0], out_data, out_len, 1000);
	close(pipefd[0]);

	int status = 0;
	while (waitpid(pid, &status, 0) < 0 && errno == EINTR)
		;

	if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
		return TRUE;

	free(*out_data);
	*out_data = NULL;
	*out_len = 0;
	return FALSE;
}

/* Write text to the system clipboard using OSC 52 escape sequence. */
static void osc52_write(const char *data, size_t len)
{
	if (!isatty(STDOUT_FILENO))
		return;
	if (len > 75000)
		len = 75000;
	char *b64 = base64_encode(data, len);
	fprintf(stdout, "\033]52;c;%s\007", b64);
	fflush(stdout);
	free(b64);
}

/* Query the system clipboard via OSC 52 with a short timeout. */
static bool osc52_read(char **out_data, size_t *out_len)
{
	if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO))
		return FALSE;

	const char query[] = "\033]52;c;?\007";
	if (write(STDOUT_FILENO, query, sizeof(query) - 1) < 0)
		return FALSE;

	struct pollfd pfd = { .fd = STDIN_FILENO, .events = POLLIN };
	if (poll(&pfd, 1, 50) <= 0 || !(pfd.revents & POLLIN))
		return FALSE;

	char header[8];
	size_t hlen = 0;
	while (hlen < 7) {
		ssize_t n = read(STDIN_FILENO, header + hlen, 7 - hlen);
		if (n <= 0)
			break;
		hlen += (size_t)n;
		if (poll(&pfd, 1, 15) <= 0)
			break;
	}
	header[hlen] = '\0';

	if (hlen < 7 || memcmp(header, "\033]52;c;", 7) != 0)
		return FALSE;

	size_t cap = 4096;
	size_t len = 0;
	char *b64 = nmalloc(cap);
	bool done = FALSE;

	while (!done) {
		char ch;
		ssize_t n = read(STDIN_FILENO, &ch, 1);
		if (n < 0) {
			if (errno == EINTR)
				continue;
			break;
		}
		if (n == 0) {
			if (poll(&pfd, 1, 20) <= 0)
				break;
			continue;
		}
		if (ch == '\007') {
			done = TRUE;
			break;
		}
		if (ch == '\033') {
			char next = 0;
			if (poll(&pfd, 1, 10) > 0 && read(STDIN_FILENO, &next, 1) == 1 && next == '\\')
				done = TRUE;
			break;
		}
		if (len + 2 >= cap) {
			if (cap >= 16 * 1024 * 1024)
				break;
			cap *= 2;
			b64 = nrealloc(b64, cap);
		}
		b64[len++] = ch;
	}

	if (!done) {
		free(b64);
		return FALSE;
	}

	*out_data = base64_decode(b64, len, out_len);
	free(b64);
	return TRUE;
}

/* Push the current cutbuffer contents to the system clipboard. */
void sync_to_clipboard(void)
{
	if (cutbuffer == NULL)
		return;

	size_t len = 0;
	char *text = cutbuffer_to_string(&len);
	bool ok = FALSE;

	const char *wayland = getenv("WAYLAND_DISPLAY");
	const char *x11 = getenv("DISPLAY");

	if (wayland && *wayland) {
#ifdef HAVE_LIBWAYLAND_CLIENT
		ok = wayland_native_write(text, len);
#endif
		if (!ok) {
			char *const argv[] = {"wl-copy", NULL};
			ok = run_clipboard_write(argv, text, len);
		}
		if (!ok) {
			char *const argv_qdbus[] = {"qdbus6", "org.kde.klipper", "/klipper",
					"setClipboardContents", text, NULL};
			ok = run_clipboard_write(argv_qdbus, "", 0);
		}
	}
	if (!ok && x11 && *x11) {
#ifdef HAVE_NATIVE_X11
		ok = x11_native_write(text, len);
#endif
		if (!ok) {
			char *const argv_xclip[] = {"xclip", "-selection", "clipboard", "-in", NULL};
			ok = run_clipboard_write(argv_xclip, text, len);
		}
		if (!ok) {
			char *const argv_xsel[] = {"xsel", "--clipboard", "--input", NULL};
			ok = run_clipboard_write(argv_xsel, text, len);
		}
	}
	if (!ok)
		osc52_write(text, len);

	free(text);
}

/* Pull the system clipboard contents into cutbuffer if available. */
void sync_from_clipboard(void)
{
	char *text = NULL;
	size_t len = 0;
	bool ok = FALSE;

	const char *wayland = getenv("WAYLAND_DISPLAY");
	const char *x11 = getenv("DISPLAY");

	if (wayland && *wayland) {
#ifdef HAVE_LIBWAYLAND_CLIENT
		ok = wayland_native_read(&text, &len);
#endif
		if (!ok) {
			char *const argv[] = {"wl-paste", "--no-newline", NULL};
			ok = run_clipboard_read(argv, &text, &len);
		}
		if (!ok) {
			char *const argv_qdbus[] = {"qdbus6", "org.kde.klipper", "/klipper",
					"getClipboardContents", NULL};
			ok = run_clipboard_read(argv_qdbus, &text, &len);
			if (ok && len > 0 && text[len - 1] == '\n')
				text[--len] = '\0';
		}
	}
	if (!ok && x11 && *x11) {
#ifdef HAVE_NATIVE_X11
		ok = x11_native_read(&text, &len);
#endif
		if (!ok) {
			char *const argv_xclip[] = {"xclip", "-selection", "clipboard", "-out", NULL};
			ok = run_clipboard_read(argv_xclip, &text, &len);
		}
		if (!ok) {
			char *const argv_xsel[] = {"xsel", "--clipboard", "--output", NULL};
			ok = run_clipboard_read(argv_xsel, &text, &len);
		}
	}
	if (!ok)
		ok = osc52_read(&text, &len);

	if (ok) {
		string_to_cutbuffer(text, len);
		free(text);
	}
}
