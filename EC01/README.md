# EC01 - Modelamiento 3D y Transformaciones Geométricas
Este proyecto es una aplicación interactiva en 3D desarrollada en **C++** utilizando **OpenGL Clásico (Legacy OpenGL)** y **GLFW**. Renderiza una pieza mecánica compuesta (Figura 8 de la Rúbrica) sobre un entorno de referencia tridimensional estático. La aplicación permite manipular de forma interactiva la posición, rotación y escala de la pieza, así como alternar modos de visualización de cotas y mallas.

---

## 📂 Estructura del Código del Proyecto

El código está estructurado y modularizado de la siguiente manera para facilitar su mantenimiento:

*   **[src/main.cpp](file:///src/main.cpp)**: 
    *   Gestiona el ciclo de vida de la aplicación y la creación de la ventana con GLFW.
    *   Configura la cámara fija (`gluLookAt`) apuntando directamente al centro geométrico del bloque.
    *   Configura las propiedades de iluminación y la proyección perspectiva de la escena.
    *   Procesa los eventos interactivos del ratón (arrastrar y rueda de scroll) y teclado para controlar las transformaciones de la pieza.
    *   Coordina el orden de renderizado: primero dibuja el entorno de referencia fijo (suelo y ejes) y después el modelo transformado.
*   **[src/model.cpp](file:///src/model.cpp)**:
    *   Contiene el modelado detallado de los 4 bloques constitutivos de la pieza mediante primitivas clásicas (`GL_QUADS`, `GL_TRIANGLES`, etc.).
    *   Implementa la lógica del dibujo vectorial de los caracteres y flechas para las cotas de dimensiones.
    *   Define el dibujo de las rejillas de referencia espacial del entorno y los ejes coordenados de color de la escena.
*   **[src/model.h](file:///src/model.h)**:
    *   Expone las firmas de las funciones principales para desacoplar la lógica de renderizado del bucle de eventos principal.

---

## ✨ Características Principales

*   **Entorno Estático de Referencia**: Cuenta con una cuadrícula de piso (`Y = -0.05`) y paredes traseras que ayudan a percibir la escala y ubicación en el espacio tridimensional sin chocar ni generar solapamiento gráfico (Z-fighting) con la pieza.
*   **Ejes Coordenados Claros**: El origen `(0, 0, 0)` está claramente identificado con un punto amarillo grande. Los ejes tridimensionales están codificados por colores normalizados: **Rojo** para X, **Verde** para Y, y **Azul** para Z.
*   **Transformaciones con Pivote Coherente**: La rotación y el zoom del modelo pivotan exactamente sobre su centro geométrico (35.0, 12.0, -18.5), asegurando que la pieza gire sobre sí misma de manera natural y fluida al interactuar con ella, mientras que los ejes y el suelo permanecen en sus posiciones estáticas.
*   **Medidas y Acotaciones en 3D**: Permite activar un sistema interactivo de cotas que muestra en tiempo real las dimensiones y distancias clave del objeto modelado usando texto vectorial tridimensional.
*   **Modo de Malla (Wireframe)**: Posibilidad de alternar el renderizado entre superficies sólidas iluminadas y una estructura alámbrica para visualizar la topología de la pieza.
*   **Fondo Estético Premium**: Cuenta con un fondo degradado vertical de azul marino oscuro a índigo grisáceo que mejora la visualización y reduce la fatiga visual.

---

## 🎮 Controles de Interacción

La aplicación cuenta con diversos controles intuitivos para interactuar con la escena tridimensional:

### 🖱️ Controles de Ratón
*   **Clic Izquierdo + Arrastrar**: Rota orbitalmente el bloque alrededor del origen de coordenadas `(0, 0, 0)`.
*   **Rueda de Scroll**: Controla el zoom del bloque acercándolo o alejándolo.

### ⌨️ Controles de Teclado
*   **Flechas de Dirección**: Rota la pieza en pasos finos (Flechas Izquierda/Derecha para el eje Y; Flechas Arriba/Abajo para el eje X).
*   **Teclas `A` / `D`**: Desplaza la pieza lateralmente (eje X).
*   **Teclas `S` / `E`**: Desplaza la pieza verticalmente (eje Y).
*   **Teclas `+` / `-`**: Aplica zoom al bloque (acercar y alejar).
*   **Tecla `W`**: Alterna la visualización del bloque entre modo sólido y malla de alambre (*wireframe*).
*   **Tecla `M`**: Muestra u oculta las cotas con los valores de las dimensiones de la pieza.
*   **Tecla `R`**: Restablece todos los parámetros de traslación, rotación y zoom del bloque a su estado inicial.
*   **Tecla `ESC`**: Cierra la aplicación de manera segura.

---

## 🛠️ Requisitos de Compilación

Para compilar y ejecutar este laboratorio en tu sistema necesitas:
1.  Un compilador de C++ compatible con **C++17** (se recomienda **GCC/MinGW** en Windows).
2.  Las librerías de enlace de **OpenGL** y **GLU** (usualmente provistas por el sistema gráfico).
3.  La librería de desarrollo **GLFW3** instalada en tu compilador.

---

## 🚀 Manual de Ejecución

El proyecto incluye dos alternativas para su compilación y ejecución rápida:

### Alternativa 1: Script de PowerShell (Recomendado en Windows)
El directorio del laboratorio incluye un script de ayuda rápida `compile.ps1` que automatiza las tareas de construcción:

1.  **Limpiar la carpeta del build anterior**:
    ```powershell
    .\compile.ps1 clean
    ```
2.  **Compilar el proyecto**:
    ```powershell
    .\compile.ps1 build
    ```
3.  **Compilar y Ejecutar automáticamente**:
    ```powershell
    .\compile.ps1 run
    ```

### Alternativa 2: Makefile (Desde la Consola / CMD con Make)
Si cuentas con la herramienta `make` configurada en tu path, puedes compilar utilizando los comandos de Makefile estándar:

1.  **Compilar la aplicación**:
    ```bash
    mingw32-make all
    ```
2.  **Ejecutar la aplicación**:
    ```bash
    mingw32-make run
    ```
3.  **Limpiar archivos temporales y binarios**:
    ```bash
    mingw32-make clean
    ```
