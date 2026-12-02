
#include <iostream>
#include <cmath>
#include <GL/glut.h>
using namespace std;
int xc, yc, rx, ry;
void plotEllipsePixels(int xCenter, int yCenter, int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2i(xCenter + x, yCenter + y);
    glVertex2i(xCenter - x, yCenter + y);
    glVertex2i(xCenter + x, yCenter - y);
    glVertex2i(xCenter - x, yCenter - y);
    glEnd();
}
void midpointEllipse(int xc, int yc, int rx, int ry)
{
    float rx2 = 1LL * rx * rx, ry2 = 1LL * ry * ry, x = 0, y = ry, p1 = 4LL * ry2 - 4LL * rx2 * ry + rx2, dx = 2LL * ry2 * x, dy = 2LL * rx2 * y;
    while (dx < dy)
    {
        plotEllipsePixels(xc, yc, static_cast<int>(x), static_cast<int>(y));
        if (p1 < 0)
        {
            x++;
            dx += 2LL * ry2;
            p1 += dx + 2LL * ry2;
        }
        else
        {
            x++;
            y--;
            dx += 2LL * ry2;
            dy -= 2LL * rx2;
            p1 += dx - dy + 2LL * ry2;
        }
    }
    long long p2 = ry2 * (2LL * x + 1LL) * (2LL * x + 1LL) + rx2 * (2LL * y - 2LL) * (2LL * y - 2LL) - 4LL * rx2 * ry2;
    while (y >= 0)
    {
        plotEllipsePixels(xc, yc, static_cast<int>(x), static_cast<int>(y));

        if (p2 > 0)
        {
            y--;
            dy -= 2LL * rx2;
            p2 += rx2 * (3LL - 2LL * y);
        }
        else
        {
            x++;
            y--;
            dx += 2LL * ry2;
            dy -= 2LL * rx2;
            p2 += dx - dy + rx2;
        }
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    midpointEllipse(xc, yc, rx, ry);
    glFlush();
}

void init()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glColor3f(0.0, 1.0, 0.0);
    glPointSize(1.5);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-800.0, 800.0, -600.0, 600.0);
}

int main(int argc, char **argv)
{
    if (argc >= 5)
    {
        xc = atoi(argv[1]);
        yc = atoi(argv[2]);
        rx = atoi(argv[3]);
        ry = atoi(argv[4]);
    }
    else
    {
        cout << "Midpoint Ellipse Drawing Algorithm" << endl;
        cout << "Enter center coordinates (xc yc): ";
        cin >> xc >> yc;
        cout << "Enter horizontal radius rx: ";
        cin >> rx;
        cout << "Enter vertical radius ry: ";
        cin >> ry;
    }
    if (rx <= 0 || ry <= 0)
    {
        cout << "Radii must be positive integers." << endl;
        return 1;
    }
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Midpoint Ellipse Drawing Algorithm");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
