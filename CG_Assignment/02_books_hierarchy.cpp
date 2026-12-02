#include <GL/glut.h>
#include <cmath>
#include <algorithm>
using namespace std;

void dda(int x0, int y0, int x1, int y1) {
    int dx = x1 - x0, dy = y1 - y0, steps = max(abs(dx), abs(dy));
    float xInc = (float)dx / steps, yInc = (float)dy / steps, x = x0, y = y0;
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2i((int)(x + 0.5f), (int)(y + 0.5f));
        x += xInc; y += yInc;
    }
    glEnd();
}

void rect(int l, int b, int r, int t) {
    dda(l, b, r, b); dda(r, b, r, t); dda(r, t, l, t); dda(l, t, l, b);
}

void text(int x, int y, const char* s) {
    int w = 0;
    for (int i = 0; s[i]; i++) w += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, s[i]);
    glRasterPos2i(x - w / 2, y);
    for (int i = 0; s[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s[i]);
}

struct Box { int l, b, r, t; const char* s; int parent, lvl; } B[] = {
    {325, 510, 475, 550, "Books", -1, 0},
    {325, 430, 475, 470, "Programming", 0, 1},
    {120, 300, 270, 340, "Databases", 1, 2},
    {525, 300, 675, 340, "Languages", 1, 2},
    {365, 165, 515, 205, "Java", 3, 3},
    {625, 165, 775, 205, "Python", 3, 3}
};

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.38f, 0.31f, 0.22f);
    for (int i = 1; i < 6; i++) {
        auto &p = B[B[i].parent], &c = B[i];
        dda((p.l + p.r) / 2, p.b, (c.l + c.r) / 2, c.t);
    }

    float col[4][3] = {{0.18f, 0.31f, 0.49f}, {0.19f, 0.43f, 0.48f}, {0.43f, 0.38f, 0.22f}, {0.49f, 0.29f, 0.24f}};
    for (auto &b : B) {
        glColor3fv(col[b.lvl]);
        rect(b.l, b.b, b.r, b.t);
        glColor3f(0.14f, 0.15f, 0.16f);
        text((b.l + b.r) / 2, (b.b + b.t) / 2 - 6, b.s);
    }
    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Books Hierarchy");
    glClearColor(0.99f, 0.97f, 0.91f, 1.0f);
    gluOrtho2D(0, 800, 0, 600);
    glPointSize(2);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
