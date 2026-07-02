# Explicación Detallada del Código: Flujo Visual e Interactivo

Esta guía explica paso a paso y de manera fluida el funcionamiento del código del proyecto (escrito en C++ con OpenGL Clásico y GLFW), detallando qué hace cada bloque clave de código para que puedas exponerlo con total seguridad y soltura.

---

## 🛠️ 1. Flujo General de Ejecución (El Ciclo de Vida del Programa)

Cuando ejecutas la aplicación, el orden en el que suceden las cosas en la memoria y en la tarjeta gráfica es el siguiente:

```mermaid
graph TD
    A[Inicio en main] --> B[Inicializar GLFW]
    B --> C[Crear Ventana GLFW window]
    C --> D[Registrar Callbacks de eventos teclado, mouse, redimensionar]
    D --> E[Habilitar Depth Test Z-Buffer]
    E --> F[Bucle Principal while]
    F --> G[Llamar a display para renderizar la escena]
    G --> H[Intercambiar buffers swapBuffers]
    H --> I[Procesar eventos pollEvents]
    I --> F
    F -->|Cierre| J[Destruir ventana y cerrar GLFW]
```

---

## 💻 2. Análisis del Archivo Principal: `src/main.cpp`

### 🔧 Inicialización y Variables Globales

```cpp
static float rotX = 20.0f, rotY = -30.0f;      // Ángulos de rotación en los ejes X e Y
static float panX = 0.0f, panY = 0.0f;        // Desplazamiento (paneo) en pantalla
static float zoom = 1.0f;                     // Nivel de zoom (escalado)
static bool wireframe = false;                // Control del modo malla (alambre)
static bool showDimensions = false;           // Control de visibilidad de las acotaciones
static double lastMouseX = 0, lastMouseY = 0; // Registro de la posición previa del cursor
static bool dragging = false;                 // Bandera para saber si el usuario arrastra el mouse
static int winW = 800, winH = 600;            // Dimensiones de la ventana de renderizado

// Centro geométrico del modelo (usado como pivote para que rote sobre sí mismo de forma natural)
const float CENTER_X = 35.0f, CENTER_Y = 12.0f, CENTER_Z = -18.5f;
```
*   **¿Qué explicar aquí?**: Estas variables guardan el estado dinámico de la visualización. `rotX` y `rotY` inician la pieza con una vista isométrica ligera. El `CENTER` define el punto exacto de gravedad de nuestra figura (una caja imaginaria de 70x37x37) para que las rotaciones interactiva giren exactamente sobre su propio centro geométrico y no de forma desequilibrada.

---

### 🎨 La Función de Renderizado: `display()`

Esta función se ejecuta en cada ciclo del bucle y se encarga de dibujar todo en pantalla.

#### Paso A: Limpieza del Buffer y Degradado de Fondo
```cpp
    glClearColor(0.15f, 0.15f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
```
*   **Explicación**: `glClearColor` define un color de fondo gris oscuro. `glClear` borra la pantalla (`COLOR_BUFFER`) y el buffer de profundidad (`DEPTH_BUFFER` o Z-buffer) para que los objetos dibujados en el fotograma anterior no se queden impresos.

```cpp
    // Dibujamos el degradado de fondo en 2D antes del renderizado de la escena 3D
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
```
*   **Explicación**: Guardamos temporalmente la perspectiva 3D (`glPushMatrix`) y configuramos una proyección ortogonal 2D (`glOrtho`) temporal. Desactivamos las luces y la prueba de profundidad para pintar una cartulina plana en el fondo de la pantalla.

```cpp
    glBegin(GL_QUADS);
    glColor3f(0.03f, 0.03f, 0.06f); // Azul marino oscuro inferior
    glVertex2f(-1.0f, -1.0f);
    glVertex2f(1.0f, -1.0f);
    glColor3f(0.15f, 0.15f, 0.22f); // Índigo suave superior
    glVertex2f(1.0f, 1.0f);
    glVertex2f(-1.0f, 1.0f);
    glEnd();
```
*   **Explicación**: Dibujamos un cuadrilátero que cubre toda la pantalla. Al definir colores diferentes para los vértices inferiores y superiores, OpenGL calcula e interpola el color píxel a píxel de forma automática, logrando un degradado suave.

