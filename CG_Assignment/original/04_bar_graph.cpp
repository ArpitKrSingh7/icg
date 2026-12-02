// Q4 - Bar graph
// The axes, the grid and the bars are made from Bresenham lines. The bar
// heights come from the values entered before the window opens.
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

const int MAX_BARS = 8;
int barCount = 4;
string labels[MAX_BARS] = {"Fiction", "Science", "History", "Poetry"};
int values[MAX_BARS] = {42, 68, 35, 24};
int axisMaximum = 100;

void line(int x0, int y0, int x1, int y1) {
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

void rectangle(int left, int bottom, int right, int top) {
    line(left, bottom, right, bottom);
    line(right, bottom, right, top);
    line(right, top, left, top);
    line(left, top, left, bottom);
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

void smallText(int x, int y, const char* text) {
    glRasterPos2i(x, y);
    for (int i = 0; text[i] != '\0'; ++i) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, text[i]);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    const int axisX = 150;
    const int axisTop = 500;
    const int axisBottom = 100;
    const int axisRight = 850;
    const int plotHeight = axisTop - axisBottom;
    const int slotWidth = (axisRight - axisX) / barCount;

    // Five equal divisions make the scale easy to read for any input size.
    glColor3f(0.78f, 0.83f, 0.86f);
    for (int i = 1; i <= 5; ++i) {
        int y = axisBottom + i * plotHeight / 5;
        line(axisX, y, axisRight, y);
    }

    // The two axes and their tick marks.
    glColor3f(0.10f, 0.12f, 0.16f);
    line(axisX, axisBottom, axisX, axisTop);
    line(axisX, axisBottom, axisRight, axisBottom);
    const int tickStep = axisMaximum / 5;
    for (int i = 0; i <= 5; ++i) {
        int y = axisBottom + i * plotHeight / 5;
        line(axisX - 6, y, axisX, y);
        string tick = to_string(i * tickStep);
        centeredText(axisX - 45, y - 6, tick.c_str());
    }

    const float barColors[5][3] = {
        {0.18f, 0.53f, 0.68f}, {0.82f, 0.43f, 0.25f},
        {0.39f, 0.61f, 0.38f}, {0.62f, 0.46f, 0.72f},
        {0.78f, 0.64f, 0.25f}
    };
    for (int i = 0; i < barCount; ++i) {
        int centerX = axisX + slotWidth * i + slotWidth / 2;
        int wideBar = slotWidth * 2 / 3;
        int barLeft = centerX - wideBar / 2;
        int barRight = centerX + wideBar / 2;
        int barTop = axisBottom + static_cast<int>(
            static_cast<double>(values[i]) * plotHeight / axisMaximum + 0.5);

        // Fill the bar with horizontal lines, then outline it.
        glColor3fv(barColors[i % 5]);
        for (int y = axisBottom + 1; y < barTop; ++y) {
            line(barLeft + 1, y, barRight - 1, y);
        }

        glColor3f(0.10f, 0.18f, 0.25f);
        rectangle(barLeft, axisBottom, barRight, barTop);
        centeredText(centerX, axisBottom - 30, labels[i].c_str());

        string value = to_string(values[i]);
        centeredText(centerX, barTop + 10, value.c_str());
    }

    glColor3f(0.10f, 0.12f, 0.16f);
    smallText(28, 320, "Count");
    centeredText(500, 40, "Genre");
    centeredText(500, 550, "Books borrowed by genre");

    glFlush();
}

bool readInt(int& value, int maximum) {
    string token;
    if (!(cin >> token)) {
        return false;
    }

    value = 0;
    for (int i = 0; i < static_cast<int>(token.size()); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        value = value * 10 + (token[i] - '0');
        if (value > maximum) {
            return false;
        }
    }
    return true;
}

bool askForData() {
    cout << "Bar graph: 0 for the sample, or 1-8 for your own categories: ";
    int count;
    if (!readInt(count, MAX_BARS)) {
        cerr << "Please enter a whole number between 0 and 8.\n";
        return false;
    }
    if (count == 0) {
        return true;
    }

    barCount = count;
    int largest = 0;
    for (int i = 0; i < barCount; ++i) {
        cout << "Bar " << i + 1 << " label (one word, up to 8 letters): ";
        if (!(cin >> labels[i]) || labels[i].size() > 8) {
            cerr << "The label must be one word of at most 8 letters.\n";
            return false;
        }

        cout << "Value (whole number from 0 to 1000000): ";
        if (!readInt(values[i], 1000000)) {
            cerr << "Invalid value.\n";
            return false;
        }
        if (values[i] > largest) {
            largest = values[i];
        }
    }

    // Choose a readable 1, 2, 5 or 10 step scale above the largest value.
    if (largest == 0) {
        axisMaximum = 5;
    } else {
        double magnitude = pow(10.0, floor(log10(static_cast<double>(largest))));
        double leading = largest / magnitude;
        double roundedLeading = (leading <= 1.0) ? 1.0 :
                                (leading <= 2.0) ? 2.0 :
                                (leading <= 5.0) ? 5.0 : 10.0;
        axisMaximum = static_cast<int>(roundedLeading * magnitude + 0.5);
        if (axisMaximum < 5) axisMaximum = 5;
    }
    return true;
}

void onKey(unsigned char key, int, int) {
    if (key == 27 || key == 'q' || key == 'Q') {
        exit(0);
    }
}

void init() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 900.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glPointSize(2.0f);
}

int main(int argc, char** argv) {
    if (!askForData()) {
        return 1;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutInitWindowPosition(90, 60);
    glutCreateWindow("Bar Graph - Computer Graphics Assignment");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(onKey);
    glutMainLoop();
    return 0;
}
