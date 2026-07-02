#include <GL/gl.h>
#include <GL/glu.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <algorithm>
#include "model.h"

static float rotX = 20.0f, rotY = -30.0f;
static float panX = 0.0f, panY = 0.0f;
static float zoom = 1.0f;
static bool wireframe = false;
static bool showDimensions = false;
static double lastMouseX = 0, lastMouseY = 0;
static bool dragging = false;
static int winW = 800, winH = 600;

// Model center (used as rotation pivot)
const float CENTER_X = 35.0f, CENTER_Y = 12.0f, CENTER_Z = -18.5f;

static void display() {
    glClearColor(0.15f, 0.15f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Draw beautiful background gradient in 2D screenspace first
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    glBegin(GL_QUADS);
    // Dark bottom: very deep blue-black
    glColor3f(0.03f, 0.03f, 0.06f);
    glVertex2f(-1.0f, -1.0f);
    glVertex2f(1.0f, -1.0f);
    // Light top: deep indigo/violet/grey
    glColor3f(0.15f, 0.15f, 0.22f);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(-1.0f, 1.0f);
    glEnd();

    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    // Set up standard 3D projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)winW / winH, 1.0, 500.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Setup camera view (using constant camera distance)
    float dist = 180.0f;
    gluLookAt(35, 25, dist, CENTER_X, CENTER_Y, CENTER_Z, 0, 1, 0);

    // Setup light in world space (fixed relative to the object's coordinates)
    GLfloat lightPos[] = { 35.0f, 80.0f, 100.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    GLfloat ambient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    GLfloat diffuse[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    // 1. Draw static world space elements (fixed references)
    drawAxis();
    drawBackgroundSpace();

    // 2. Draw transformed model elements (block)
    glPushMatrix();

    // Pan translation
    glTranslatef(panX, panY, 0);

    // Rotate and scale (zoom) around the geometric center of the model
    glTranslatef(CENTER_X, CENTER_Y, CENTER_Z);
    glRotatef(rotX, 1, 0, 0);
    glRotatef(rotY, 0, 1, 0);
    glScalef(zoom, zoom, zoom);
    glTranslatef(-CENTER_X, -CENTER_Y, -CENTER_Z);

    drawModel(wireframe, showDimensions);

    glPopMatrix();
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
        case GLFW_KEY_M: showDimensions = !showDimensions; break;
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
    std::cout << "   * M: Activar/Desactivar visualizacion de medidas (Dimensiones)\n";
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
