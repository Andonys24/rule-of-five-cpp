# Ejemplo: Regla de Cinco en C++ con matrices dinámicas

Este proyecto demuestra la **Regla de Cinco** en C++ mediante una clase plantilla `Matrix` que gestiona memoria dinámica para matrices 2D. La Regla de Cinco establece que si una clase necesita definir alguno de los siguientes métodos especiales, probablemente necesite definir los cinco:

- Constructor por copia
- Operador de asignación por copia
- Constructor de movimiento
- Operador de asignación por movimiento
- Destructor

## Archivos principales

- [`includes/Matrix.hpp`](includes/Matrix.hpp): Implementación de la clase plantilla `Matrix<T>`.
- [`src/main.cpp`](src/main.cpp): Ejemplos de uso, incluyendo creación, copia, movimiento y manejo de excepciones.

## Ejecución

Compila el proyecto con CMake y ejecuta el binario generado. El programa muestra en consola los mensajes de cada método especial para visualizar cuándo se invocan.

## Ejemplo de salida esperada

```
--- Matriz de enteros ---
[Constructor normal] this=0x... (2x3)
...
[Constructor copia] this=0x... <- &other=0x... (2x3)
[Constructor movimiento] this=0x... <- &other=0x... (0x0)
...
[Destructor] this=0x... (2x3)
Excepcion capturada: Fila fuera de rango.
```

## ¿Por qué la Regla de Cinco?

Cuando una clase gestiona recursos dinámicos (como memoria con `new`/`delete`), es fundamental definir estos cinco métodos para evitar fugas de memoria, dobles liberaciones o comportamientos indefinidos.

---

**Autor:** Andonys24