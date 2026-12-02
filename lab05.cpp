/*
 *  lab05.cpp
 *  -------------------------------------------------------------------------
 *  Computer Graphics Lab 05:
 *  Drawing a Circle using the Bresenham Circle Drawing Algorithm.
 *
 *  The program accepts the Circle center (xc, yc) and radius r.
 *  It then uses the Bresenham Circle algorithm to plot the Circle
 *  using 8-way symmetry.
 *
 *  Compile on Linux with:
 *      g++ lab05.cpp -o lab05 -lGL -lGLU -lglut
 *
 *  Run with command-line arguments:
 *      ./lab05 400 300 150
 *
 *  Or simply run without arguments and enter the values when prompted.
 *  -------------------------------------------------------------------------
 */

#include <iostream>
#include <cmath>
#include <GL/glut.h>

using namespace std;

// Global variables that describe the Circle
int xc, yc; // Center of the Circle
int r;      // Radius of the circle

/*
 *  plotCirclePixels(int xCenter, int yCenter, int x, int y)
 *  -------------------------------------------------------------------
 *  Uses 8-way symmetry to plot a point in each of the eight octants
 *  of the Circle at once.
 *
 *  If (x, y) is one point relative to the Circle center, then by
 *  symmetry the other seven points are:
 *      (-x,  y)   ( x, -y)   (-x, -y)
 *      ( y,  x)   (-y,  x)   ( y, -x)   (-y, -x)
 *  -------------------------------------------------------------------
 */
void plotCirclePixels(int xCenter, int yCenter, int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2i(xCenter + x, yCenter + y); // 1st octant
    glVertex2i(xCenter - x, yCenter + y); // 2nd octant
    glVertex2i(xCenter - y, yCenter + x); // 3rd octant
    glVertex2i(xCenter - y, yCenter - x); // 4th octant
    glVertex2i(xCenter - x, yCenter - y); // 5th octant
    glVertex2i(xCenter + x, yCenter - y); // 6th octant
    glVertex2i(xCenter + y, yCenter - x); // 7th octant
    glVertex2i(xCenter + y, yCenter + x); // 8th octant
    glEnd();
}

/*
 *  drawAxes()
 *  -------------------------------------------------------------------
 *  Draws the X and Y coordinate axes through the origin (0, 0).
 *  The positive axes are shown in white and the negative axes in grey.
 *  -------------------------------------------------------------------
 */
void drawAxes()
{
    // Positive X and Y axes in white
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_LINES);
    glVertex2i(0, 0);
    glVertex2i(800, 0);  // +X axis
    glVertex2i(0, 0);
    glVertex2i(0, 600);  // +Y axis
    glEnd();

    // Negative X and Y axes in grey
    glColor3f(0.4, 0.4, 0.4);
    glBegin(GL_LINES);
    glVertex2i(0, 0);
    glVertex2i(-800, 0); // -X axis
    glVertex2i(0, 0);
    glVertex2i(0, -600); // -Y axis
    glEnd();
}

/*
 *  drawCircleCenter(int xCenter, int yCenter)
 *  -------------------------------------------------------------------
 *  Marks the center of the circle with a small red cross so it is easy
 *  to locate on the screen.
 *  -------------------------------------------------------------------
 */
void drawCircleCenter(int xCenter, int yCenter)
{
    glColor3f(1.0, 0.0, 0.0); // Red
    glPointSize(3.0);

    glBegin(GL_LINES);
    glVertex2i(xCenter - 8, yCenter);
    glVertex2i(xCenter + 8, yCenter);
    glVertex2i(xCenter, yCenter - 8);
    glVertex2i(xCenter, yCenter + 8);
    glEnd();

    glPointSize(1.5); // Restore point size
}

/*
 *  BresenhamCircle(int xc, int yc, int r)
 *  -------------------------------------------------------------------
 *  Implements the Bresenham Circle Drawing Algorithm.
 *  -------------------------------------------------------------------
 */
void BresenhamCircle(int xc, int yc, int r)
{
    // Starting point for the circle: (0, r)
    long long x = 0;
    long long y = r;

    // Initial decision parameter for Bresenham's circle algorithm
    long long p = 3 - 2 * r;

    // -----------------------------------------------------------------
    // Draw the circle by incrementing x until it reaches y.
    // At each step, plot all eight symmetric points.
    // -----------------------------------------------------------------
    while (x <= y)
    {
        // Plot the eight symmetric points for the current (x, y)
        plotCirclePixels(xc, yc, static_cast<int>(x), static_cast<int>(y));
        // Decide the next point based on the decision parameter p
        if (p < 0)
            p = p + 4 * x + 6;
        else
        {
            p = p + 4 * x - 4 * y + 10;
            y--;
        }
        x++;
    }
}

/*
 *  display()
 *  -------------------------------------------------------------------
 *  GLUT display callback: clears the screen and draws the Circle.
 *  -------------------------------------------------------------------
 */
void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen

    // Draw the coordinate axes (origin at the center of the screen)
    drawAxes();

    // Draw the Circle using the Bresenham Circle Algorithm
    glColor3f(0.0, 1.0, 0.0); // Green
    BresenhamCircle(xc, yc, r);

    // Highlight the center of the circle in red
    drawCircleCenter(xc, yc);

    glFlush(); // Render all commands now
}

/*
 *  init()
 *  -------------------------------------------------------------------
 *  Initializes the OpenGL state: background color, projection matrix,
 *  and coordinate system.
 *  -------------------------------------------------------------------
 */
void init()
{
    // Set the background color to black
    glClearColor(0.0, 0.0, 0.0, 1.0);

    // Set the drawing color to green
    glColor3f(0.0, 1.0, 0.0);

    // Set the point size so the Circle is visible
    glPointSize(1.5);

    // Set up a 2D orthographic projection that matches the window size
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-800.0, 800.0, -600.0, 600.0);
}

/*
 *  main(int argc, char** argv)
 *  -------------------------------------------------------------------
 *  Program entry point.
 *  Accepts input either from command-line arguments or from the user.
 *  -------------------------------------------------------------------
 */
int main(int argc, char **argv)
{
    // Try to read input from command-line arguments
    if (argc >= 4)
    {
        xc = atoi(argv[1]);
        yc = atoi(argv[2]);
        r = atoi(argv[3]);
    }
    else
    {
        // If not provided, ask the user for the Circle parameters
        cout << "Bresenham Circle Drawing Algorithm" << endl;
        cout << "Enter center coordinates (xc yc): ";
        cin >> xc >> yc;
        cout << "Enter radius r: ";
        cin >> r;
    }

    // Validate radius (must be positive)
    if (r <= 0)
    {
        cout << "Error: Radius must be a positive integer." << endl;
        return 1;
    }

    // Initialize GLUT
    glutInit(&argc, argv);

    // Set display mode: single buffer with RGB color
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    // Set window size and position
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    // Create the window with a title
    glutCreateWindow("Lab 05 - BresenHam Circle Drawing Algorithm");

    // Initialize OpenGL settings
    init();

    // Register the display callback function
    glutDisplayFunc(display);

    // Enter the GLUT event loop
    glutMainLoop();

    return 0;
}
