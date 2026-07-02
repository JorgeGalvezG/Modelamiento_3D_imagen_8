#pragma once
#include <GL/gl.h>

// Dibuja los ejes de coordenadas locales y el punto del origen global
void drawAxis();

// Dibuja el modelo 3D completo de la pieza
void drawModel(bool wireframe, bool showDimensions);

// Dibuja el entorno tridimensional de referencia (rejilla de suelo y guías en las paredes de fondo)
void drawBackgroundSpace();