```cpp
    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
```
*   **Explicación**: Restauramos los estados previos. Reactivamos la iluminación y la prueba de profundidad (`GL_DEPTH_TEST`) para que los objetos tridimensionales se dibujen correctamente de atrás hacia adelante.

---

#### Paso B: Configuración de la Perspectiva y Cámara
```cpp
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)winW / winH, 1.0, 500.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
```
*   **Explicación**: Establecemos que la matriz actual sea la de Proyección. Con `gluPerspective` creamos una lente de cámara con un campo de visión (FOV) de 45 grados, un aspect ratio ajustado al ancho/alto actual de la ventana, y planos de corte de 1.0 a 500.0 unidades. Luego, volvemos a la matriz `MODELVIEW` e inicializamos con la matriz identidad.

```cpp
    // Posicionamos la cámara apuntando al centro geométrico del bloque
    float dist = 180.0f;
    gluLookAt(35, 25, dist, CENTER_X, CENTER_Y, CENTER_Z, 0, 1, 0);
```
*   **Explicación**: Posiciona la cámara físicamente en `(35, 25, 180)` y le ordena mirar al centro geométrico de nuestro bloque tridimensional `(CENTER_X, CENTER_Y, CENTER_Z)`. El último parámetro `(0, 1, 0)` define que el vector "arriba" de la cámara es el eje Y.

---

#### Paso C: Configuración de la Luz Fija del Escenario
```cpp
    GLfloat lightPos[] = { 35.0f, 80.0f, 100.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    GLfloat ambient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    GLfloat diffuse[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
```
*   **Explicación**: Definimos la luz antes de las transformaciones de la pieza. Esto hace que la fuente de luz se comporte de forma estática en el mundo. Al rotar el bloque, las caras que quedan expuestas a la luz se iluminan intensamente, mientras que las contrarias se oscurecen (sombreado Lambertiano difuso).

---

#### Paso D: Renderizado de Ejes y Suelo (Estáticos)
```cpp
    // 1. Dibujamos las referencias estáticas globales (ejes y plano del suelo)
    drawAxis();
    drawBackgroundSpace();
```
*   **Explicación**: Aquí radica la corrección principal. Estas llamadas ocurren directamente bajo el sistema de coordenadas de la cámara. Al no aplicar transformaciones antes de esto, los ejes de coordenadas y el suelo cuadriculado de referencia permanecen completamente estáticos e inmóviles, funcionando como un verdadero piso de taller.

---

#### Paso E: Renderizado del Bloque (Dinámico/Transformado)
```cpp
    // 2. Dibujamos el bloque transformado (el modelo interactivo)
    glPushMatrix();

    // Aplicamos desplazamiento en pantalla
    glTranslatef(panX, panY, 0);

    // Rotamos y escalamos tomando el centro de la figura como pivote (así gira sobre su eje geométrico)
    glTranslatef(CENTER_X, CENTER_Y, CENTER_Z);
    glRotatef(rotX, 1, 0, 0);
    glRotatef(rotY, 0, 1, 0);
    glScalef(zoom, zoom, zoom);
    glTranslatef(-CENTER_X, -CENTER_Y, -CENTER_Z);

    drawModel(wireframe, showDimensions);

    glPopMatrix();
```
*   **Explicación**:
    1.  `glPushMatrix()` aísla los cambios de coordenadas para que no afecten a otros objetos de la escena.
    2.  `glTranslatef(panX, panY, 0)` desplaza la figura lateral y verticalmente por la pantalla de acuerdo al input del usuario.
    3.  El bloque de `glTranslatef(CENTER...)` $\rightarrow$ `glRotatef(...)` $\rightarrow$ `glScalef(...)` $\rightarrow$ `glTranslatef(-CENTER...)` realiza lo siguiente:
        *   Mueve la figura para centrar su baricentro en el origen temporal `(0,0,0)`.
        *   Aplica las rotaciones en X e Y.
        *   Aplica el zoom (escalado homogéneo).
        *   Devuelve la figura a su posición espacial original. Esto evita que gire de manera desequilibrada o "vuele" en arcos.
    4.  `drawModel()` dibuja la geometría y las acotaciones 3D.
    5.  `glPopMatrix()` limpia la pila para el siguiente cuadro de dibujo.

