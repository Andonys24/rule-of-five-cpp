#ifndef MATRIX
#define MATRIX

#include <iostream>

template <typename T> class Matrix {
  private:
	//  ==== Atributos ====
	int rows;
	int columns;
	T **matrix;

	//  ==== Metodos Privados ====
	void generateMatrix();
	void deleteMatrix();
	void copyElementFrom(const Matrix<T> &other);

  public:
	//   ==== Constructores ====
	// Contructor
	Matrix(int rows, int colums);
	// Constructor de copia
	Matrix(const Matrix<T> &other);
	// Contructor de movimiento
	Matrix(Matrix<T> &&other) noexcept;

	//   ==== Operadores ====
	// Operador de asignacion de copia
	Matrix &operator=(const Matrix<T> &other);
	// Operador de asignacion de movimiento
	Matrix &operator=(Matrix<T> &&other) noexcept;

	//   ==== Destructor ====
	~Matrix();

	//  ==== Getters y Setters ====
	int getRows() const;
	int getColumns() const;

	//  ==== Metodos de Instancia ====
	void printMatrix() const;

	//  ==== Metodos Staticos ====
	static Matrix<T> transpose(const Matrix<T> &m);

	//  ==== Sobrecargas de Operadores ====
	T &operator()(int row, int column);
	const T &operator()(int row, int column) const;
};

//  ==== Constructores ====

// Contructor normal
template <typename T> Matrix<T>::Matrix(int rows, int columns) : rows(rows), columns(columns), matrix(nullptr) {
	std::cout << "[Constructor normal] this=" << this << " (" << rows << "x" << columns << ")" << std::endl;
	this->generateMatrix();
}

// Constructor de Copia
template <typename T>
Matrix<T>::Matrix(const Matrix<T> &other) : rows(other.rows), columns(other.columns), matrix(nullptr) {
	std::cout << "[Constructor copia] this=" << this;
	std::cout << " <- &other=" << &other << " (" << rows << "x" << columns << ")" << std::endl;
	this->generateMatrix();
	this->copyElementFrom(other);
}

// Contructor de Movimiento
template <typename T> Matrix<T>::Matrix(Matrix<T> &&other) noexcept : rows(0), columns(0), matrix(nullptr) {
	std::cout << "[Constructor movimiento] this=" << this;
	std::cout << " <- &other=" << &other << " (" << rows << "x" << columns << ")" << std::endl;
	// Mover el recurso del otro objeto
	rows = other.rows;
	columns = other.columns;
	matrix = other.matrix;

	// Anular el puntero del objeto original (other)
	other.matrix = nullptr;
	other.rows = 0;
	other.columns = 0;
}

//  ==== Operadores de Asignacion ====

// Operador de asignacion de copia
template <typename T> Matrix<T> &Matrix<T>::operator=(const Matrix<T> &other) {
	std::cout << "[Asignacion copia] this=" << this;
	std::cout << " <- &other=" << &other << " (" << rows << "x" << columns << ")" << std::endl;
	// Validar que los objetos sean diferentes
	if (this != &other) {
		// Limpiar los recursos actuales
		if (matrix != nullptr)
			this->deleteMatrix();

		// Copiar dimensiones
		rows = other.rows;
		columns = other.columns;

		this->generateMatrix();
		this->copyElementFrom(other);
	}

	return *this;
}

// Operador de asignacion de Movimiento
template <typename T> Matrix<T> &Matrix<T>::operator=(Matrix<T> &&other) noexcept {
	std::cout << "[Asignacion movimiento] this=" << this;
	std::cout << " <- &other=" << &other << " (" << rows << "x" << columns << ")" << std::endl;
	if (this != &other) {
		// Liberar los recursos
		this->deleteMatrix();

		// 'Robar' el recurso
		rows = other.rows;
		columns = other.columns;
		matrix = other.matrix;

		// Anular el puntero del objeto original (other)
		other.matrix = nullptr;
		other.rows = 0;
		other.columns = 0;
	}

	return *this;
}

//  ==== Destructor ====
template <typename T> Matrix<T>::~Matrix() {
	std::cout << "[Destructor] this=" << this << " (" << rows << "x" << columns << ")" << std::endl;
	if (matrix != nullptr)
		this->deleteMatrix();
	rows = 0;
	columns = 0;
}

//  ==== Getters Y setters ====
template <typename T> int Matrix<T>::getRows() const { return rows; }

template <typename T> int Matrix<T>::getColumns() const { return columns; }

//  ==== Metodos Privados ====
template <typename T> void Matrix<T>::copyElementFrom(const Matrix<T> &other) {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < columns; j++) {
			matrix[i][j] = other.matrix[i][j];
		}
	}
}

// Reservar espacios para la matriz segun las dimensiones
template <typename T> void Matrix<T>::generateMatrix() {
	// Declarar punteros de punteros (filas)
	matrix = new T *[rows];

	// Asignar memoria para cada fila (columnas)
	for (int i = 0; i < rows; i++) {
		matrix[i] = new T[columns];
		// Llenarla con valores por defecto
		for (int j = 0; j < columns; j++) {
			matrix[i][j] = T{};
		}
	}
}

// Liberar memoria de la matriz
template <typename T> void Matrix<T>::deleteMatrix() {
	for (int i = 0; i < rows; i++)
		delete[] matrix[i]; // Liberar cada fila

	delete[] matrix; // Liberar el array de punteros
	matrix = nullptr;
}

//  ==== Metodos de Instancia ====
template <typename T> void Matrix<T>::printMatrix() const {
	// Imprimir la matriz sin formato de ancho fijo para ser genérico
	std::cout << std::endl;
	for (int i = 0; i < rows; ++i) {
		std::cout << "| ";
		for (int j = 0; j < columns; ++j) {
			std::cout << matrix[i][j] << " ";
		}
		std::cout << "|\n";
	}
	std::cout << std::endl;
}

//  ==== Metodos Estaticos ====
template <typename T> Matrix<T> Matrix<T>::transpose(const Matrix<T> &m) {
	Matrix<T> result(m.columns, m.rows);
	for (int i = 0; i < m.rows; i++) {
		for (int j = 0; j < m.columns; j++) {
			result.matrix[j][i] = m.matrix[i][j];
		}
	}
	return result;
}

//  ==== Sobrecargas de Operadores ====
template <typename T> T &Matrix<T>::operator()(int row, int column) {
	if (row < 0 || row >= rows)
		throw std::out_of_range("Fila fuera de rango.");

	if (column < 0 || column >= columns)
		throw std::out_of_range("Columna fuera de rango.");

	return matrix[row][column];
}

template <typename T> const T &Matrix<T>::operator()(int row, int column) const {
	if (row < 0 || row >= rows)
		throw std::out_of_range("Fila fuera de rango.");

	if (column < 0 || column >= columns)
		throw std::out_of_range("Columna fuera de rango.");

	return matrix[row][column];
}

#endif