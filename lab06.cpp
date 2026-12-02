/*
 *  lab06.cpp
 *  -------------------------------------------------------------------------
 *  Computer Graphics Lab 06:
 *  3D Transformation of a Cuboid - Clockwise Rotation by 45 degrees
 *  about the Y-axis (manual rotation math, no glRotatef).
 *
 *  The program:
 *    1. Accepts the origin (x, y, z) of the reference coordinate frame.
 *    2. Accepts length (X), width (Y) and height (Z) of the cuboid.
 *    3. Generates the 8 vertices of the cuboid.
 *    4. Rotates the cuboid 45 degrees CLOCKWISE about the Y-axis using
 *       the manual 3D rotation transformation (about the reference origin).
 *    5. Prints the new coordinates of all 8 vertices.
 *    6. Displays the original cuboid, the rotated cuboid and the
 *       X, Y, Z reference axes.
 *
 *  Compile on Linux with:
 *      g++ lab06.cpp -o lab06 -lGL -lGLU -lglut
 *
 *  Run:
 *      ./lab06
 *  -------------------------------------------------------------------------
 */

#include <iostream>
#include <cmath>
#include <GL/glut.h>

using namespace std;

// Number of vertices / edges of a cuboid
#define NUM_VERTS 8
#define NUM_EDGES 12

// Reference-frame origin and cuboid dimensions (from user)
float ox, oy, oz;     // Origin of the reference coordinate frame
float L, W, H;        // Length (X), Width (Y), Height (Z)

// Cuboid vertices: original and rotated
float orig[NUM_VERTS][3];
float rotated[NUM_VERTS][3];

// Edge list connecting vertex indices of a cuboid
int edges[NUM_EDGES][2] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 0}, // bottom face
    {4, 5}, {5, 6}, {6, 7}, {7, 4}, // top face
    {0, 4}, {1, 5}, {2, 6}, {3, 7}  // vertical edges
};

// Rotation angle in degrees (clockwise about +Y as seen from +Y)
const float ANGLE_DEG = 45.0f;

/*
 *  degToRad(float deg)
 *  -------------------------------------------------------------------
 *  Manual helper to convert degrees to radians.
 *  -------------------------------------------------------------------
 */
float degToRad(float deg)
{
    return deg * 3.14159265358979323846f / 180.0f;
}

/*
 *  generateCuboidVertices()
 *  -------------------------------------------------------------------
 *  Generates the 8 vertices of the cuboid with the given reference
 *  origin (ox, oy, oz) and dimensions L (X), W (Y), H (Z).
 *
 *      V0 (ox,      oy,      oz     )  bottom
 *      V1 (ox+L,    oy,      oz     )
 *      V2 (ox+L,    oy+W,    oz     )
 *      V3 (ox,      oy+W,    oz     )
 *      V4 (ox,      oy,      oz+H   )  top
 *      V5 (ox+L,    oy,      oz+H   )
 *      V6 (ox+L,    oy+W,    oz+H   )
 *      V7 (ox,      oy+W,    oz+H   )
 *  -------------------------------------------------------------------
 */
void generateCuboidVertices()
{
    orig[0][0] = ox;       orig[0][1] = oy;       orig[0][2] = oz;
    orig[1][0] = ox + L;   orig[1][1] = oy;       orig[1][2] = oz;
    orig[2][0] = ox + L;   orig[2][1] = oy + W;   orig[2][2] = oz;
    orig[3][0] = ox;       orig[3][1] = oy + W;   orig[3][2] = oz;
    orig[4][0] = ox;       orig[4][1] = oy;       orig[4][2] = oz + H;
    orig[5][0] = ox + L;   orig[5][1] = oy;       orig[5][2] = oz + H;
    orig[6][0] = ox + L;   orig[6][1] = oy + W;   orig[6][2] = oz + H;
    orig[7][0] = ox;       orig[7][1] = oy + W;   orig[7][2] = oz + H;
}

/*
 *  rotateYClockwise45()
 *  -------------------------------------------------------------------
 *  Manually rotates every vertex by 45 degrees CLOCKWISE about the
 *  Y-axis, using the reference origin as the rotation center.
 *
 *  Standard CCW rotation about Y by angle a:
 *      x' =  x*cos(a) + z*sin(a)
 *      y' =  y
 *      z' = -x*sin(a) + z*cos(a)
 *
 *  For CLOCKWISE rotation we substitute a = -45 deg, giving:
 *      x' =  x*cos(45) - z*sin(45)
 *      y' =  y
 *      z' =  x*sin(45) + z*cos(45)
 *
 *  (x, z) here are coordinates relative to the reference origin.
 *  -------------------------------------------------------------------
 */
void rotateYClockwise45()
{
    float a   = degToRad(ANGLE_DEG);
    float c   = cosf(a);
    float s   = sinf(a);

    for (int i = 0; i < NUM_VERTS; i++)
    {
        // Translate vertex so the reference origin becomes (0,0,0)
        float x = orig[i][0] - ox;
        float y = orig[i][1] - oy;
        float z = orig[i][2] - oz;

        // Apply the clockwise-about-Y rotation matrix manually
        float xr =  x * c - z * s;
        float yr =  y;
        float zr =  x * s + z * c;

        // Translate back to the reference origin
        rotated[i][0] = xr + ox;
        rotated[i][1] = yr + oy;
        rotated[i][2] = zr + oz;
    }
}

