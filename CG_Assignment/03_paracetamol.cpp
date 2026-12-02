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

void text(int x, int y, const char* s, void* f = GLUT_BITMAP_TIMES_ROMAN_24) {
    glRasterPos2i(x, y);
    for (int i = 0; s[i]; i++) glutBitmapCharacter(f, s[i]);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.10f, 0.12f, 0.24f);

    // Benzene ring & double bonds
    int r[6][2] = {{300, 350}, {378, 305}, {378, 215}, {300, 170}, {222, 215}, {222, 305}};
    for (int i = 0; i < 6; i++) line(r[i][0], r[i][1], r[(i + 1) % 6][0], r[(i + 1) % 6][1]);
    line(306, 335, 364, 301); line(364, 220, 300, 184); line(235, 226, 235, 294);

    // C-H bonds
    line(222, 305, 180, 330); line(222, 215, 180, 190);
    line(378, 305, 420, 330); line(378, 215, 420, 190);
    text(155, 328, "H"); text(155, 179, "H"); text(428, 328, "H"); text(428, 179, "H");

    // OH group
    line(300, 170, 300, 125);
    glColor3f(0.77f, 0.19f, 0.17f);
    text(283, 96, "OH");

    // Acetamide group
    glColor3f(0.10f, 0.12f, 0.24f);
    line(300, 350, 300, 395);
    glColor3f(0.17f, 0.34f, 0.68f);
    text(291, 400, "NH");
    glColor3f(0.10f, 0.12f, 0.24f);
    line(285, 423, 225, 455); line(225, 455, 184, 432);
    line(220, 455, 220, 500); line(230, 455, 230, 500);
    glColor3f(0.77f, 0.19f, 0.17f);
    text(216, 510, "O");

    // Methyl group & formula
    glColor3f(0.10f, 0.12f, 0.24f);
    text(128, 414, "H");
    text(146, 408, "3", GLUT_BITMAP_HELVETICA_12);
    text(155, 414, "C");
    glColor3f(0.28f, 0.31f, 0.38f);
    text(244, 46, "C8H9NO2");
    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Paracetamol");
    glClearColor(0.97f, 0.98f, 1.0f, 1.0f);
    gluOrtho2D(0, 600, 0, 600);
    glPointSize(2);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
