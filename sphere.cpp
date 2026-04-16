#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // pour usleep
#include <math.h>

#define WIDTH  400
#define HEIGHT 300

int main() {
    Display *dpy;
    Window root, win;
    GC gc;
    XEvent ev;

    dpy = XOpenDisplay(NULL);
    if (!dpy) {
        fprintf(stderr, "Impossible d'ouvrir l'affichage X\n");
        exit(1);
    }

    int screen = DefaultScreen(dpy);
    root = RootWindow(dpy, screen);

    win = XCreateSimpleWindow(dpy, root, 100, 100, WIDTH, HEIGHT, 1,
                              BlackPixel(dpy, screen), WhitePixel(dpy, screen));
    XSelectInput(dpy, win, ExposureMask | KeyPressMask);
    XMapWindow(dpy, win);
    gc = XCreateGC(dpy, win, 0, NULL);

    // Attendez le premier événement Exposure pour dessiner
    XNextEvent(dpy, &ev);

    int r = 30;                    // Rayon du cercle
    int x = r, y = HEIGHT / 2 - r; // Position initiale (coin gauche)
    int dx = 3;                   // Vitesse (sens +)
    
    while (1) {
        // Efface la fenêtre
        XClearWindow(dpy, win);
        
        // Dessine le cercle
        XFillArc(dpy, win, gc, x, y, 2*r, 2*r, 0, 360*64);

        // Déplacement
        x += dx;
        if (x < 0 || x + 2*r > WIDTH)
            dx = -dx; // Inverse le sens

        // Rafraîchissement (~60 FPS)
        usleep(16000);

        // Gestion fermeture par appui touche
        if (XPending(dpy)) {
            XNextEvent(dpy, &ev);
            if (ev.type == KeyPress)
                break;
        }
    }

    XFreeGC(dpy, gc);
    XDestroyWindow(dpy, win);
    XCloseDisplay(dpy);
    return 0;
}