// Q2 - Hierarchy of books
// Boxes and connectors are drawn with the DDA line algorithm. Text is
// added with GLUT bitmap fonts.
#include <GL/glut.h>
#include <cstdlib>

void ddaLine(int x0, int y0, int x1, int y1) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);
    if (steps == 0) {
        steps = 1;
    }

    float xIncrement = dx / static_cast<float>(steps);
    float yIncrement = dy / static_cast<float>(steps);
    float x = x0;
    float y = y0;

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; ++i) {
        glVertex2i(static_cast<int>(x + 0.5f), static_cast<int>(y + 0.5f));
        x += xIncrement;
        y += yIncrement;
    }
    glEnd();
}

void rect(int left, int bottom, int right, int top) {
    ddaLine(left, bottom, right, bottom);
    ddaLine(right, bottom, right, top);
    ddaLine(right, top, left, top);
    ddaLine(left, top, left, bottom);
}

void textAt(int x, int y, const char* text) {
    glRasterPos2i(x, y);
    for (int i = 0; text[i] != '\0'; ++i) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

void centeredText(int centerX, int y, const char* text) {
    int width = 0;
    for (int i = 0; text[i] != '\0'; ++i) {
        width += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
    textAt(centerX - width / 2, y, text);
}

struct BookBox {
    int left, bottom, right, top;
    const char* label;
    int parent;
    int level;
};

// Parent indices describe the hierarchy; the boxes hold only their layout.
const BookBox boxes[] = {
    {325, 510, 475, 550, "Books", -1, 0},
    {325, 430, 475, 470, "Programming", 0, 1},
    {120, 300, 270, 340, "Databases", 1, 2},
    {525, 300, 675, 340, "Languages", 1, 2},
    {365, 165, 515, 205, "Java", 3, 3},
    {625, 165, 775, 205, "Python", 3, 3}
};
const int BOX_COUNT = sizeof(boxes) / sizeof(boxes[0]);

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Each child connector is calculated from its parent's and child's boxes.
    glColor3f(0.38f, 0.31f, 0.22f);
    for (int i = 1; i < BOX_COUNT; ++i) {
        const BookBox& child = boxes[i];
        const BookBox& parent = boxes[child.parent];
        int parentCenter = (parent.left + parent.right) / 2;
        int childCenter = (child.left + child.right) / 2;
        ddaLine(parentCenter, parent.bottom, childCenter, child.top);
    }

    const float levelColors[4][3] = {
        {0.18f, 0.31f, 0.49f}, {0.19f, 0.43f, 0.48f},
        {0.43f, 0.38f, 0.22f}, {0.49f, 0.29f, 0.24f}
    };
    for (int i = 0; i < BOX_COUNT; ++i) {
        const BookBox& box = boxes[i];
        glColor3fv(levelColors[box.level]);
        rect(box.left, box.bottom, box.right, box.top);
        glColor3f(0.14f, 0.15f, 0.16f);
        centeredText((box.left + box.right) / 2,
                     (box.bottom + box.top) / 2 - 6, box.label);
    }

    glFlush();
}

void onKey(unsigned char key, int, int) {
    if (key == 27 || key == 'q' || key == 'Q') {
        exit(0);
    }
}

void init() {
    glClearColor(0.99f, 0.97f, 0.91f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glPointSize(2.0f);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 70);
    glutCreateWindow("Books Hierarchy - Computer Graphics");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(onKey);
    glutMainLoop();
    return 0;
}
