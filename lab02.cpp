#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

// ---------- Filters: control which pixels of a circle get plotted ----------
bool drawTop = true, drawBottom = true, drawLeft = true, drawRight = true;
int clipMinX = INT_MIN, clipMaxX = INT_MAX, clipMinY = INT_MIN, clipMaxY = INT_MAX;

void resetCircleFilter()
{
    drawTop = drawBottom = drawLeft = drawRight = true;
    clipMinX = clipMinY = INT_MIN;
    clipMaxX = clipMaxY = INT_MAX;
}

void plotPixel(int px, int py, int cx, int cy)
{
    if (px < cx && !drawLeft)   return;
    if (px > cx && !drawRight)  return;
    if (py < cy && !drawBottom) return;
    if (py > cy && !drawTop)    return;
    if (px < clipMinX || px > clipMaxX || py < clipMinY || py > clipMaxY) return;
    glVertex2i(px, py);
}

// 8-way symmetry points of the midpoint circle
void circlePoints(int cx, int cy, int x, int y)
{
    plotPixel(cx + x, cy + y, cx, cy);
    plotPixel(cx - x, cy + y, cx, cy);
    plotPixel(cx + x, cy - y, cx, cy);
    plotPixel(cx - x, cy - y, cx, cy);
    plotPixel(cx + y, cy + x, cx, cy);
    plotPixel(cx - y, cy + x, cx, cy);
    plotPixel(cx + y, cy - x, cx, cy);
    plotPixel(cx - y, cy - x, cx, cy);
}

// Horizontal spans between symmetric points (for solid filling)
void fillSpans(int cx, int cy, int x, int y)
{
    for (int px = cx - x; px <= cx + x; px++)
    {
        plotPixel(px, cy + y, cx, cy);
        plotPixel(px, cy - y, cx, cy);
    }
    for (int px = cx - y; px <= cx + y; px++)
    {
        plotPixel(px, cy + x, cx, cy);
        plotPixel(px, cy - x, cx, cy);
    }
}

// ---------- Midpoint Circle Drawing Algorithm ----------
void midpointCircle(int cx, int cy, int r, bool fill)
{
    int x = 0, y = r;
    int p = 1 - r; // initial decision parameter

    if (fill) fillSpans(cx, cy, x, y);
    else      circlePoints(cx, cy, x, y);

    while (x < y)
    {
        x++;
        if (p < 0)
            p = p + 2 * x + 1;          // move East
        else
        {
            y--;
            p = p + 2 * (x - y) + 1;    // move South-East
        }
        if (fill) fillSpans(cx, cy, x, y);
        else      circlePoints(cx, cy, x, y);
    }
}

void drawCircleMidpoint(int cx, int cy, int r) { midpointCircle(cx, cy, r, false); }
void fillCircleMidpoint(int cx, int cy, int r) { midpointCircle(cx, cy, r, true); }

// Filled rectangles made only from horizontal straight lines.  This function
// is called inside GL_POINTS, so no OpenGL polygon primitive is used.
void drawRect(int x1, int y1, int x2, int y2)
{
    if (x1 > x2) swap(x1, x2);
    if (y1 > y2) swap(y1, y2);
    for (int y = y1; y <= y2; ++y)
        for (int x = x1; x <= x2; ++x)
            glVertex2i(x, y);
}

