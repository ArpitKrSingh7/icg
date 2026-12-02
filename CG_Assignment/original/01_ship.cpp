// Q1 - Ship
// Outline drawn with Bresenham's line algorithm, round parts with the
// midpoint circle algorithm. Everything is plotted as GL_POINTS.
#include <GL/glut.h>
#include <cstdlib>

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

// One calculated point gives eight points of the circle.
void plotSymmetricPoints(int cx, int cy, int x, int y) {
    glVertex2i(cx + x, cy + y);
    glVertex2i(cx - x, cy + y);
    glVertex2i(cx + x, cy - y);
    glVertex2i(cx - x, cy - y);
    glVertex2i(cx + y, cy + x);
    glVertex2i(cx - y, cy + x);
    glVertex2i(cx + y, cy - x);
    glVertex2i(cx - y, cy - x);
}

void midCircle(int cx, int cy, int radius) {
    int x = 0;
    int y = radius;
    int decision = 1 - radius;

    glBegin(GL_POINTS);
    while (x <= y) {
        plotSymmetricPoints(cx, cy, x, y);
        ++x;
        if (decision < 0) {
            decision += 2 * x + 1;
        } else {
            --y;
            decision += 2 * (x - y) + 1;
        }
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.08f, 0.16f, 0.32f);

    // Two chimneys standing on the sloping cabin roof.
    bresLine(620, 356, 620, 410);
    bresLine(620, 410, 642, 410);
    bresLine(642, 410, 642, 355);
    bresLine(666, 353, 666, 447);
    bresLine(666, 447, 688, 447);
    bresLine(688, 447, 688, 352);

    // Cabin. Its bottom edge is the top edge of the hull.
    bresLine(215, 314, 215, 385);
    bresLine(215, 385, 710, 350);
    bresLine(710, 350, 710, 291);

    // Raised deck on the left side.
    bresLine(85, 320, 85, 342);
    bresLine(85, 342, 240, 333);
    bresLine(240, 333, 240, 313);

    // A mast and small pennant make the raised rear deck easier to read.
    bresLine(145, 338, 145, 424);
    glColor3f(0.82f, 0.28f, 0.18f);
    bresLine(146, 420, 190, 405);
    bresLine(190, 405, 146, 390);
    bresLine(146, 390, 146, 420);

    // Hull.
    glColor3f(0.08f, 0.16f, 0.32f);
    bresLine(80, 320, 740, 290);
    bresLine(740, 290, 720, 130);
    bresLine(720, 130, 160, 130);
    bresLine(160, 130, 80, 320);

    // Two stripes near the water line.
    bresLine(145, 165, 724, 165);
    bresLine(153, 147, 722, 147);

    // Cabin windows.
    int windows[3][2] = {{505, 335}, {550, 332}, {595, 329}};
    for (int i = 0; i < 3; ++i) {
        midCircle(windows[i][0], windows[i][1], 16);
    }

    // Portholes, each made of two circles sharing a centre.
    int portholes[2][2] = {{220, 247}, {300, 243}};
    for (int i = 0; i < 2; ++i) {
        int cx = portholes[i][0];
        int cy = portholes[i][1];
        midCircle(cx, cy, 26);
        midCircle(cx, cy, 22);
    }

    // Short broken wave strokes sit below the hull as a simple water line.
    glColor3f(0.12f, 0.43f, 0.62f);
    for (int i = 0; i < 6; ++i) {
        int x = 45 + i * 128;
        int y = (i % 2 == 0) ? 82 : 94;
        bresLine(x, y, x + 30, y);
        bresLine(x + 30, y, x + 42, y + 7);
        bresLine(x + 42, y + 7, x + 74, y + 7);
        bresLine(x + 74, y + 7, x + 88, y);
        bresLine(x + 88, y, x + 112, y);
    }

    glFlush();
}

void onKey(unsigned char key, int, int) {
    if (key == 27 || key == 'q' || key == 'Q') {
        exit(0);
    }
}

void init() {
    glClearColor(0.94f, 0.97f, 1.00f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 550.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glPointSize(2.0f);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 550);
    glutInitWindowPosition(80, 60);
    glutCreateWindow("Ship - Computer Graphics Assignment");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(onKey);
    glutMainLoop();
    return 0;
}
