#include <GL/glut.h>
#include <cmath>
#include <string>
#include <algorithm>
using namespace std;

struct Node { int x, y; } tree[15];

void place(int i, int x, int y, int span) {
    tree[i] = {x, y};
    if (2 * i + 1 < 15) {
        place(2 * i + 1, x - span / 2, y - 125, span / 2);
        place(2 * i + 2, x + span / 2, y - 125, span / 2);
    }
}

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

void drawBranch(int p, int c) {
    double dx = tree[c].x - tree[p].x, dy = tree[c].y - tree[p].y, dist = hypot(dx, dy);
    int sx = round(24 * dx / dist), sy = round(24 * dy / dist);
    line(tree[p].x + sx, tree[p].y + sy, tree[c].x - sx, tree[c].y - sy);
}

void text(int x, int y, string s, bool center = false) {
    if (center) {
        int w = 0;
        for (char c : s) w += glutBitmapWidth(GLUT_BITMAP_HELVETICA_12, c);
        x -= w / 2;
    }
    glRasterPos2i(x, y);
    for (char c : s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
}

int lvl(int i) { int l = 0; while (i > 0) { i = (i - 1) / 2; l++; } return l; }

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.24f, 0.30f, 0.31f);
    for (int p = 0; p < 7; p++) {
        drawBranch(p, 2 * p + 1);
        drawBranch(p, 2 * p + 2);
    }

    float col[4][3] = {{0.12f, 0.30f, 0.23f}, {0.16f, 0.42f, 0.34f}, {0.17f, 0.50f, 0.47f}, {0.18f, 0.41f, 0.58f}};
    for (int i = 0; i < 15; i++) {
        glColor3fv(col[lvl(i)]);
        circle(tree[i].x, tree[i].y, 24);
        glColor3f(0.11f, 0.17f, 0.18f);
        text(tree[i].x, tree[i].y - 4, to_string(i + 1), true);
    }

    glColor3f(0.28f, 0.34f, 0.35f);
    for (int i = 0; i < 4; i++) text(8, 490 - i * 125, "Level " + to_string(i));
    glFlush();
}

int main(int argc, char** argv) {
    place(0, 450, 495, 400);
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Binary Tree");
    glClearColor(0.99f, 0.98f, 0.90f, 1.0f);
    gluOrtho2D(0, 900, 0, 600);
    glPointSize(2);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
