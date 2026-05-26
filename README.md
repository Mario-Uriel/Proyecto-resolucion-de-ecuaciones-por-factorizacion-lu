# Resolución de Ecuaciones por Factorización LU

**Proyecto educativo** que implementa la descomposición **LU** con **redondeo parcial** para resolver sistemas de ecuaciones lineales de la forma **Ax = b**, ofreciendo una experiencia visual paso a paso tanto en consola como en navegador web.

---

## El método matemático

La factorización **LU** descompone una matriz **A** en el producto de una matriz triangular inferior **L** (con unos en la diagonal) y una matriz triangular superior **U**:

```
A = L · U
```

Con **redondeo parcial** se reordenan las filas para evitar redondeos cercanos a cero, mejorando la estabilidad numérica:

```
P · A = L · U
```

**Pasos del algoritmo:**

1. Dado un sistema **Ax = b** de **n** ecuaciones con **n** incógnitas.
2. Se construyen la matriz de coeficientes **A** y el vector de constantes **b**.
3. Se aplica **eliminación gaussiana** con redondeo parcial para obtener **L** y **U**.
4. Se reordenan las constantes según los intercambios de fila: **Pb**.
5. **Sustitución hacia adelante**: se resuelve **Ly = Pb** para obtener el vector intermedio **y**.
6. **Sustitución hacia atrás**: se resuelve **Ux = y** para obtener la solución **x**.
7. Se verifica que **PA ≈ LU** y que **Ax ≈ b**.

---

## Componentes del proyecto

### Versión educativa de consola — `prototipo-4`

Archivo: `src/prototipo-4.cpp` — compila a `bin/prototipo-4.exe`

Prototipo interactivo que guía al usuario por los 10 pasos completos del método LU:

| Paso | Descripción |
|------|-------------|
| **1** | Muestra el sistema de ecuaciones ingresado |
| **2** | Presenta la matriz **A** y el vector **b** con formato matricial |
| **3** | Factorización LU con redondeo parcial detallado columna por columna |
| **4** | Matrices finales **L** y **U** |
| **5** | Reordenamiento de constantes **Pb** según los intercambios de fila |
| **6** | Sustitución hacia adelante para obtener **y** |
| **7** | Sustitución hacia atrás para obtener la solución **x** |
| **8** | Vector solución final |
| **9** | Verificación **PA vs LU** con cálculo del error máximo |
| **10** | Verificación **Ax vs b** mostrando residual por ecuación |

**Características:**

- Ingreso natural de ecuaciones: `2x+5y+7z=0`, `3x-2y+z=15`, `x+y-z=4`
- El analizador sintáctico (`parseEquation`) detecta automáticamente los nombres de variables, sin necesidad de símbolos de multiplicación (`*`)
- Reintenta automáticamente si se detectan más variables que ecuaciones
- Al final pregunta: _"¿Desea realizar otra operación? (s/n)"_ y permite resolver múltiples sistemas en una misma ejecución
- Formato limpio con secciones delimitadas por líneas

---

### Versión web — `prototipo-web.html`

Archivo: `prototipo-web.html` — se abre con doble clic en cualquier navegador moderno.

Reimplementación completa del prototipo-4 en **JavaScript puro** con una interfaz de tarjetas moderna y responsive.

**Características:**

- Diseño moderno con tarjetas (cards), gradientes y tipografía limpia
- Totalmente responsive: se adapta a móviles y escritorio
- Sin dependencias externas: no requiere servidor, internet ni librerías
- Interfaz paso a paso con notación matricial formateada
- Resalta visualmente el estado de la verificación (✓ CORRECTO / ✗ FALLA)
- Tarjetas de resumen con error máximo en notación científica
- Los campos de ecuación se generan dinámicamente al cambiar **n** (2 a 20 ecuaciones)

**Flujo en la web:**