// The slanted road marking is also filled with horizontal line segments.
void drawSlantedStrip(int bottomLeft, int bottomRight,
                      int topLeft, int topRight, int y1, int y2)
{
    for (int y = y1; y <= y2; ++y)
    {
        double t = (y2 == y1) ? 0.0 : double(y - y1) / double(y2 - y1);
        int left = lround(bottomLeft + t * (topLeft - bottomLeft));
        int right = lround(bottomRight + t * (topRight - bottomRight));
        for (int x = left; x <= right; ++x) glVertex2i(x, y);
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    resetCircleFilter();

    // Every filled straight-edged part is rasterized as horizontal lines.
    glBegin(GL_POINTS);

    // Road (the white gaps on the left form the zebra crossing)
    glColor3d(157 / 255.0, 133 / 255.0, 107 / 255.0); // tan
    drawRect(0, 2, 528, 98);
    glColor3d(1, 1, 1);
    drawRect(0, 88, 94, 91);
    drawRect(0, 67, 94, 79);
    drawRect(0, 37, 94, 51);
    drawRect(0, 3, 94, 16);
    drawRect(144, 67, 528, 76);

    // Slanted white lane marking
    drawSlantedStrip(92, 112, 112, 130, 0, 98);

    // Traffic light pole, arm, housing
    glColor3d(160 / 255.0, 160 / 255.0, 160 / 255.0); // gray
    drawRect(49, 2, 65, 403);
    drawRect(64, 367, 84, 385);
    drawRect(86, 349, 214, 404);
    drawRect(79, 356, 221, 397);

    // Car body
    glColor3d(227 / 255.0, 1 / 255.0, 21 / 255.0);
    drawRect(205, 57, 410, 131);

    // =============== Round parts (Midpoint Circle Algorithm) ===============

    // Rounded corners of the traffic-light housing
    glColor3d(160 / 255.0, 160 / 255.0, 160 / 255.0);
    fillCircleMidpoint(86, 356, 7);
    fillCircleMidpoint(214, 356, 7);
    fillCircleMidpoint(86, 397, 7);
    fillCircleMidpoint(214, 397, 7);

    // Traffic lights
    glColor3d(0, 161 / 255.0, 153 / 255.0);       // teal
    fillCircleMidpoint(105, 376, 19);
    glColor3d(1, 1, 1);
    drawCircleMidpoint(105, 376, 20);
    glColor3d(247 / 255.0, 181 / 255.0, 43 / 255.0); // amber
    fillCircleMidpoint(150, 376, 19);
    glColor3d(1, 1, 1);
    drawCircleMidpoint(150, 376, 20);
    glColor3d(228 / 255.0, 1 / 255.0, 10 / 255.0);   // red
    fillCircleMidpoint(195, 376, 19);
    glColor3d(1, 1, 1);
    drawCircleMidpoint(195, 376, 20);

    // Car: rounded front (left half), rounded rear (right half), roof dome (top half)
    glColor3d(227 / 255.0, 1 / 255.0, 21 / 255.0);
    drawRight = false;                 // left semicircle
    fillCircleMidpoint(205, 94, 37);
    drawLeft = false; drawRight = true; // right semicircle
    clipMaxX = 434;
    fillCircleMidpoint(410, 94, 37);
    drawLeft = true; drawBottom = false; // top semicircle
    clipMaxX = INT_MAX;
    clipMinY = 131;
    fillCircleMidpoint(313, 101, 93);

    // Windows: white border with cyan glass and a white centre divider
    glColor3d(1, 1, 1);
    clipMinX = 232; clipMaxX = 394; clipMinY = 132;
    fillCircleMidpoint(313, 101, 83);
    glColor3d(0, 177 / 255.0, 211 / 255.0);
    clipMinX = 240; clipMaxX = 386; clipMinY = 137;
    fillCircleMidpoint(313, 101, 78);
    resetCircleFilter();

    glColor3d(1, 1, 1);
    drawRect(309, 131, 324, 184);
    glColor3d(227 / 255.0, 1 / 255.0, 21 / 255.0);
    drawRect(313, 131, 320, 184);
    drawRect(205, 57, 410, 131);
    // Headlight (white with yellow right half)
    glColor3d(1, 1, 1);
    fillCircleMidpoint(196, 102, 11);
    glColor3d(253 / 255.0, 207 / 255.0, 2 / 255.0);
    drawLeft = false;                  // yellow right half
    fillCircleMidpoint(198, 102, 8);
    resetCircleFilter();

    // Rear light (yellow, clipped flush with rear edge)
    clipMaxX = 434;
    fillCircleMidpoint(429, 102, 8);
    resetCircleFilter();

    // Wheels: dark tire, light rim, gray hub
    glColor3d(87 / 255.0, 87 / 255.0, 87 / 255.0);
    fillCircleMidpoint(238, 57, 26);
    fillCircleMidpoint(377, 57, 26);
    glColor3d(55 / 255.0, 55 / 255.0, 55 / 255.0);
    drawCircleMidpoint(238, 57, 26);
    drawCircleMidpoint(377, 57, 26);
    glColor3d(216 / 255.0, 216 / 255.0, 216 / 255.0);
    fillCircleMidpoint(238, 57, 15);
    fillCircleMidpoint(377, 57, 15);
    glColor3d(113 / 255.0, 113 / 255.0, 113 / 255.0);
    fillCircleMidpoint(238, 57, 8);
    fillCircleMidpoint(377, 57, 8);

    glEnd();

    glFlush();
}

void init()
{
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 528, 0, 427);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(528, 427);
    glutInitWindowPosition(1150, 150);

    glutCreateWindow("Lab02 - Car at Traffic Light");
    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
