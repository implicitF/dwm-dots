/* livewall VIDEO: plays a video as the wallpaper, behind all windows (mpv does the playing).
 * Only while the charger is plugged in; paused while the screen is off, locked or covered by a full screen window. */
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/Xutil.h>
#include <X11/extensions/dpms.h>
#include <X11/extensions/shape.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static volatile sig_atomic_t quit;
static void onquit(int s) { (void)s; quit = 1; }
static int onerror(Display *d, XErrorEvent *e) { (void)d; (void)e; return 0; }   /* windows may vanish while we look */

static int
plugged(void)
{
	FILE *f = fopen("/sys/class/power_supply/AC/online", "r");
	int c = f ? fgetc(f) : '1';
	if (f) fclose(f);
	return c != '0';
}

static int
hidden(Display *d, Window root, Window self, int w, int h)
{
	Window r, p, *k = NULL;
	unsigned int n = 0, i;
	int x, dummy, yes = 0;
	CARD16 level; BOOL on;

	if (DPMSQueryExtension(d, &x, &dummy) && DPMSInfo(d, &level, &on) && on && level != DPMSModeOn)
		return 1;
	if (!XQueryTree(d, root, &r, &p, &k, &n))
		return 0;
	for (i = 0; i < n && !yes; i++) {
		XWindowAttributes a;
		XClassHint c = {0};
		if (k[i] == self || !XGetWindowAttributes(d, k[i], &a) || a.map_state != IsViewable || a.class != InputOutput
		|| a.x > 0 || a.y > 0 || a.x + a.width < w || a.y + a.height < h || !XGetClassHint(d, k[i], &c))
			continue;
		yes = 1;   /* a real program's window over the whole screen: video, game, lock screen */
		XFree(c.res_name); XFree(c.res_class);
	}
	if (k) XFree(k);
	return yes;
}

static Window
makewin(Display *d, Window root, int w, int h)
{
	XSetWindowAttributes a = { .override_redirect = True, .background_pixel = BlackPixel(d, DefaultScreen(d)) };
	Window win = XCreateWindow(d, root, 0, 0, w, h, 0, CopyFromParent, InputOutput, CopyFromParent, CWOverrideRedirect | CWBackPixel, &a);
	Atom desk = XInternAtom(d, "_NET_WM_WINDOW_TYPE_DESKTOP", False);
	XClassHint c = { "livewall", "livewall" };

	XSetClassHint(d, win, &c);
	XChangeProperty(d, win, XInternAtom(d, "_NET_WM_WINDOW_TYPE", False), XA_ATOM, 32, PropModeReplace, (unsigned char *)&desk, 1);
	XShapeCombineRectangles(d, win, ShapeInput, 0, 0, NULL, 0, ShapeSet, Unsorted);   /* clicks go through */
	XLowerWindow(d, win);
	return win;
}

static pid_t
play(Window win, const char *file)
{
	char wid[32];
	pid_t me = getpid(), pid;

	snprintf(wid, sizeof wid, "--wid=%lu", win);
	if ((pid = fork()) == 0) {
		prctl(PR_SET_PDEATHSIG, SIGKILL);
		if (getppid() != me) _exit(1);
		execlp("mpv", "mpv", wid, "--no-config", "--no-audio", "--loop-file=inf", "--hwdec=vaapi", "--vo=gpu",
			"--gpu-context=x11egl", "--profile=fast", "--panscan=1", "--no-osc", "--osd-level=0", "--no-input-default-bindings",
			"--input-vo-keyboard=no", "--input-cursor=no", "--stop-screensaver=no", "--really-quiet", "--", file, (char *)NULL);
		_exit(127);
	}
	return pid;
}

static void
stop(pid_t *pid)
{
	if (*pid > 0) { kill(*pid, SIGTERM); kill(*pid, SIGCONT); waitpid(*pid, NULL, 0); }
	*pid = 0;
}

int
main(int argc, char **argv)
{
	struct sigaction sa = { .sa_handler = onquit };
	Display *d;
	Window root, win = None;
	pid_t pid = 0;
	int w = 0, h = 0, paused = 0, fails = 0;
	time_t began = 0;

	if (argc != 2 || access(argv[1], R_OK)) { fprintf(stderr, "use: livewall VIDEO\n"); return 2; }
	if (!(d = XOpenDisplay(NULL))) return 1;
	XSetErrorHandler(onerror);
	sigaction(SIGTERM, &sa, NULL); sigaction(SIGINT, &sa, NULL);
	root = DefaultRootWindow(d);
	while (!quit) {
		XWindowAttributes a;
		int hide, live = plugged();

		if (!XGetWindowAttributes(d, root, &a)) break;
		if (win != None && (!live || a.width != w || a.height != h)) {   /* unplugged, or another screen size */
			stop(&pid); XDestroyWindow(d, win); XSync(d, False); win = None; paused = 0;
		}
		if (live && win == None) {
			w = a.width; h = a.height; win = makewin(d, root, w, h); XSync(d, False);
		}
		if (live && pid == 0) {
			if (fails >= 4) break;
			pid = play(win, argv[1]); began = time(NULL); paused = 0;
			sleep(1); XMapWindow(d, win); XLowerWindow(d, win); XSync(d, False);
		}
		if (pid > 0 && waitpid(pid, NULL, WNOHANG) == pid) {
			fails = time(NULL) - began > 60 ? 1 : fails + 1; pid = 0;
		}
		if (pid > 0 && (hide = hidden(d, root, win, w, h)) != paused) {
			kill(pid, hide ? SIGSTOP : SIGCONT); paused = hide;
		}
		sleep(live ? 1 : 3);
	}
	stop(&pid);
	XCloseDisplay(d);
	return fails >= 4;
}
