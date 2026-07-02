#include "model.h"
#include <cmath>
#include <string>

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

    // Cara frontal (en Z = 0)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    glEnd();
 
    // Cara posterior (en Z = -37)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1);
    glEnd();
 
    // Cara izquierda (en X = 0) - Forma un pentágono debido a la ranura en V
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex3f(x0, y0, z0);
    glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1);
    glVertex3f(x0, vBot, midZ);
    glVertex3f(x0, y1, z0);
    glEnd();
 
    // Cara inferior (en Y = 0, base de la pieza)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();
 
    // Cara derecha (en X = 17, arriba de Y=17) - Pentágono por la ranura en V
    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex3f(x1, 17.0f, z0);
    glVertex3f(x1, 17.0f, z1);
    glVertex3f(x1, y1, z1);
    glVertex3f(x1, vBot, midZ);
    glVertex3f(x1, y1, z0);
    glEnd();
 
    // Rampa superior inclinada 1 (de Z = 0 a la ranura Z = -18.5)
    glNormal3f(0.0f, 0.8797f, 0.4755f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    glVertex3f(x1, vBot, midZ); glVertex3f(x0, vBot, midZ);
    glEnd();
 
    // Rampa superior inclinada 2 (de la ranura Z = -18.5 a Z = -37)
    glNormal3f(0.0f, 0.8797f, -0.4755f);
    glBegin(GL_QUADS);
    glVertex3f(x0, vBot, midZ); glVertex3f(x1, vBot, midZ);
    glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    glEnd();
}

static void drawBlock2() {
    float x0 = 17, x1 = 34;
    float y0 = 0, y1 = 17;
    float z0 = Z(0), z1 = Z(37);

    // Cara frontal (en Z = 0)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    glEnd();
 
    // Cara posterior (en Z = -37)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1);
    glEnd();
 
    // Cara inferior (en Y = 0, base de la pieza)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();
 
    // Cara superior plana (en Y = 17)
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

    // Cara frontal (en Z = 0)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    glEnd();
 
    // Cara posterior (en Z = -37)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1);
    glEnd();
 
    // Cara inferior (en Y = 0, base de la pieza)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();
 
    // Cara superior plana (en Y = 27)
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    glEnd();
 
    // Cara lateral izquierda expuesta (se ve porque el Bloque 2 mide 17 y este mide 27)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, 17.0f, z0); glVertex3f(x0, 17.0f, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
    glEnd();
}

static void drawBlock4() {
    float x0 = 51, x1 = 70;
    float z0 = Z(0), z1 = Z(37);
    float midZ = Z(18.5f);

    // --- BLOQUE BASE RECTANGULAR (Hasta altura Y = 27) ---
    // Cara frontal por debajo de Y=27
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, 0.0f, z0); glVertex3f(x1, 0.0f, z0);
    glVertex3f(x1, 27.0f, z0); glVertex3f(x0, 27.0f, z0);
    glEnd();

    // Cara posterior por debajo de Y=27
    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, 0.0f, z1); glVertex3f(x0, 0.0f, z1);
    glVertex3f(x0, 27.0f, z1); glVertex3f(x1, 27.0f, z1);
    glEnd();

    // Cara inferior (base de apoyo)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, 0.0f, z0); glVertex3f(x1, 0.0f, z0);
    glVertex3f(x1, 0.0f, z1); glVertex3f(x0, 0.0f, z1);
    glEnd();

    // Cara izquierda por debajo de Y=27
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x0, 0.0f, z0); glVertex3f(x0, 0.0f, z1);
    glVertex3f(x0, 27.0f, z1); glVertex3f(x0, 27.0f, z0);
    glEnd();

    // Cara derecha por debajo de Y=27
    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x1, 0.0f, z0); glVertex3f(x1, 0.0f, z1);
    glVertex3f(x1, 27.0f, z1); glVertex3f(x1, 27.0f, z0);
    glEnd();

    // --- TECHO TRIANGULAR SUPERIOR (Cumbrera paralela al eje X en midZ = -18.5, altura máxima Y = 37) ---
    // Cara lateral izquierda (Triángulo en X = 51)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex3f(x0, 27.0f, z0);
    glVertex3f(x0, 27.0f, z1);
    glVertex3f(x0, 37.0f, midZ);
    glEnd();

    // Cara lateral derecha (Triángulo en X = 70)
    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex3f(x1, 27.0f, z0);
    glVertex3f(x1, 37.0f, midZ);
    glVertex3f(x1, 27.0f, z1);
    glEnd();

    // Vertiente inclinada delantera (va de Z = 0 a Z = -18.5)
    glNormal3f(0.0f, 0.8797f, 0.4755f);
    glBegin(GL_QUADS);
    glVertex3f(x0, 27.0f, z0);
    glVertex3f(x1, 27.0f, z0);
    glVertex3f(x1, 37.0f, midZ);
    glVertex3f(x0, 37.0f, midZ);
    glEnd();

    // Vertiente inclinada trasera (va de Z = -18.5 a Z = -37)
    glNormal3f(0.0f, 0.8797f, -0.4755f);
    glBegin(GL_QUADS);
    glVertex3f(x0, 37.0f, midZ);
    glVertex3f(x1, 37.0f, midZ);
    glVertex3f(x1, 27.0f, z1);
    glVertex3f(x0, 27.0f, z1);
    glEnd();
}