/*
 *  printResults()
 *  -------------------------------------------------------------------
 *  Prints the original and rotated vertex coordinates to the console.
 *  -------------------------------------------------------------------
 */
void printResults()
{
    cout << fixed;
    cout.precision(3);

    cout << "\n--- Original cuboid vertices ---" << endl;
    for (int i = 0; i < NUM_VERTS; i++)
        cout << "V" << i << " : ( " << orig[i][0] << ", "
             << orig[i][1] << ", " << orig[i][2] << " )" << endl;

    cout << "\n--- Vertices after 45 deg CLOCKWISE rotation about Y-axis ---" << endl;
    for (int i = 0; i < NUM_VERTS; i++)
        cout << "V" << i << "': ( " << rotated[i][0] << ", "
             << rotated[i][1] << ", " << rotated[i][2] << " )" << endl;
}

/*
 *  drawAxes()
 *  -------------------------------------------------------------------
 *  Draws the X (red), Y (green) and Z (blue) reference axes through
 *  the user-specified reference origin.
 *  -------------------------------------------------------------------
 */
void drawAxes()
{
    float ext = 300.0f; // visual length of the axes

    glLineWidth(2.0f);
    glBegin(GL_LINES);

    // X axis - red
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f(ox - ext, oy, oz);
    glVertex3f(ox + ext, oy, oz);

    // Y axis - green
    glColor3f(0.0, 1.0, 0.0);
    glVertex3f(ox, oy - ext, oz);
    glVertex3f(ox, oy + ext, oz);

    // Z axis - blue
    glColor3f(0.0, 0.0, 1.0);
    glVertex3f(ox, oy, oz - ext);
    glVertex3f(ox, oy, oz + ext);

    glEnd();
    glLineWidth(1.0f);
}

/*
 *  drawWireframe(float v[NUM_VERTS][3], float r, float g, float b)
 *  -------------------------------------------------------------------
 *  Draws the 12 edges of a cuboid given its 8 vertices, in the
 *  specified color.
 *  -------------------------------------------------------------------
 */
void drawWireframe(float v[NUM_VERTS][3], float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_LINES);
    for (int i = 0; i < NUM_EDGES; i++)
    {
        int a = edges[i][0];
        int c = edges[i][1];
        glVertex3f(v[a][0], v[a][1], v[a][2]);
        glVertex3f(v[c][0], v[c][1], v[c][2]);
    }
    glEnd();
}

/*
 *  drawVertices()
 *  -------------------------------------------------------------------
 *  Marks the 8 corners of a cuboid with points.
 *  -------------------------------------------------------------------
 */
void drawVertices(float v[NUM_VERTS][3], float r, float g, float b)
{
    glColor3f(r, g, b);
    glPointSize(5.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < NUM_VERTS; i++)
        glVertex3f(v[i][0], v[i][1], v[i][2]);
    glEnd();
    glPointSize(1.5f);
}

/*
 *  display()
 *  -------------------------------------------------------------------
 *  GLUT display callback: draws axes, the original cuboid (white)
 *  and the rotated cuboid (yellow).
 *  -------------------------------------------------------------------
 */
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Center of the cuboid and a view distance that scales with size
    float cx = ox + L / 2.0f;
    float cy = oy + W / 2.0f;
    float cz = oz + H / 2.0f;
    float maxDim = L;
    if (W > maxDim) maxDim = W;
    if (H > maxDim) maxDim = H;
    float d = 2.5f * maxDim + 200.0f;

    // Position the camera so the 3D scene is visible from an angle
    gluLookAt(cx + d, cy - d, cz + 0.8f * d, // eye
              cx, cy, cz,                    // center
              0.0, 1.0, 0.0);                // up

    drawAxes();

    // Original cuboid - white
    drawWireframe(orig, 1.0, 1.0, 1.0);
    drawVertices(orig, 1.0, 1.0, 1.0);

    // Rotated cuboid - yellow
    drawWireframe(rotated, 1.0, 1.0, 0.0);
    drawVertices(rotated, 1.0, 1.0, 0.0);

    glFlush();
}

/*
 *  init()
 *  -------------------------------------------------------------------
 *  Initializes the OpenGL state: background, projection and depth test.
 *  -------------------------------------------------------------------
 */
void init()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);

    // Enable depth testing so the 3D wireframes overlap correctly
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Perspective projection for a proper 3D view
    glFrustum(-2.0, 2.0, -1.5, 1.5, 2.0, 100000.0);
}

/*
 *  main(int argc, char** argv)
 *  -------------------------------------------------------------------
 *  Program entry point: reads input, performs the transformation and
 *  starts the GLUT rendering loop.
 *  -------------------------------------------------------------------
 */
int main(int argc, char **argv)
{
    cout << "3D Transformation of a Cuboid - 45 deg Clockwise Rotation about Y-axis" << endl;

    cout << "Enter reference-frame origin (x y z): ";
    cin >> ox >> oy >> oz;

    cout << "Enter length (X), width (Y), height (Z): ";
    cin >> L >> W >> H;

    if (L <= 0.0f || W <= 0.0f || H <= 0.0f)
    {
        cout << "Error: Length, width and height must be positive." << endl;
        return 1;
    }

    // Step 3: generate vertices
    generateCuboidVertices();

    // Step 4: rotate manually by 45 deg clockwise about Y-axis
    rotateYClockwise45();

    // Step 5: print new coordinates
    printResults();

    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 700);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Lab 06 - 3D Transformation: Cuboid rotated 45 deg CW about Y-axis");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
