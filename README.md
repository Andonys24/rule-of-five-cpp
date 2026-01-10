# Ejemplo: Regla de Cinco en C++ con matrices dinámicas

Este proyecto demuestra la **Regla de Cinco** en C++ mediante dos clases plantilla:

- **`DynamicArray<T>`**: Un arreglo dinámico con gestión automática de memoria, redimensionamiento automático y soporte completo para semántica de movimiento.
- **`Matrix<T>`**: Una matriz 2D que utiliza `DynamicArray` internamente, con indexación en orden fila-mayor (Row-Major Order).

La Regla de Cinco establece que si una clase necesita definir alguno de los siguientes métodos especiales, probablemente necesite definir los cinco:

- Constructor por copia
- Operador de asignación por copia
- Constructor de movimiento
- Operador de asignación por movimiento
- Destructor

## Archivos principales

- [`includes/DynamicArray.hpp`](includes/DynamicArray.hpp): Clase plantilla que implementa un arreglo dinámico con la Regla de Cinco.
- [`includes/Matrix.hpp`](includes/Matrix.hpp): Clase plantilla para matrices 2D basada en `DynamicArray`.
- [`src/main.cpp`](src/main.cpp): Suite de pruebas completa para ambas clases.

## Características

### DynamicArray
- Constructor normal y con capacidad inicial
- Constructores de copia y movimiento
- Operadores de asignación de copia y movimiento
- Método `append()` con redimensionamiento automático
- Acceso mediante operador `[]` con verificación de límites
- Getters para capacidad y longitud
- Operador `<<` para impresión

### Matrix
- Constructor parametrizado (filas, columnas)
- Acceso 2D mediante operador `(row, col)`
- Fórmula de indexación Row-Major Order: `índice = (fila * cols) + columna`
- Método `print()` para visualización elegante
- Getters para dimensiones
- Soporte para cualquier tipo de dato (int, double, char, etc.)

## Ejecución

```bash
cd build
cmake ..
cmake --build .
./RuleOfFive
```

## Ejemplo de salida

```
========================================
    PRUEBAS DE DYNAMICARRAY
========================================

1. Constructor y append:
   arr1: [10 20 30 40 50]
   Longitud: 5, Capacidad: 8

2. Acceso con operador []:
   arr1[2] = 30
   Despues de arr1[2] = 99: [10 20 99 40 50]

3. Constructor de copia:
   arr2 (copia de arr1): [10 20 99 40 50]
   arr1 (original): [10 20 99 40 50]
   arr2 (modificado): [111 20 99 40 50]

...

========================================
        PRUEBAS DE MATRIX
========================================

1. Creacion y llenado de una matriz 3x3:
[    1    2    3 ]
[    4    5    6 ]
[    7    8    9 ]

...

2. Acceso a elementos:
   Elemento en (0, 0): 1
   Elemento en (1, 2): 6
   Elemento en (2, 2): 9
```

## ¿Por qué la Regla de Cinco?

Cuando una clase gestiona recursos dinámicos (como memoria con `new`/`delete`), es fundamental definir estos cinco métodos para:

- **Evitar fugas de memoria**: Liberar correctamente en el destructor y en las asignaciones
- **Prevenir dobles liberaciones**: Mantener integridad del estado
- **Optimizar con movimiento**: Usar semántica de movimiento para operaciones eficientes
- **Garantizar comportamientos predecibles**: Copias y movimientos funcionan correctamente

## Conceptos demostrados

- Gestión de memoria con `new`/`delete`
- Redimensionamiento dinámico con factor de crecimiento (2x)
- Semántica de copia vs semántica de movimiento
- Plantillas C++ (templates)
- Manejo de excepciones
- Acceso con verificación de límites
- Row-Major Order para matrices

---

**Autor:** Andonys24