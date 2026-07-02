#include "model.h"
#include <cmath>

static inline float Z(float z) { return -z; }

const float AXIS_LEN = 80.0f;

void drawAxis() {
    glDisable(GL_LIGHTING);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(1, 0, 0);
    glVertex3f(0, 0, 0); glVertex3f(AXIS_LEN, 0, 0);
    glColor3f(0, 1, 0);
    glVertex3f(0, 0, 0); glVertex3f(0, AXIS_LEN, 0);
    glColor3f(0, 0, 1);
    glVertex3f(0, 0, 0); glVertex3f(0, 0, Z(AXIS_LEN));
    glEnd();
    glPointSize(6);
    glBegin(GL_POINTS);
    glColor3f(1, 0, 0); glVertex3f(AXIS_LEN, 0, 0);
    glColor3f(0, 1, 0); glVertex3f(0, AXIS_LEN, 0);
    glColor3f(0, 0, 1); glVertex3f(0, 0, Z(AXIS_LEN));
    glEnd();
    glColor3f(1, 1, 0);
    glPointSize(10);
    glBegin(GL_POINTS);
    glVertex3f(0, 0, 0);
    glEnd();
    glPointSize(1);
    glEnable(GL_LIGHTING);
}

static void drawBlock1() {
    float x0 = 0, x1 = 17;
    float y0 = 0, y1 = 37;
    float z0 = Z(0), z1 = Z(37);
    float midZ = Z(18.5f), vBot = 27.0f;

    // Front face (Z = 0)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    glEnd();

    // Back face (Z = -37)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1);
    glEnd();

    // Left face (X = 0) - Pentagon due to V-notch
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex3f(x0, y0, z0);
    glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1);
    glVertex3f(x0, vBot, midZ);
    glVertex3f(x0, y1, z0);
    glEnd();

    // Bottom face (Y = 0)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();

    // Right face above Y=17 (X = 17) - Pentagon due to V-notch
    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex3f(x1, 17.0f, z0);
    glVertex3f(x1, 17.0f, z1);
    glVertex3f(x1, y1, z1);
    glVertex3f(x1, vBot, midZ);
    glVertex3f(x1, y1, z0);
    glEnd();

    // Top sloped face 1 (Z = 0 to Z = -18.5)
    glNormal3f(0.0f, 0.8797f, -0.4755f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    glVertex3f(x1, vBot, midZ); glVertex3f(x0, vBot, midZ);
    glEnd();

    // Top sloped face 2 (Z = -18.5 to Z = -37)
    glNormal3f(0.0f, 0.8797f, 0.4755f);
    glBegin(GL_QUADS);
    glVertex3f(x0, vBot, midZ); glVertex3f(x1, vBot, midZ);
    glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    glEnd();
}

static void drawBlock2() {
    float x0 = 17, x1 = 34;
    float y0 = 0, y1 = 17;
    float z0 = Z(0), z1 = Z(37);

    // Front face (Z = 0)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    glEnd();

    // Back face (Z = -37)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1);
    glEnd();

    // Bottom face (Y = 0)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();

    // Top face (Y = 17)
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    glEnd();
}

static void drawBlock3() {
    float x0 = 34, x1 = 51;
    float y0 = 0, y1 = 27;
    float z0 = Z(0), z1 = Z(37);

    // Front face (Z = 0)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    glEnd();

    // Back face (Z = -37)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1);
    glEnd();

    // Bottom face (Y = 0)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();

    // Top face (Y = 27)
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    glEnd();

    // Left face upper (step Y=17 to Y=27, X = 34)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, 17.0f, z0); glVertex3f(x0, 17.0f, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
    glEnd();
}

static void drawBlock4() {
    float x0 = 51, x1 = 70;
    float y0 = 0;
    float yFront = 37, yBack = 27;
    float z0 = Z(0), z1 = Z(37);

    // Front face (Z = 0)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, yFront, z0); glVertex3f(x0, yFront, z0);
    glEnd();

    // Back face (Z = -37)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glVertex3f(x0, yBack, z1); glVertex3f(x1, yBack, z1);
    glEnd();

    // Bottom face (Y = 0)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();

    // Right face (X = 70) - Trapezoidal
    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, y0, z0); glVertex3f(x1, y0, z1);
    glVertex3f(x1, yBack, z1); glVertex3f(x1, yFront, z0);
    glEnd();

    // Left face visible above Y=27 (X = 51) - Triangular
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex3f(x0, 27.0f, z0);
    glVertex3f(x0, yFront, z0);
    glVertex3f(x0, yBack, z1);
    glEnd();

    // Top ramp surface (slopes down from Y=37 at Z=0 to Y=27 at Z=-37)
    glNormal3f(0.0f, 0.9654f, -0.2609f);
    glBegin(GL_QUADS);
    glVertex3f(x0, yFront, z0);
    glVertex3f(x1, yFront, z0);
    glVertex3f(x1, yBack, z1);
    glVertex3f(x0, yBack, z1);
    glEnd();
}

void drawModel(bool wireframe) {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    if (wireframe) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDisable(GL_LIGHTING);
    }

    glColor3f(0.7f, 0.7f, 0.9f); drawBlock1();
    glColor3f(0.6f, 0.8f, 0.6f); drawBlock2();
    glColor3f(0.8f, 0.7f, 0.5f); drawBlock3();
    glColor3f(0.8f, 0.5f, 0.5f); drawBlock4();

    if (wireframe) glEnable(GL_LIGHTING);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}
