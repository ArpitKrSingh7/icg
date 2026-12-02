// Q5 - Binary tree
// The 15 nodes are circles drawn with the midpoint algorithm. The 14
// branches are Bresenham lines that stop at the circle boundaries.
#include <GL/glut.h>
#include <cstdlib>
#include <cmath>
#include <string>

const int NODE_COUNT = 15;
const int RADIUS = 24;

struct Node {
    int x;
    int y;
};

// Coordinates are generated from the complete-tree child-index rule.
Node tree[NODE_COUNT];

void placeSubtree(int index, int centerX, int y, int branchSpan) {
    tree[index].x = centerX;
    tree[index].y = y;

    int leftChild = 2 * index + 1;
    int rightChild = leftChild + 1;
    if (leftChild < NODE_COUNT) {
        placeSubtree(leftChild, centerX - branchSpan / 2, y - 125,
                     branchSpan / 2);
        placeSubtree(rightChild, centerX + branchSpan / 2, y - 125,
                     branchSpan / 2);
    }
}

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

void drawBranch(int parent, int child) {
    int dx = tree[child].x - tree[parent].x;
    int dy = tree[child].y - tree[parent].y;
    double distance = sqrt(static_cast<double>(dx * dx + dy * dy));

    // Shift both ends by one radius so the line touches, not crosses, a node.
    double shiftX = RADIUS * dx / distance;
    double shiftY = RADIUS * dy / distance;

    int x0 = static_cast<int>(round(tree[parent].x + shiftX));
    int y0 = static_cast<int>(round(tree[parent].y + shiftY));
    int x1 = static_cast<int>(round(tree[child].x - shiftX));
    int y1 = static_cast<int>(round(tree[child].y - shiftY));

    bresLine(x0, y0, x1, y1);
}

void textAt(int x, int y, const char* value) {
    glRasterPos2i(x, y);
    for (int i = 0; value[i] != '\0'; ++i) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, value[i]);
    }
}

void centeredText(int x, int y, const char* value) {
    int width = 0;
    for (int i = 0; value[i] != '\0'; ++i) {
        width += glutBitmapWidth(GLUT_BITMAP_HELVETICA_12, value[i]);
    }
    textAt(x - width / 2, y, value);
}

int levelOf(int index) {
    int level = 0;
    while (index > 0) {
        index = (index - 1) / 2;
        ++level;
    }
    return level;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.24f, 0.30f, 0.31f);

    // The first seven nodes are the internal nodes of the complete tree.
    for (int parent = 0; parent < 7; ++parent) {
        drawBranch(parent, 2 * parent + 1);
        drawBranch(parent, 2 * parent + 2);
    }

    const float levelColors[4][3] = {
        {0.12f, 0.30f, 0.23f}, {0.16f, 0.42f, 0.34f},
        {0.17f, 0.50f, 0.47f}, {0.18f, 0.41f, 0.58f}
    };
    for (int i = 0; i < NODE_COUNT; ++i) {
        int level = levelOf(i);
        glColor3fv(levelColors[level]);
        midCircle(tree[i].x, tree[i].y, RADIUS);
        std::string label = std::to_string(i + 1);
        glColor3f(0.11f, 0.17f, 0.18f);
        centeredText(tree[i].x, tree[i].y - 4, label.c_str());
    }

    glColor3f(0.28f, 0.34f, 0.35f);
    textAt(8, 490, "Level 0");
    textAt(8, 365, "Level 1");
    textAt(8, 240, "Level 2");
    textAt(8, 115, "Level 3");

    glFlush();
}

void onKey(unsigned char key, int, int) {
    if (key == 27 || key == 'q' || key == 'Q') {
        exit(0);
    }
}

void init() {
    glClearColor(0.99f, 0.98f, 0.90f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 900.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glPointSize(2.0f);
}

int main(int argc, char** argv) {
    placeSubtree(0, 450, 495, 400);
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutInitWindowPosition(110, 70);
    glutCreateWindow("Binary Tree - Computer Graphics Assignment");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(onKey);
    glutMainLoop();
    return 0;
}
