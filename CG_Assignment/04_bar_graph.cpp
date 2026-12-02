#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int barCount = 4, axisMax = 100, values[8] = {42, 68, 35, 24};
string labels[8] = {"Fiction", "Science", "History", "Poetry"};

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

void rect(int l, int b, int r, int t) {
    line(l, b, r, b); line(r, b, r, t); line(r, t, l, t); line(l, t, l, b);
}

void text(int x, int y, string s, bool center = true, void* font = GLUT_BITMAP_HELVETICA_18) {
    if (center) {
        int w = 0;
        for (char c : s) w += glutBitmapWidth(font, c);
        x -= w / 2;
    }
    glRasterPos2i(x, y);
    for (char c : s) glutBitmapCharacter(font, c);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    int axX = 150, axB = 100, axR = 850, axT = 500, pH = axT - axB, sW = (axR - axX) / barCount;

    // Grid lines & Y ticks
    glColor3f(0.78f, 0.83f, 0.86f);
    for (int i = 1; i <= 5; i++) line(axX, axB + i * pH / 5, axR, axB + i * pH / 5);
    glColor3f(0.10f, 0.12f, 0.16f);
    line(axX, axB, axX, axT); line(axX, axB, axR, axB);
    for (int i = 0; i <= 5; i++) {
        int y = axB + i * pH / 5;
        line(axX - 6, y, axX, y);
        text(axX - 45, y - 6, to_string(i * axisMax / 5));
    }

    // Bars
    float col[5][3] = {{0.18f,0.53f,0.68f},{0.82f,0.43f,0.25f},{0.39f,0.61f,0.38f},{0.62f,0.46f,0.72f},{0.78f,0.64f,0.25f}};
    for (int i = 0; i < barCount; i++) {
        int cx = axX + sW * i + sW / 2, bw = sW * 2 / 3, l = cx - bw / 2, r = cx + bw / 2;
        int top = axB + (int)((double)values[i] * pH / axisMax + 0.5);
        glColor3fv(col[i % 5]);
        for (int y = axB + 1; y < top; y++) line(l + 1, y, r - 1, y);
        glColor3f(0.10f, 0.18f, 0.25f);
        rect(l, axB, r, top);
        text(cx, axB - 30, labels[i]);
        text(cx, top + 10, to_string(values[i]));
    }

    glColor3f(0.10f, 0.12f, 0.16f);
    text(28, 320, "Count", false, GLUT_BITMAP_HELVETICA_12);
    text(500, 40, "Genre");
    text(500, 550, "Books borrowed by genre");
    glFlush();
}

int main(int argc, char** argv) {
    cout << "Enter number of bars (0 for default, 1-8): ";
    if (cin >> barCount && barCount > 0) {
        int maxV = 0;
        for (int i = 0; i < barCount; i++) {
            cout << "Bar " << i + 1 << " label & value: ";
            cin >> labels[i] >> values[i];
            if (values[i] > maxV) maxV = values[i];
        }
        int p = 1; while (p * 10 <= maxV) p *= 10;
        int r = (maxV <= p) ? 1 : (maxV <= 2 * p) ? 2 : (maxV <= 5 * p) ? 5 : 10;
        axisMax = max(5, r * p);
    } else barCount = 4;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Bar Graph");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    gluOrtho2D(0, 900, 0, 600);
    glPointSize(2);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
