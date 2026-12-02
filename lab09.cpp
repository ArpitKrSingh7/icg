// Lab 09 - Sutherland-Hodgman polygon clipping
// g++ lab09.cpp -o lab09 -lGL -lGLU -lglut

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <GL/glut.h>

using namespace std;

struct Point {
    double x, y;
};

double w_xmin = 150, w_ymin = 100, w_xmax = 450, w_ymax = 300;

// Give the vertices in order around the polygon.
vector<Point> original = {{80, 200}, {300, 50}, {550, 200}, {300, 380}};
vector<Point> clipped;

vector<Point> sutherlandHodgman(const vector<Point>& polygon) {
    vector<Point> result = polygon;

    // Clip against left, right, bottom and top, one at a time.
    for (int side = 0; side < 4; side++) {
        int n = result.size();
        if (n == 0) break;
        vector<Point> temp;

        for (int i = 0; i < n; i++) {
            Point a = result[i];
            Point b = result[(i + 1) % n];
            bool aInside, bInside;
            double limit;

            if (side == 0) {
                limit = w_xmin;
                aInside = a.x >= limit;
                bInside = b.x >= limit;
            } else if (side == 1) {
                limit = w_xmax;
                aInside = a.x <= limit;
                bInside = b.x <= limit;
            } else if (side == 2) {
                limit = w_ymin;
                aInside = a.y >= limit;
                bInside = b.y >= limit;
            } else {
                limit = w_ymax;
                aInside = a.y <= limit;
                bInside = b.y <= limit;
            }

            // When one end is inside and the other is outside,
            // calculate where the edge crosses the boundary.
            if (aInside != bInside) {
                Point p;
                if (side < 2) {
                    p.x = limit;
                    p.y = a.y + (b.y - a.y) * (limit - a.x) / (b.x - a.x);
                } else {
                    p.y = limit;
                    p.x = a.x + (b.x - a.x) * (limit - a.y) / (b.y - a.y);
                }
                temp.push_back(p);
            }

            // Inside to inside: keep b. Outside to inside: keep p and b.
            // Inside to outside: keep p. Outside to outside: keep nothing.
            if (bInside) temp.push_back(b);
        }

        // Remove adjacent duplicates caused by a vertex on a boundary.
        result.clear();
        int count = temp.size();
        for (int i = 0; i < count; i++) {
            Point previous = temp[(i + count - 1) % count];
            if (count == 1 || temp[i].x != previous.x || temp[i].y != previous.y)
                result.push_back(temp[i]);
        }
        if (result.empty() && count > 0) result.push_back(temp[0]);
    }

    return result;
}

void printResults() {
    cout << fixed << setprecision(2);
    cout << "Sutherland-Hodgman Polygon Clipping\n";
    cout << "Clipping window: (" << w_xmin << ", " << w_ymin << ") to ("
         << w_xmax << ", " << w_ymax << ")\n";

    cout << "\nOriginal polygon vertices:\n";
    for (size_t i = 0; i < original.size(); i++)
        cout << "P" << i + 1 << ": (" << original[i].x << ", " << original[i].y << ")\n";

    cout << "\nFinal clipped polygon vertices (" << clipped.size() << "):\n";
    if (clipped.empty())
        cout << "Polygon is completely outside the clipping window.\n";
    else
        for (size_t i = 0; i < clipped.size(); i++)
            cout << "V" << i + 1 << ": (" << clipped[i].x << ", " << clipped[i].y << ")\n";

    cout << "\nWhite = Window, Red = Original, Green = Clipped\n" << flush;
}

void renderText(double x, double y, const string& text) {
    glRasterPos2d(x, y);
    for (size_t i = 0; i < text.size(); i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
}

void drawPolygon(const vector<Point>& polygon, GLenum mode) {
    if (polygon.empty()) return;
    glBegin(mode);
    for (size_t i = 0; i < polygon.size(); i++)
        glVertex2d(polygon[i].x, polygon[i].y);
    glEnd();
}

void myDisplay() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glColor3f(1, 1, 1);
    renderText(110, 445, "Sutherland-Hodgman Polygon Clipping");
    renderText(30, 405, "White = Window");
    glColor3f(1, 0.25f, 0.25f);
    renderText(245, 405, "Red = Original");
    glColor3f(0, 1, 0);
    renderText(445, 405, "Green = Clipped");

    glColor3f(1, 1, 1);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2d(w_xmin, w_ymin); glVertex2d(w_xmax, w_ymin);
    glVertex2d(w_xmax, w_ymax); glVertex2d(w_xmin, w_ymax);
    glEnd();
    renderText(130, 78, "(150, 100)");
    renderText(455, 310, "(450, 300)");

    glColor3f(1, 0.25f, 0.25f);
    glLineWidth(2);
    drawPolygon(original, GL_LINE_LOOP);
    glPointSize(6);
    drawPolygon(original, GL_POINTS);

    glColor3f(0, 1, 0);
    glLineWidth(4);
    drawPolygon(clipped, GL_LINE_LOOP);
    glPointSize(8);
    drawPolygon(clipped, GL_POINTS);

    for (size_t i = 0; i < clipped.size(); i++) {
        Point p = clipped[i];
        renderText(p.x + (p.x < 300 ? 10 : -30),
                   p.y + (p.y < 200 ? 12 : -22), "V" + to_string(i + 1));
    }
    if (clipped.empty()) renderText(210, 200, "Outside window");

    glColor3f(1, 1, 1);
    renderText(80, 20, "Final vertex coordinates are printed in the console.");
    glLineWidth(1);
    glFlush();
}

void myReshape(int w, int h) {
    if (w <= 0 || h <= 0) return;
    int vw = w, vh = w * 480 / 650;
    if (vh > h) { vh = h; vw = h * 650 / 480; }
    glViewport((w - vw) / 2, (h - vh) / 2, vw, vh);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 650, 0, 480);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
    clipped = sutherlandHodgman(original);
    printResults();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 665);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Lab 09 - Sutherland-Hodgman Polygon Clipping");
    glClearColor(0, 0, 0, 1);
    glutDisplayFunc(myDisplay);
    glutReshapeFunc(myReshape);
    glutMainLoop();
    return 0;
}
