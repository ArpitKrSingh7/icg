/*
 *  lab04.cpp
 *  -------------------------------------------------------------------------
 *  Computer Graphics Lab 04:
 *  Drawing an ellipse using the Midpoint Ellipse Drawing Algorithm.
 *
 *  The program accepts the ellipse center (xc, yc), horizontal radius rx,
 *  and vertical radius ry. It then uses the two-region midpoint ellipse
 *  algorithm to plot the ellipse using 4-way symmetry.
 *
 *  Compile on Linux with:
 *      g++ lab04.cpp -o lab04 -lGL -lGLU -lglut
 *
 *  Run with command-line arguments:
 *      ./lab04 400 300 150 100
 *
 *  Or simply run without arguments and enter the values when prompted.
 *  -------------------------------------------------------------------------
 */

#include <iostream>
#include <cmath>
#include <GL/glut.h>

using namespace std;

// Global variables that describe the ellipse
int xc, yc; // Center of the ellipse
int rx, ry; // Horizontal (x) and vertical (y) radii

/*
 *  plotEllipsePixels(int xCenter, int yCenter, int x, int y)
 *  -------------------------------------------------------------------
 *  Uses 4-way symmetry to plot a point at each of the four quadrants
 *  of the ellipse at once.
 *
 *  If (x, y) is one point relative to the ellipse center, then by
 *  symmetry the other three points are:
 *      (-x,  y)
 *      ( x, -y)
 *      (-x, -y)
 *  -------------------------------------------------------------------
 */
void plotEllipsePixels(int xCenter, int yCenter, int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2i(xCenter + x, yCenter + y); // 1st quadrant
    glVertex2i(xCenter - x, yCenter + y); // 2nd quadrant
    glVertex2i(xCenter + x, yCenter - y); // 3rd quadrant
    glVertex2i(xCenter - x, yCenter - y); // 4th quadrant
    glEnd();
}

/*
 *  midpointEllipse(int xc, int yc, int rx, int ry)
 *  -------------------------------------------------------------------
 *  Implements the Midpoint Ellipse Drawing Algorithm.
 *
 *  The ellipse equation centered at origin is:
 *      (x^2 / rx^2) + (y^2 / ry^2) = 1
 *
 *  Multiplying by rx^2 * ry^2 gives:
 *      ry^2 * x^2 + rx^2 * y^2 - rx^2 * ry^2 = 0
 *
 *  The algorithm is divided into two regions because the slope of the
 *  ellipse changes from less than -1 to greater than -1 (or vice versa).
 *
 *  Region 1: Slope magnitude > 1  ->  we step in x (from 0 to some x).
 *  Region 2: Slope magnitude < 1  ->  we step in y (from the last y to 0).
 *  -------------------------------------------------------------------
 */
