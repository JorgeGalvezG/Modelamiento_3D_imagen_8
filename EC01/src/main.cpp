#include <GL/gl.h>
#include <GL/glu.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <algorithm>

static float rotX = 20.0f, rotY = -30.0f;
static float panX = 0.0f, panY = 0.0f;
static float zoom = 1.0f;
static bool wireframe = false;
static double lastMouseX = 0, lastMouseY = 0;
static bool dragging = false;
static int winW = 800, winH = 600;

const float AXIS_LEN = 80.0f;

// Model center (used as rotation pivot)
const float CENTER_X = 35.0f, CENTER_Y = 12.0f, CENTER_Z = -18.5f;

static inline float Z(float z) { return -z; }


static void drawAxis() {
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

static void drawModel() {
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

static void display() {
    glClearColor(0.15f, 0.15f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)winW / winH, 1.0, 500.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Light in world space (before view/model transforms)
    GLfloat lightPos[] = { 35.0f, 80.0f, 100.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    GLfloat ambient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    GLfloat diffuse[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    float dist = 180.0f / zoom;
    gluLookAt(35, 25, dist, CENTER_X, CENTER_Y, CENTER_Z, 0, 1, 0);

    // Pan
    glTranslatef(panX, panY, 0);

    // Rotate around model center
    glTranslatef(CENTER_X, CENTER_Y, CENTER_Z);
    glRotatef(rotX, 1, 0, 0);
    glRotatef(rotY, 0, 1, 0);
    glTranslatef(-CENTER_X, -CENTER_Y, -CENTER_Z);

    drawAxis();
    drawModel();
}

static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            break;
        case GLFW_KEY_UP:    rotX = std::min(rotX + 5, 89.0f); break;
        case GLFW_KEY_DOWN:  rotX = std::max(rotX - 5, -89.0f); break;
        case GLFW_KEY_LEFT:  rotY -= 5; break;
        case GLFW_KEY_RIGHT: rotY += 5; break;
        case GLFW_KEY_W: wireframe = !wireframe; break;
        case GLFW_KEY_R:
            rotX = 20; rotY = -30; panX = 0; panY = 0; zoom = 1.0f;
            break;
        case GLFW_KEY_A: panX -= 2; break;
        case GLFW_KEY_D: panX += 2; break;
        case GLFW_KEY_S: panY -= 2; break;
        case GLFW_KEY_E: panY += 2; break;
        case GLFW_KEY_EQUAL:
        case GLFW_KEY_KP_ADD:
            zoom = std::min(zoom * 1.1f, 10.0f);
            break;
        case GLFW_KEY_MINUS:
        case GLFW_KEY_KP_SUBTRACT:
            zoom = std::max(zoom / 1.1f, 0.1f);
            break;
        default: break;
        }
    }
}

static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            dragging = true;
            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
        } else {
            dragging = false;
        }
    }
}

static void mousePosCallback(GLFWwindow* window, double xpos, double ypos) {
    if (dragging) {
        double dx = xpos - lastMouseX;
        double dy = ypos - lastMouseY;
        rotY += (float)dx * 0.5f;
        rotX += (float)dy * 0.5f;
        rotX = std::max(-89.0f, std::min(89.0f, rotX));
        lastMouseX = xpos;
        lastMouseY = ypos;
    }
}

static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    if (yoffset > 0) zoom = std::min(zoom * 1.1f, 10.0f);
    else zoom = std::max(zoom / 1.1f, 0.1f);
}

static void resizeCallback(GLFWwindow* window, int width, int height) {
    winW = width; winH = height;
    glViewport(0, 0, width, height);
}

int main() {
    if (!glfwInit()) {
        std::cerr << "GLFW init failed\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_FALSE);

    GLFWwindow* win = glfwCreateWindow(winW, winH,
        "Dibujo 3D - Computacion Visual", NULL, NULL);
    if (!win) {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(win);
    glfwSwapInterval(1);

    // Print interaction instructions to the console
    std::cout << "====================================================\n";
    std::cout << " EC 01 LABORATORIO: Dibujo 3D y Transformaciones\n";
    std::cout << "====================================================\n";
    std::cout << " Origen de coordenadas (0,0,0) indicado en AMARILLO.\n";
    std::cout << " El diseno empieza en el origen de coordenadas (0,0,0),\n";
    std::cout << " que coincide con la esquina inferior-frontal-izquierda del Modelo.\n";
    std::cout << "----------------------------------------------------\n";
    std::cout << " CONTROLES DE INTERACCION:\n";
    std::cout << " - Teclado:\n";
    std::cout << "   * Flechas IZQ/DER: Rotar en Y\n";
    std::cout << "   * Flechas ARR/ABA: Rotar en X\n";
    std::cout << "   * A / D: Traslacion (Pan) en X\n";
    std::cout << "   * S / E: Traslacion (Pan) en Y\n";
    std::cout << "   * +/- o Scroll Mouse: Zoom\n";
    std::cout << "   * W: Activar/Desactivar modo alambre (Wireframe)\n";
    std::cout << "   * R: Reiniciar camara y transformaciones\n";
    std::cout << "   * ESC: Salir del programa\n";
    std::cout << " - Mouse:\n";
    std::cout << "   * Clic izquierdo + arrastrar: Rotar camara (Orbital)\n";
    std::cout << "   * Rueda del mouse (Scroll): Zoom\n";
    std::cout << "====================================================\n" << std::endl;

    glfwSetKeyCallback(win, keyCallback);
    glfwSetMouseButtonCallback(win, mouseButtonCallback);
    glfwSetCursorPosCallback(win, mousePosCallback);
    glfwSetScrollCallback(win, scrollCallback);
    glfwSetFramebufferSizeCallback(win, resizeCallback);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    while (!glfwWindowShouldClose(win)) {
        display();
        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwDestroyWindow(win);
    glfwTerminate();
    return 0;
}