---

## 🧱 3. Dibujo de la Geometría: `src/model.cpp`

### 📐 Definición de Coordenadas de los Bloques

La pieza mecánica está dividida en 4 bloques sólidos alineados uno al lado del otro en el eje X:

```
[Bloque 1 (X: 0->17)] -> [Bloque 2 (X: 17->34)] -> [Bloque 3 (X: 34->51)] -> [Bloque 4 (X: 51->70)]
```

*   **Bloque 1 (drawBlock1)**: Una caja con una ranura en V en la parte superior. Las caras superiores están divididas en dos planos inclinados que descienden hacia el centro en `Z = -18.5f`.
*   **Bloque 2 (drawBlock2)**: Un escalón plano más bajo (altura constante `Y = 17`).
*   **Bloque 3 (drawBlock3)**: Un escalón intermedio (altura constante `Y = 27`).
*   **Bloque 4 (drawBlock4)**: Un bloque de base (altura `Y = 27`) coronado por un techo a dos aguas de forma triangular que alcanza su punto más alto en `Y = 37` (Z central).

#### Cálculo de Normales de las Caras
Para que las luces de OpenGL iluminen las superficies en 3D de forma realista, se especifica la orientación de cada plano usando `glNormal3f`. Por ejemplo, para caras verticales o superiores:
*   Cara frontal (hacia el usuario): `glNormal3f(0.0f, 0.0f, 1.0f)` (Eje Z positivo).
*   Cara superior (plana): `glNormal3f(0.0f, 1.0f, 0.0f)` (Eje Y positivo).
*   Superficies inclinadas (rampas/techos): Se calculan los vectores unitarios perpendiculares utilizando trigonometría (por ejemplo: `glNormal3f(0.0f, 0.8797f, 0.4755f)`).

---

### 📏 Sistema de Acotación y Texto Vectorial: `drawDimension()`

Como OpenGL estándar no incluye funciones integradas para renderizar texto, la aplicación dibuja las letras y números de forma manual mediante trazos de líneas tridimensionales (`GL_LINES`).

```cpp
static void drawDimension(
    float startX, float startY, float startZ,
    float endX, float endY, float endZ,
    float offsetX, float offsetY, float offsetZ,
    const std::string& label,
    float textScale
)
```
*   **¿Cómo funciona?**:
    1.  Dibuja dos líneas delgadas auxiliares de proyección desde los vértices de la pieza hacia afuera (`offsetX, offsetY, offsetZ`).
    2.  Dibuja la línea de cota paralela a la dimensión medida y coloca flechas en los dos extremos (`tickLen = 2.0f`).
    3.  Calcula el punto medio de la línea y desplaza el texto ligeramente hacia afuera para que no se superponga con la línea de cota.
    4.  Llama a `drawStrokeString` que descompone el texto carácter por carácter y los dibuja usando segmentos de recta vectoriales en la tarjeta gráfica.

---

### 🛡️ Prevención de Z-Fighting en `drawBackgroundSpace()`

```cpp
    // Rejilla de referencia en el suelo (plano Y = -0.05f para evitar colisión/Z-fighting con la base de la pieza)
    glBegin(GL_LINES);
    float yGrid = -0.05f;
    ...
```
*   **Explicación**: El Z-Buffer de la GPU guarda la distancia de cada píxel a la pantalla. Si dibujamos el suelo en `Y = 0.0f` y las bases de los bloques en `Y = 0.0f`, la tarjeta gráfica no sabrá cuál pintar encima, provocando un parpadeo ruidoso. Colocando el piso en `Y = -0.05f` y la pared lateral izquierda en `X = -0.05f`, se soluciona el problema de raíz de manera limpia y visualmente imperceptible.
