#include <iostream>
#include <GL/glut.h>

using namespace std;

float w_xmin = 150, w_ymin = 100, w_xmax = 450, w_ymax = 300;
float x_1 = 50, y_1 = 50, x_2 = 550, y_2 = 350;
float clip_x1, clip_y1, clip_x2, clip_y2;
bool isLineVisible;

bool clipLineLiangBarsky() {
    float dx = x_2 - x_1, dy = y_2 - y_1;
    float pArr[4] = {-dx, dx, -dy, dy};
    float qArr[4] = {x_1 - w_xmin, w_xmax - x_1, y_1 - w_ymin, w_ymax - y_1};
    float u1 = 0.0, u2 = 1.0;

    for (int k = 0; k < 4; k++) {
        if (pArr[k] == 0.0 && qArr[k] < 0.0) return false;
        
        if (pArr[k] != 0.0) {
            float t = qArr[k] / pArr[k];
            if (pArr[k] < 0.0) {
                if (t > u1) u1 = t;
            } else {
                if (t < u2) u2 = t;
            }
            if (u1 > u2) return false;
        }
    }

    clip_x1 = x_1 + u1 * dx;
    clip_y1 = y_1 + u1 * dy;
    clip_x2 = x_1 + u2 * dx;
    clip_y2 = y_1 + u2 * dy;
    
    return true;
}

void renderText(float x, float y, const char *str) {
    glRasterPos2f(x, y);
    while (*str) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *str++);
}

void myDisplay() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glColor3f(1.0, 1.0, 1.0);
    renderText(160, 445, "Liang-Barsky Line Clipping Demo");
    renderText(30, 405, "White = Window");

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(w_xmin, w_ymin); glVertex2f(w_xmax, w_ymin);
    glVertex2f(w_xmax, w_ymax); glVertex2f(w_xmin, w_ymax);
    glEnd();
    renderText(155, 80, "(150, 100)");
    renderText(455, 305, "(450, 300)");

    glColor3f(1.0, 0.25, 0.25);
    renderText(255, 405, "Red = Unclipped");
    glBegin(GL_LINES); glVertex2f(x_1, y_1); glVertex2f(x_2, y_2); glEnd();
    
    glPointSize(6);
    glBegin(GL_POINTS); glVertex2f(x_1, y_1); glVertex2f(x_2, y_2); glEnd();
    renderText(25, 30, "Pt1 (50, 50)");
    renderText(475, 365, "Pt2 (550, 350)");

    glColor3f(0.0, 1.0, 0.0);
    renderText(445, 405, "Green = Clipped");
    
    if (isLineVisible) {
        glLineWidth(4);
        glBegin(GL_LINES); glVertex2f(clip_x1, clip_y1); glVertex2f(clip_x2, clip_y2); glEnd();
        
        glPointSize(8);
        glBegin(GL_POINTS); glVertex2f(clip_x1, clip_y1); glVertex2f(clip_x2, clip_y2); glEnd();
        
        renderText(160, 125, "(150, 110)");
        renderText(335, 265, "(450, 290)");
    } else {
        renderText(200, 200, "Outside window");
    }

    glLineWidth(1);
    glFlush();
}

void myReshape(int w, int h) {
    int vw = w, vh = w * 480 / 650;
    if (vh > h) { vh = h; vw = h * 650 / 480; }
    glViewport((w - vw) / 2, (h - vh) / 2, vw, vh);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 650, 0, 480);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
    isLineVisible = clipLineLiangBarsky();
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 665);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Liang-Barsky Line Clipping");
    glClearColor(0.0, 0.0, 0.0, 1.0);
    
    glutDisplayFunc(myDisplay);
    glutReshapeFunc(myReshape);
    
    glutMainLoop();
    return 0;
}
