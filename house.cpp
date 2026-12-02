#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

void drawLineDDA(double startX, double startY, double endX, double endY)
{
    int dx = endX - startX;
    int dy = endY - startY;
    int steps = max(abs(dy), abs(dx));
    double xInc = (double)dx / steps;
    double yInc = (double)dy / steps;

    glBegin(GL_POINTS);
    while (steps--)
    {
        glVertex2i(round(startX), round(startY));
        startX += xInc;
        startY += yInc;
    }
    glEnd();
}

void drawLineBresenham(double x1, double y1, double x2, double y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;

    double m = dy / dx;

    glBegin(GL_POINTS);
    if (m < 1)
    {
        double pInit = 2 * dy - dx;

        while (x1 <= x2)
        {

            glVertex2i(x1, y1);
        }
    }
    else if (m > 1)
    {
    }
    else
    {
    }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1, 0, 0);
    glPointSize(5);

    // Traingle
    int x1 = 100, y1 = 100;
    int x2 = 300, y2 = 100;
    int x3 = 200, y3 = 180;

    // Square

    int x4 = 100, y4 = 20;
    int x5 = 300, y5 = 20;

    // Triangle
    drawLineDDA(x1, y1, x2, y2);
    drawLineDDA(x2, y2, x3, y3);
    drawLineDDA(x3, y3, x1, y1);

    // Square

    drawLineDDA(x1, y1, x4, y4);
    drawLineDDA(x4, y4, x5, y5);
    drawLineDDA(x5, y5, x2, y2);

    glFlush();
}

void init()
{
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 600, 0, 600);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);

    glutCreateWindow("My first OpenGL");
    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}