// Funciones auxiliares para dibujar caracteres vectoriales que representen las dimensiones
static void drawStrokeChar(char c, float x, float y, float z, float dxX, float dxY, float dxZ, float dyX, float dyY, float dyZ, float scale) {
    auto drawLine = [&](float u0, float v0, float u1, float v1) {
        glVertex3f(x + (u0 * dxX + v0 * dyX) * scale,
                   y + (u0 * dxY + v0 * dyY) * scale,
                   z + (u0 * dxZ + v0 * dyZ) * scale);
        glVertex3f(x + (u1 * dxX + v1 * dyX) * scale,
                   y + (u1 * dxY + v1 * dyY) * scale,
                   z + (u1 * dxZ + v1 * dyZ) * scale);
    };

    glBegin(GL_LINES);
    switch (c) {
        case '0':
            drawLine(0.0f, 0.0f, 0.6f, 0.0f);
            drawLine(0.6f, 0.0f, 0.6f, 1.0f);
            drawLine(0.6f, 1.0f, 0.0f, 1.0f);
            drawLine(0.0f, 1.0f, 0.0f, 0.0f);
            break;
        case '1':
            drawLine(0.3f, 0.0f, 0.3f, 1.0f);
            drawLine(0.1f, 0.8f, 0.3f, 1.0f);
            drawLine(0.1f, 0.0f, 0.5f, 0.0f);
            break;
        case '2':
            drawLine(0.0f, 1.0f, 0.6f, 1.0f);
            drawLine(0.6f, 1.0f, 0.6f, 0.5f);
            drawLine(0.6f, 0.5f, 0.0f, 0.5f);
            drawLine(0.0f, 0.5f, 0.0f, 0.0f);
            drawLine(0.0f, 0.0f, 0.6f, 0.0f);
            break;
        case '3':
            drawLine(0.0f, 1.0f, 0.6f, 1.0f);
            drawLine(0.6f, 1.0f, 0.6f, 0.0f);
            drawLine(0.6f, 0.5f, 0.0f, 0.5f);
            drawLine(0.6f, 0.0f, 0.0f, 0.0f);
            break;
        case '4':
            drawLine(0.0f, 1.0f, 0.0f, 0.5f);
            drawLine(0.0f, 0.5f, 0.6f, 0.5f);
            drawLine(0.6f, 1.0f, 0.6f, 0.0f);
            break;
        case '5':
            drawLine(0.6f, 1.0f, 0.0f, 1.0f);
            drawLine(0.0f, 1.0f, 0.0f, 0.5f);
            drawLine(0.0f, 0.5f, 0.6f, 0.5f);
            drawLine(0.6f, 0.5f, 0.6f, 0.0f);
            drawLine(0.6f, 0.0f, 0.0f, 0.0f);
            break;
        case '6':
            drawLine(0.6f, 1.0f, 0.0f, 1.0f);
            drawLine(0.0f, 1.0f, 0.0f, 0.0f);
            drawLine(0.0f, 0.0f, 0.6f, 0.0f);
            drawLine(0.6f, 0.0f, 0.6f, 0.5f);
            drawLine(0.6f, 0.5f, 0.0f, 0.5f);
            break;
        case '7':
            drawLine(0.0f, 1.0f, 0.6f, 1.0f);
            drawLine(0.6f, 1.0f, 0.6f, 0.0f);
            break;
        case '8':
            drawLine(0.0f, 0.0f, 0.6f, 0.0f);
            drawLine(0.6f, 0.0f, 0.6f, 1.0f);
            drawLine(0.6f, 1.0f, 0.0f, 1.0f);
            drawLine(0.0f, 1.0f, 0.0f, 0.0f);
            drawLine(0.0f, 0.5f, 0.6f, 0.5f);
            break;
        case '9':
            drawLine(0.0f, 0.5f, 0.6f, 0.5f);
            drawLine(0.0f, 0.5f, 0.0f, 1.0f);
            drawLine(0.0f, 1.0f, 0.6f, 1.0f);
            drawLine(0.6f, 1.0f, 0.6f, 0.0f);
            drawLine(0.6f, 0.0f, 0.0f, 0.0f);
            break;
        default:
            break;
    }
    glEnd();
}

