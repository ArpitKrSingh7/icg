#include <GL/glut.h>
#include <cmath>
#include <algorithm>
using namespace std;

void line(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0), dy = abs(y1 - y0), sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    bool steep = dy > dx;
    if (steep) { swap(x0, y0); swap(x1, y1); swap(dx, dy); swap(sx, sy); }
    int d = 2 * dy - dx, y = y0;
    glBegin(GL_POINTS);
    for (int x = x0; x != x1 + sx; x += sx) {
        glVertex2i(steep ? y : x, steep ? x : y);
        if (d >= 0) { y += sy; d -= 2 * dx; }
        d += 2 * dy;
    }
    glEnd();
}

void circle(int cx, int cy, int r) {
    int x = 0, y = r, d = 1 - r;
    glBegin(GL_POINTS);
    while (x <= y) {
        for (int sx : {-1, 1}) for (int sy : {-1, 1}) {
            glVertex2i(cx + sx * x, cy + sy * y);
            glVertex2i(cx + sx * y, cy + sy * x);
        }
        x++;
        if (d < 0) d += 2 * x + 1;
        else { y--; d += 2 * (x - y) + 1; }
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.08f, 0.16f, 0.32f);

    // Chimneys
    line(620, 356, 620, 410); line(620, 410, 642, 410); line(642, 410, 642, 355);
    line(666, 353, 666, 447); line(666, 447, 688, 447); line(688, 447, 688, 352);

    // Cabin & Deck
    line(215, 314, 215, 385); line(215, 385, 710, 350); line(710, 350, 710, 291);
    line(85, 320, 85, 342);   line(85, 342, 240, 333);  line(240, 333, 240, 313);

    // Mast & Flag
    line(145, 338, 145, 424);
    glColor3f(0.82f, 0.28f, 0.18f);
    line(146, 420, 190, 405); line(190, 405, 146, 390); line(146, 390, 146, 420);

    // Hull & Stripes
    glColor3f(0.08f, 0.16f, 0.32f);
    line(80, 320, 740, 290); line(740, 290, 720, 130);
    line(720, 130, 160, 130); line(160, 130, 80, 320);
    line(145, 165, 724, 165); line(153, 147, 722, 147);

    // Windows & Portholes
    circle(505, 335, 16); circle(550, 332, 16); circle(595, 329, 16);
    circle(220, 247, 26); circle(220, 247, 22);
    circle(300, 243, 26); circle(300, 243, 22);

    // Waves
    glColor3f(0.12f, 0.43f, 0.62f);
    for (int i = 0; i < 6; i++) {
        int x = 45 + i * 128, y = (i % 2) ? 94 : 82;
        line(x, y, x + 30, y);
        line(x + 30, y, x + 42, y + 7);
        line(x + 42, y + 7, x + 74, y + 7);
        line(x + 74, y + 7, x + 88, y);
        line(x + 88, y, x + 112, y);
    }
    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 550);
    glutCreateWindow("Ship");
    glClearColor(0.94f, 0.97f, 1.0f, 1.0f);
    gluOrtho2D(0, 800, 0, 550);
    glPointSize(2);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