1. Ingresar el número de ecuaciones (n)
2. Escribir cada ecuación en su campo (ej: `2x+5y+7z=0`)
3. Presionar **Resolver**
4. La página muestra instantáneamente los 6 pasos con matrices formateadas y resultados

---

### Otras implementaciones

| Programa | Archivo | Propósito |
|----------|---------|-----------|
| **lu_solver** | `src/main.cpp` | Solucionador directo Ax=b por consola, entrada manual de coeficientes |
| **descompocicon** | `src/descompocicon.cpp` | Descomposición LU sin redondeo, solo imprime L y U |
| **substitute** | `src/substitute.cpp` | Aplica el pseudocódigo de sustitución sobre matriz LU compacta |
| **ludecomp** | `src/ludecomp.cpp` | Implementación completa de `Ludecomp` con redondeo escalado y tolerancia |
| **prototipo-1** | `src/prototipo-1.cpp` | Demostración guiada con sistemas predefinidos |
| **prototipo-2** | `src/prototipo-2.cpp` | Demostración interactiva con ingreso de ecuaciones |
| **prototipo-3** | `src/prototipo-3.cpp` | Igual que prototipo-2 con salida más organizada desde la descomposición |

---

## Requisitos

- **Compilación C++:** `g++` con soporte para **C++17** (MinGW-w64 en Windows, g++ en Linux/macOS)
- **Web:** cualquier navegador moderno (Chrome, Firefox, Edge, Safari)
- **Sistema operativo:** Windows, Linux o macOS

---

## Cómo usar

### Compilar todos los programas

```bash
make
```

### Ejecutar la versión educativa (prototipo-4)

```bash
make run_prototipo4
```

### Abrir la versión web

```bash
make run_web
```

O simplemente haga **doble clic** en el archivo `prototipo-web.html`.

### Otros ejecutables

| Comando | Descripción |
|---------|-------------|
| `make run` | Resuelve Ax=b (entrada manual de coeficientes) |
| `make run_descompocicon` | Descomposición LU (sin redondeo) |
| `make run_substitute` | Sustitución sobre matriz LU compacta |
| `make run_ludecomp` | Ludecomp completo con redondeo escalado |
| `make run_prototipo1` | Demostración con sistemas predefinidos |
| `make run_prototipo2` | Demostración interactiva básica |
| `make run_prototipo3` | Demostración interactiva con salida organizada |
| `make clean` | Elimina todos los binarios compilados |

---

## Ejemplo de uso

**Entrada (prototipo-4 o web):**

```
2x + 5y + 7z = 0
3x - 2y +  z = 15
 x +  y -  z = 4
```

**Salida (resumida):**

```
Variables: x, y, z
x = 2.098361
y = 0.344262
z = -0.557377
Error máximo |Ax - b| = 0.000000  ✓
```

---

## Verificación automática

El script `test_verificacion.ps1` (PowerShell) prueba el solucionador con 4 sistemas conocidos de 3×3 a 6×6 y reporta resultados aprobados/fallidos con formato limpio.

---

## Estructura del proyecto

```
├── src/
│   ├── main.cpp              → Solucionador Ax=b por consola
│   ├── descompocicon.cpp     → Descomposición LU (pseudocódigo original)
│   ├── substitute.cpp        → Sustitución sobre LU compacta
│   ├── ludecomp.cpp          → Ludecomp completo con redondeo escalado
│   ├── prototipo-1.cpp       → Demostración con ejemplos guiados
│   ├── prototipo-2.cpp       → Demostración interactiva
│   ├── prototipo-3.cpp       → Demostración con salida organizada
│   └── prototipo-4.cpp       → Demostración con repetición de operaciones
├── bin/                      → Ejecutables compilados
├── prototipo-web.html        → Versión web standalone
├── test_verificacion.ps1     → Script de pruebas automáticas
├── makefile                  → Compilación y ejecución
└── README.md
```

---

## Licencia

Proyecto académico de código abierto.