static void drawStrokeString(const std::string& str, float x, float y, float z, float dxX, float dxY, float dxZ, float dyX, float dyY, float dyZ, float scale) {
    float curX = x;
    float curY = y;
    float curZ = z;
    float charSpacing = 0.8f * scale;
    for (char c : str) {
        if (c == ' ') {
            curX += charSpacing * dxX;
            curY += charSpacing * dxY;
            curZ += charSpacing * dxZ;
        } else {
            drawStrokeChar(c, curX, curY, curZ, dxX, dxY, dxZ, dyX, dyY, dyZ, scale);
            curX += charSpacing * dxX;
            curY += charSpacing * dxY;
            curZ += charSpacing * dxZ;
        }
    }
}

// Función encargada de dibujar las líneas de cota, flechas de extremo y los valores de medidas
static void drawDimension(
    float startX, float startY, float startZ,
    float endX, float endY, float endZ,
    float offsetX, float offsetY, float offsetZ,
    const std::string& label,
    float textScale = 2.0f
) {
    glDisable(GL_LIGHTING);
    glLineWidth(1.5f);
    
    // Líneas de cota en gris claro
    glColor3f(0.85f, 0.85f, 0.85f);

    // Líneas auxiliares de proyección
    glBegin(GL_LINES);
    glVertex3f(startX, startY, startZ);
    glVertex3f(startX + offsetX, startY + offsetY, startZ + offsetZ);

    glVertex3f(endX, endY, endZ);
    glVertex3f(endX + offsetX, endY + offsetY, endZ + offsetZ);
    glEnd();

    // Línea de dimensión principal
    float dStartX = startX + offsetX;
    float dStartY = startY + offsetY;
    float dStartZ = startZ + offsetZ;
    float dEndX = endX + offsetX;
    float dEndY = endY + offsetY;
    float dEndZ = endZ + offsetZ;

    glBegin(GL_LINES);
    glVertex3f(dStartX, dStartY, dStartZ);
    glVertex3f(dEndX, dEndY, dEndZ);
    glEnd();

    // Flechas de extremo apuntando a los límites de la cota
    float vx = dEndX - dStartX;
    float vy = dEndY - dStartY;
    float vz = dEndZ - dStartZ;
    float len = sqrt(vx*vx + vy*vy + vz*vz);
    if (len > 0.001f) {
        vx /= len; vy /= len; vz /= len;
        float tickLen = 2.0f;
        
        float px = offsetX;
        float py = offsetY;
        float pz = offsetZ;
        float plen = sqrt(px*px + py*py + pz*pz);
        if (plen > 0.001f) {
            px /= plen; py /= plen; pz /= plen;
            
            glBegin(GL_LINES);
            // Flecha al inicio
            glVertex3f(dStartX, dStartY, dStartZ);
            glVertex3f(dStartX + (vx - px)*tickLen, dStartY + (vy - py)*tickLen, dStartZ + (vz - pz)*tickLen);
            glVertex3f(dStartX, dStartY, dStartZ);
            glVertex3f(dStartX + (vx + px)*tickLen, dStartY + (vy + py)*tickLen, dStartZ + (vz + pz)*tickLen);
            
            // Flecha al final
            glVertex3f(dEndX, dEndY, dEndZ);
            glVertex3f(dEndX + (-vx - px)*tickLen, dEndY + (-vy - py)*tickLen, dEndZ + (-vz - pz)*tickLen);
            glVertex3f(dEndX, dEndY, dEndZ);
            glVertex3f(dEndX + (-vx + px)*tickLen, dEndY + (-vy + py)*tickLen, dEndZ + (-vz + pz)*tickLen);
            glEnd();
        }
    }

    // Centrado de la etiqueta de texto sobre la línea
    float midX = 0.5f * (dStartX + dEndX);
    float midY = 0.5f * (dStartY + dEndY);
    float midZ = 0.5f * (dStartZ + dEndZ);

    float shiftDist = 2.0f;
    float px = offsetX; float py = offsetY; float pz = offsetZ;
    float plen = sqrt(px*px + py*py + pz*pz);
    if (plen > 0.001f) {
        midX += (px / plen) * shiftDist;
        midY += (py / plen) * shiftDist;
        midZ += (pz / plen) * shiftDist;
    }

    float textDxX, textDxY, textDxZ;
    float textDyX, textDyY, textDyZ;

    if (abs(vy) > 0.9f) {
        // Línea de dimensión vertical
        if (abs(offsetX) > 0.001f || abs(offsetZ) > 0.001f) {
            textDxX = -offsetX; textDxY = -offsetY; textDxZ = -offsetZ;
            float l = sqrt(textDxX*textDxX + textDxY*textDxY + textDxZ*textDxZ);
            textDxX /= l; textDxY /= l; textDxZ /= l;
        } else {
            textDxX = 1.0f; textDxY = 0.0f; textDxZ = 0.0f;
        }
        textDyX = 0.0f; textDyY = 1.0f; textDyZ = 0.0f;
    } else {
        // Línea de dimensión horizontal
        textDxX = vx; textDxY = vy; textDxZ = vz;
        textDyX = 0.0f; textDyY = 1.0f; textDyZ = 0.0f;
    }

    // Centrar la cadena de texto horizontalmente
    float stringLen = label.length() * 0.8f * textScale;
    midX -= 0.5f * stringLen * textDxX;
    midY -= 0.5f * stringLen * textDxY;
    midZ -= 0.5f * stringLen * textDxZ;

    // Centrar la cadena de texto verticalmente
    midX -= 0.5f * textScale * textDyX;
    midY -= 0.5f * textScale * textDyY;
    midZ -= 0.5f * textScale * textDyZ;

    // Dibujar texto con color blanco de alto contraste
    glColor3f(1.0f, 1.0f, 1.0f);
    drawStrokeString(label, midX, midY, midZ, textDxX, textDxY, textDxZ, textDyX, textDyY, textDyZ, textScale);
    glEnable(GL_LIGHTING);
}

