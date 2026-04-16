#include <iostream>
#include <X11/Xlib.h>
#include <unistd.h>

#include "souris.h"

using namespace std;

#define WINDOW_TITLE  "Probleme des souris"
#define WINDOW_WIDTH  721
#define WINDOW_HEIGHT 401
#define FRAME_RATE    60

// Point A
int x_a = 5;
int y_a = 5;

// Point B
int x_b = 10;
int y_b = 5;

// Point C
int x_c = 10;
int y_c = 10;

// Point D
int x_d = 5;
int y_d = 10;

XPoint points[] = {
      {100, 100},
      {500, 100},
      {500, 500},
      {100, 500},
      {100, 100}
    };
    
enum eColor{
    BLUE,
    PINK,
    GREEN,
    ORANGE,
    NB_COLORS
};

const char* colorname[NB_COLORS] = {"blue", "pink", "green", "orange"};

XColor color[NB_COLORS];
GC gc_color[NB_COLORS];


void drawCarre(Display *d, Window* w, int s){
    XDrawLines(d, *w, DefaultGC(d, s), points, 5, CoordModeOrigin);
};

int main(int argc, char* argv[]){
    std::cout << "test souris" << std::endl;

    // Cas simple 2 souris selon l'axe des abscisses de part et d'autre de l'origine
    Souris collectSouris[4] = {
        {+100., +100., "A"},
        {+500., +100., "B"},
        {+500., +500., "C"},
        {+100., +500., "D"},
    };

/*
    Souris A(+100., +100., "A");
    Souris B(+500., +100., "B");
    Souris C(+500., +500., "C");
    Souris D(+100., +500., "D");
*/

    //std::cout << A << std::endl;
    //std::cout << B << std::endl;

    Display *d;
    Window w;
    Window* ptr_w = &w;
    XEvent e;
    int s;

    // Connexion au serveur X
    d = XOpenDisplay(NULL);
    if (d == NULL) {
        exit(1);
    }

    s = DefaultScreen(d);

    // Création de la fenêtre
    w = XCreateSimpleWindow(d, RootWindow(d, s),
                            10, 10, 1000, 700, 1,
                            BlackPixel(d, s),
                            WhitePixel(d, s));


    Colormap cmap = DefaultColormap(d, s);
    XGCValues values;
    
    for(int i = 0 ; i < NB_COLORS ; ++i){
        XParseColor(d, cmap, colorname[i], &color[i]);
        XAllocColor(d, cmap, &color[i]);
        values.foreground = color[i].pixel;
        gc_color[i] = XCreateGC(d, w, GCForeground, &values);
    }

    //XSetForeground(dpy, gc, color.pixel); // Utilise cette couleur pour dessiner

    // Sélection des événements à écouter
    XSelectInput(d, w, ExposureMask | KeyPressMask);

    // Affichage de la fenêtre
    XMapWindow(d, w);

    bool mustClose = false;
    bool mustGoOn = true;
    while(!mustClose){
    // Boucle d'événements
                    
                    
//        while (!A.isSamePosition(B)) {
    
        while (!collectSouris[0].isSamePosition(collectSouris[1])) {

        //if(mustGoOn){
        for(int j = 0 ; j < 10 ; ++j){
            std::cout << "!!!!! j = " << j << " !!!!!" << std::endl;
            /*
            std::cout << "A : x = " << A.getX() << " y = " << A.getY() << std::endl;
            std::cout << "B : x = " << B.getX() << " y = " << B.getY() << std::endl;
            std::cout << "C : x = " << C.getX() << " y = " << C.getY() << std::endl;
            std::cout << "D : x = " << D.getX() << " y = " << D.getY() << std::endl;
            */
            
            //XClearWindow(d, w);
            drawCarre(d, ptr_w, s);
/*
            XFillArc(d, w, DefaultGC(d, s), A.getX(), A.getY(), 10, 10, 0, 360 * 64);
            XFillArc(d, w, DefaultGC(d, s), B.getX(), B.getY(), 10, 10, 0, 360 * 64);
            XFillArc(d, w, DefaultGC(d, s), C.getX(), C.getY(), 10, 10, 0, 360 * 64);
            XFillArc(d, w, DefaultGC(d, s), D.getX(), D.getY(), 10, 10, 0, 360 * 64);
*/
            for(int i = 0 ; i < 4 ; ++i){
                XDrawPoint(d, w, gc_color[i], collectSouris[i].getX(), collectSouris[i].getY());
//                XFillArc(d, w, gc_color[i], collectSouris[i].getX(), collectSouris[i].getY(), 10, 10, 0, 360 * 64);
            }

//            std::cout << A << std::endl;
            //A.purchase(B);
            //std::cout << B << std::endl;
            //B.purchase(C);
            //C.purchase(D);
            //D.purchase(A);   
            for(int i = 1 ; i < 4 ; ++i){
                //std::cout << i - 1 << "->" << i << std::endl;
                collectSouris[i-1].purchase(collectSouris[i]);
                if(i == 3){
                    collectSouris[3].purchase(collectSouris[0]);
                }
            }
            
            usleep(16000);
            //XFlush(d); 
            if (XPending(d)){
                XNextEvent(d, &e);
                if (e.type == KeyPress) {
                    mustClose = true;
                    break; // Quitter si une touche est pressée
                }
            }
        }
        }
        mustGoOn = false;
        //std::cout << "333333333333333333333333333333333333333333333333333333333" << std::endl;
                    
        if (XPending(d)){
            XNextEvent(d, &e);
            if (e.type == KeyPress) {
                mustClose = true;
                break; // Quitter si une touche est pressée
            }
        }

    }
    
    for(int i = 0 ; i < NB_COLORS ; ++i){
        XFreeGC(d, gc_color[i]);
    }
    // Fermeture
    // XDestroyWindow(d, w) est-il necessaire ?
    XCloseDisplay(d);
/*
    while(!A.isSamePosition(B)){
        std::cout << A << std::endl;
        A.purchase(B);
        std::cout << B << std::endl;
        B.purchase(A);
    }
*/
    std::cout << "Point de recontre atteint" << std::endl;

    return 0;
}
