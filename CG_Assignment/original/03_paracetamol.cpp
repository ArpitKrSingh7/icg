// Q3 - Chemical structure of paracetamol
// The ring, the bonds and the double bonds are all Bresenham lines.
#include <GL/glut.h>
#include <cstdlib>

struct Point {
    int x;
    int y;
};

void bresLine(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int stepX = (x0 < x1) ? 1 : -1;
    int stepY = (y0 < y1) ? 1 : -1;
    int x = x0;
    int y = y0;

    glBegin(GL_POINTS);
    if (dx >= dy) {
        int decision = 2 * dy - dx;
        for (int i = 0; i <= dx; ++i) {
            glVertex2i(x, y);
            if (decision >= 0) {
                y += stepY;
                decision -= 2 * dx;
            }
            x += stepX;
            decision += 2 * dy;
        }
    } else {
        int decision = 2 * dx - dy;
        for (int i = 0; i <= dy; ++i) {
            glVertex2i(x, y);
            if (decision >= 0) {
                x += stepX;
                decision -= 2 * dy;
            }
            y += stepY;
            decision += 2 * dx;
        }
    }
    glEnd();
}

void textAt(int x, int y, const char* text) {
    glRasterPos2i(x, y);
    for (int i = 0; text[i] != '\0'; ++i) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, text[i]);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.10f, 0.12f, 0.24f);

    // Benzene ring. The top vertex is the point joined to nitrogen.
    Point ring[6] = {
        {300, 350}, {378, 305}, {378, 215},
        {300, 170}, {222, 215}, {222, 305}
    };
    for (int i = 0; i < 6; ++i) {
        int j = (i + 1) % 6;
        bresLine(ring[i].x, ring[i].y, ring[j].x, ring[j].y);
    }

    // Inner lines for the three double bonds.
    bresLine(306, 335, 364, 301);
    bresLine(364, 220, 300, 184);
    bresLine(235, 226, 235, 294);

    // Four C-H bonds.
    bresLine(222, 305, 180, 330);
    bresLine(222, 215, 180, 190);
    bresLine(378, 305, 420, 330);
    bresLine(378, 215, 420, 190);

    textAt(155, 328, "H");
    textAt(155, 179, "H");
    textAt(428, 328, "H");
    textAt(428, 179, "H");

    // OH group on the para position.
    bresLine(300, 170, 300, 125);
    glColor3f(0.77f, 0.19f, 0.17f);
    textAt(283, 96, "OH");

    // Acetamide group: N-H, then the carbonyl carbon and oxygen.
    glColor3f(0.10f, 0.12f, 0.24f);
    bresLine(300, 350, 300, 395);
    glColor3f(0.17f, 0.34f, 0.68f);
    textAt(291, 400, "NH");
    glColor3f(0.10f, 0.12f, 0.24f);
    bresLine(285, 423, 225, 455);
    bresLine(225, 455, 184, 432);
    bresLine(220, 455, 220, 500);
    bresLine(230, 455, 230, 500);
    glColor3f(0.77f, 0.19f, 0.17f);
    textAt(216, 510, "O");

    // Methyl group with a small subscript 3.
    glColor3f(0.10f, 0.12f, 0.24f);
    textAt(128, 414, "H");
    glRasterPos2i(146, 408);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, '3');
    textAt(155, 414, "C");

    // Formula shown below the drawing; O and N labels use their element colors.
    glColor3f(0.28f, 0.31f, 0.38f);
    textAt(244, 46, "C8H9NO2");

    glFlush();
}

void onKey(unsigned char key, int, int) {
    if (key == 27 || key == 'q' || key == 'Q') {
        exit(0);
    }
}

void init() {
    glClearColor(0.97f, 0.98f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 600.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glPointSize(2.0f);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutInitWindowPosition(120, 70);
    glutCreateWindow("Paracetamol Structure - Computer Graphics");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(onKey);
    glutMainLoop();
    return 0;
}