// Dibuja la totalidad de las cotas e indicaciones en el modelo
static void drawDimensions() {
    float textScale = 2.0f;

    // 1. Left height - "37"
    drawDimension(0.0f, 0.0f, -37.0f,
                  0.0f, 37.0f, -37.0f,
                  0.0f, 0.0f, 12.0f,
                  "37", textScale);

    // 2. Left depth - "37"
    drawDimension(0.0f, 0.0f, -37.0f,
                  0.0f, 0.0f, 0.0f,
                  -12.0f, 0.0f, 0.0f,
                  "37", textScale);

    // 3. V-notch depth - "10"
    drawDimension(0.0f, 37.0f, -18.5f,
                  0.0f, 27.0f, -18.5f,
                  -3.0f, 0.0f, 6.0f,
                  "10", textScale);

    // Front-right width segments
    // 4. Block 1 width - "17"
    drawDimension(0.0f, 0.0f, 0.0f,
                  17.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 12.0f,
                  "17", textScale);

    // 5. Block 2 width - "17"
    drawDimension(17.0f, 0.0f, 0.0f,
                  34.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 12.0f,
                  "17", textScale);

    // 6. Block 3 width - "17"
    drawDimension(34.0f, 0.0f, 0.0f,
                  51.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 12.0f,
                  "17", textScale);

    // 7. Block 4 width - "19"
    drawDimension(51.0f, 0.0f, 0.0f,
                  70.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 12.0f,
                  "19", textScale);

    // 8. Total width - "70"
    drawDimension(0.0f, 0.0f, 0.0f,
                  70.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 24.0f,
                  "70", textScale);

    // Heights along the right side
    // 9. Step 1 height - "17"
    drawDimension(34.0f, 0.0f, 0.0f,
                  34.0f, 17.0f, 0.0f,
                  8.0f, 0.0f, 8.0f,
                  "17", textScale);

    // 10. Step 2 height - "27"
    drawDimension(51.0f, 0.0f, 0.0f,
                  51.0f, 27.0f, 0.0f,
                  10.0f, 0.0f, 10.0f,
                  "27", textScale);

    // 11. Roof peak height - "37"
    drawDimension(70.0f, 0.0f, 0.0f,
                  70.0f, 37.0f, 0.0f,
                  12.0f, 0.0f, 12.0f,
                  "37", textScale);
}

