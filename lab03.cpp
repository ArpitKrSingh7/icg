#include <GL/glut.h>
#include <cmath>
#include <iostream>
using namespace std;

// A point has an x-coordinate and a y-coordinate.
struct Point
{
    float x;
    float y;
};

Point original[3];       // Original triangle
Point shifted[3];        // Triangle after translation
Point rotated[3];        // Shifted triangle after rotation

float tx, ty;            // Shifting along x-axis and y-axis
float angle;             // Rotation angle in degrees
float pivotX, pivotY;    // Point around which rotation takes place

// Draw one straight line using the DDA line algorithm.
void drawLine(Point p1, Point p2)
{
    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;
    int steps = (int)max(fabs(dx), fabs(dy));

    if (steps == 0)
    {
        glVertex2f(p1.x, p1.y);
        return;
    }

    float xChange = dx / steps;
    float yChange = dy / steps;

    for (int i = 0; i <= steps; i++)
    {
        glVertex2f(round(p1.x), round(p1.y));
        p1.x = p1.x + xChange;
        p1.y = p1.y + yChange;
    }
}

// A triangle is made by joining its three points.
void drawTriangle(Point triangle[3])
{
    drawLine(triangle[0], triangle[1]);
    drawLine(triangle[1], triangle[2]);
    drawLine(triangle[2], triangle[0]);
}

// Translation formula: x' = x + tx and y' = y + ty.
void translateTriangle()
{
    for (int i = 0; i < 3; i++)
    {
        shifted[i].x = original[i].x + tx;
        shifted[i].y = original[i].y + ty;
    }
}

// Rotate the shifted triangle about the entered pivot point.
// Composite steps: move pivot to origin, rotate, then move it back.
void rotateTriangle()
{
    const float PI = 3.14159265f;
    float radians = angle * PI / 180.0f;

    for (int i = 0; i < 3; i++)
    {
        // Step 1: coordinates relative to the pivot.
        float x = shifted[i].x - pivotX;
        float y = shifted[i].y - pivotY;

        // Steps 2 and 3: rotate and add the pivot back.
        rotated[i].x = x * cos(radians) - y * sin(radians) + pivotX;
        rotated[i].y = x * sin(radians) + y * cos(radians) + pivotY;
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(2);
    glBegin(GL_POINTS);

    // Coordinate axes.
    glColor3f(0.75, 0.75, 0.75);
    drawLine({-400, 0}, {400, 0});
    drawLine({0, -300}, {0, 300});

    glColor3f(1, 0, 0);       // Red: original
    drawTriangle(original);

    glColor3f(0, 0.7, 0);     // Green: shifted
    drawTriangle(shifted);

    glColor3f(0, 0, 1);       // Blue: shifted and rotated
    drawTriangle(rotated);

    // Magenta plus sign shows the rotation pivot.
    glColor3f(1, 0, 1);
    drawLine({pivotX - 5, pivotY}, {pivotX + 5, pivotY});
    drawLine({pivotX, pivotY - 5}, {pivotX, pivotY + 5});

    glEnd();
    glFlush();
}

void init()
{
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Put (0, 0) at the center of the window.
    gluOrtho2D(-400, 400, -300, 300);
}

int main(int argc, char **argv)
{
    cout << "Enter the coordinates of the triangle:\n";

    for (int i = 0; i < 3; i++)
    {
        cout << "Vertex " << i + 1 << " (x y): ";
        cin >> original[i].x >> original[i].y;
    }

    cout << "Enter shifting values (tx ty): ";
    cin >> tx >> ty;
    cout << "Enter rotation angle in degrees: ";
    cin >> angle;
    cout << "Enter rotation pivot point (x y): ";
    cin >> pivotX >> pivotY;

    if (!cin)
    {
        cout << "Invalid input. Enter numerical values only.\n";
        return 1;
    }

    translateTriangle();
    rotateTriangle();

    cout << "\nRed = Original, Green = Shifted, Blue = Shifted + Rotated\n";
    cout << "Calculated coordinates:\n";

    for (int i = 0; i < 3; i++)
    {
        cout << "Vertex " << i + 1 << ": ";
        cout << "Original (" << original[i].x << ", " << original[i].y << ")  ";
        cout << "Shifted (" << shifted[i].x << ", " << shifted[i].y << ")  ";
        cout << "Rotated (" << rotated[i].x << ", " << rotated[i].y << ")\n";
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Triangle Translation and Rotation");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
