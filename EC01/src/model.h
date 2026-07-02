#pragma once
#include <GL/gl.h>

// Draws the local coordinate axis and origin point
void drawAxis();

// Draws the complete 3D model
void drawModel(bool wireframe, bool showDimensions);

// Draws the 3D background workspace environment (ground grid and wall cages)
void drawBackgroundSpace();

