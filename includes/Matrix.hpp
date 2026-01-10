#ifndef MATRIX
#define MATRIX

#include "DynamicArray.hpp"
#include <iomanip>
#include <iostream>

/* FORMULA DE INDEXACIÓN (Row-Major Order):
	   Para mapear una matriz 2D en un arreglo 1D:
	   Índice = (fila_actual * total_columnas) + columna_actual

	   Ejemplo Matriz 3x3 para elemento (1, 2):
	   (1 * 3) + 2 = 5  -> El elemento 6 está en la posición 5 del array.
*/

template <typename T> class Matrix {
  private:
	//  ==== Atributos ====
	DynamicArray<T> data;
	size_t rows;
	size_t cols;

  public:
	//   ==== Constructores ====
	// Constructor normal
	Matrix(size_t r, size_t c);

	//   ==== Sobrecarga de Operadores ====
	// Acceso a elementos: matriz(fila, columna)
	T &operator()(size_t r, size_t c);
	// Versión de solo lectura
	const T &operator()(size_t r, size_t c) const;

	//  ==== Getters y Setters ====
	size_t getRows() const;
	size_t getCols() const;

	// ==== Metodos Publicos ====
	// Método para imprimir la matriz de forma elegante
	void print() const;
};

//  ==== Constructores ====
// Constructor: Inicializa el DynamicArray con el tamaño total (r * c)
template <typename T> Matrix<T>::Matrix(size_t r, size_t c) : rows(r), cols(c), data(r * c) {
	// Llenamos el len del DynamicArray para que coincida con la capacidad inicial
	// Esto es necesario para que el operador [] de DynamicArray no lance error
	for (size_t i = 0; i < (r * c); ++i) {
		data.append(T()); // Inicializa con el valor por defecto (0 para números)
	}
}

//  ==== Sobrecarga de Operadores ====
template <typename T> T &Matrix<T>::operator()(size_t r, size_t c) {
	if (r >= rows || c >= cols) {
		throw std::out_of_range("Indice de matriz fuera de rango");
	}
	// Aplicamos la formula: (fila * total_columnas) + columna
	return data[r * cols + c];
}

template <typename T> const T &Matrix<T>::operator()(size_t r, size_t c) const {
	if (r >= rows || c >= cols) {
		throw std::out_of_range("Indice de matriz fuera de rango (const)");
	}
	return data[r * cols + c];
}

//  ==== Getters Y setters ====
template <typename T> size_t Matrix<T>::getRows() const { return rows; }
template <typename T> size_t Matrix<T>::getCols() const { return cols; }

// ==== Metodos Publicos ====
template <typename T> void Matrix<T>::print() const {
	for (size_t i = 0; i < rows; ++i) {
		std::cout << "[ ";
		for (size_t j = 0; j < cols; ++j) {
			std::cout << std::setw(4) << (*this)(i, j) << " ";
		}
		std::cout << "]" << std::endl;
	}
}

#endif