void midpointEllipse(int xc, int yc, int rx, int ry)
{
    // -----------------------------------------------------------------
    // Step 1: Compute the squares of the radii (used everywhere)
    // -----------------------------------------------------------------
    long long rx2 = 1LL * rx * rx; // rx^2
    long long ry2 = 1LL * ry * ry; // ry^2

    // Starting point for Region 1: (0, ry)
    long long x = 0;
    long long y = ry;

    // -----------------------------------------------------------------
    // Step 2: Decision parameter for Region 1
    // -----------------------------------------------------------------
    // p1k = ry^2 - rx^2 * ry + (1/4) * rx^2
    // We use 4 * p1k to avoid fractions:
    // p1 = 4*ry^2 - 4*rx^2*ry + rx^2
    // -----------------------------------------------------------------
    long long p1 = 4LL * ry2 - 4LL * rx2 * ry + rx2;

    // Partial derivatives used to decide when to switch from Region 1 to Region 2
    // dx = 2 * ry^2 * x
    // dy = 2 * rx^2 * y
    long long dx = 2LL * ry2 * x; // initially 0
    long long dy = 2LL * rx2 * y; // initially 2*rx^2*ry

    // -----------------------------------------------------------------
    // Region 1: draw the portion where slope magnitude > 1
    // We move along x (increment x) until dy becomes <= dx.
    // -----------------------------------------------------------------
    while (dx < dy)
    {
        // Plot the four symmetric points for the current (x, y)
        plotEllipsePixels(xc, yc, static_cast<int>(x), static_cast<int>(y));

        // Decide the next point based on the decision parameter p1
        if (p1 < 0)
        {
            // Midpoint lies inside the ellipse, choose E (x+1, y)
            x++;
            dx += 2LL * ry2;      // update dx = 2*ry^2*x
            p1 += dx + 2LL * ry2; // update p1
        }
        else
        {
            // Midpoint lies outside or on the ellipse, choose SE (x+1, y-1)
            x++;
            y--;
            dx += 2LL * ry2;           // update dx
            dy -= 2LL * rx2;           // update dy = 2*rx^2*y
            p1 += dx - dy + 2LL * ry2; // update p1
        }
    }

    // -----------------------------------------------------------------
    // Step 3: Decision parameter for Region 2
    // Starting point is the last point (x, y) computed in Region 1.
    // p2k = ry^2 * (x + 1/2)^2 + rx^2 * (y - 1)^2 - rx^2 * ry^2
    // Again multiply by 4 to remove fractions:
    // p2 = 4*ry^2*(x + 1/2)^2 + 4*rx^2*(y - 1)^2 - 4*rx^2*ry^2
    //    = ry^2*(2x + 1)^2 + rx^2*(2y - 2)^2 - 4*rx^2*ry^2
    // -----------------------------------------------------------------
    long long p2 = ry2 * (2LL * x + 1LL) * (2LL * x + 1LL) + rx2 * (2LL * y - 2LL) * (2LL * y - 2LL) - 4LL * rx2 * ry2;

    // -----------------------------------------------------------------
    // Region 2: draw the remaining portion where slope magnitude < 1
    // We move along y (decrement y) until y reaches 0.
    // -----------------------------------------------------------------
    while (y >= 0)
    {
        // Plot the four symmetric points for the current (x, y)
        plotEllipsePixels(xc, yc, static_cast<int>(x), static_cast<int>(y));

        // Decide the next point based on the decision parameter p2
        if (p2 > 0)
        {
            // Midpoint lies outside the ellipse, choose S (x, y-1)
            y--;
            dy -= 2LL * rx2;             // update dy
            p2 += rx2 * (3LL - 2LL * y); // update p2 (derived form)
        }
        else
        {
            // Midpoint lies inside or on the ellipse, choose SE (x+1, y-1)
            x++;
            y--;
            dx += 2LL * ry2;     // update dx
            dy -= 2LL * rx2;     // update dy
            p2 += dx - dy + rx2; // update p2
        }
    }
}

/*
 *  display()
 *  -------------------------------------------------------------------
 *  GLUT display callback: clears the screen and draws the ellipse.
 *  -------------------------------------------------------------------
 */
void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen

    // Draw the ellipse using the Midpoint Ellipse Algorithm
    midpointEllipse(xc, yc, rx, ry);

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

    // Set the point size so the ellipse is visible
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
    if (argc >= 5)
    {
        xc = atoi(argv[1]);
        yc = atoi(argv[2]);
        rx = atoi(argv[3]);
        ry = atoi(argv[4]);
    }
    else
    {
        // If not provided, ask the user for the ellipse parameters
        cout << "Midpoint Ellipse Drawing Algorithm" << endl;
        cout << "Enter center coordinates (xc yc): ";
        cin >> xc >> yc;
        cout << "Enter horizontal radius rx: ";
        cin >> rx;
        cout << "Enter vertical radius ry: ";
        cin >> ry;
    }

    // Validate radii (must be positive)
    if (rx <= 0 || ry <= 0)
    {
        cout << "Error: Radii must be positive integers." << endl;
        return 1;
    }

    // Initialize GLUT0
    glutInit(&argc, argv);

    // Set display mode: single buffer with RGB color
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    // Set window size and position
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    // Create the window with a title
    glutCreateWindow("Lab 04 - Midpoint Ellipse Drawing Algorithm");

    // Initialize OpenGL settings
    init();

    // Register the display callback function
    glutDisplayFunc(display);

    // Enter the GLUT event loop
    glutMainLoop();

    return 0;
}