// Dibuja el entorno tridimensional de referencia (rejilla de suelo y guías en las paredes)
void drawBackgroundSpace() {
    glDisable(GL_LIGHTING);
    glLineWidth(1.0f);
    
    // Rejilla de referencia en el suelo (plano Y = -0.05f para evitar colisión/Z-fighting con la base de la pieza)
    glBegin(GL_LINES);
    float yGrid = -0.05f;
    // Dibujamos líneas paralelas al eje Z (de X = 0 a 170)
    for (float x = 0; x <= 170; x += 10) {
        if (abs(x) < 0.1f) glColor4f(0.5f, 0.5f, 0.7f, 0.8f);
        else glColor4f(0.2f, 0.2f, 0.28f, 0.4f);
        glVertex3f(x, yGrid, -140);
        glVertex3f(x, yGrid, 10);
    }
    // Dibujamos líneas paralelas al eje X (de Z = -140 a 10)
    for (float z = -140; z <= 10; z += 10) {
        if (abs(z) < 0.1f) glColor4f(0.5f, 0.5f, 0.7f, 0.8f);
        else glColor4f(0.2f, 0.2f, 0.28f, 0.4f);
        glVertex3f(0, yGrid, z);
        glVertex3f(170, yGrid, z);
    }
    glEnd();

    // Estructuras de rejilla en las paredes del fondo (guías visuales)
    glBegin(GL_LINES);
    glColor4f(0.12f, 0.12f, 0.18f, 0.3f);
    
    // Pared lateral izquierda (en X = -0.05f para no chocar con la cara lateral izquierda en X = 0)
    float xWall = -0.05f;
    for (float y = 0; y <= 80; y += 10) {
        glVertex3f(xWall, y, -140); glVertex3f(xWall, y, 10);
    }
    for (float z = -140; z <= 10; z += 20) {
        glVertex3f(xWall, 0, z); glVertex3f(xWall, 80, z);
    }
    
    // Pared posterior (en Z = -140.0f, bien al fondo de la pieza)
    float zWall = -140.0f;
    for (float y = 0; y <= 80; y += 10) {
        glVertex3f(0, y, zWall); glVertex3f(170, y, zWall);
    }
    for (float x = 0; x <= 170; x += 20) {
        glVertex3f(x, 0, zWall); glVertex3f(x, 80, zWall);
    }
    glEnd();
    
    glEnable(GL_LIGHTING);
}

void drawModel(bool wireframe, bool showDimensions) {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    if (wireframe) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDisable(GL_LIGHTING);
    }

    // Dibujamos los cuatro bloques sólidos de la pieza
    glColor3f(0.65f, 0.65f, 0.85f); drawBlock1();
    glColor3f(0.55f, 0.75f, 0.55f); drawBlock2();
    glColor3f(0.75f, 0.65f, 0.45f); drawBlock3();
    glColor3f(0.75f, 0.45f, 0.45f); drawBlock4();

    if (wireframe) glEnable(GL_LIGHTING);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // Si está activo, dibujamos las cotas de dimensiones
    if (showDimensions) {
        drawDimensions();
    }
}
