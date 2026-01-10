#include "DynamicArray.hpp"
#include "Matrix.hpp"
#include <iostream>

void testDynamicArray() {
	std::cout << "========================================" << std::endl;
	std::cout << "    PRUEBAS DE DYNAMICARRAY" << std::endl;
	std::cout << "========================================\n" << std::endl;

	// 1. Constructor y append
	std::cout << "1. Constructor y append:" << std::endl;
	DynamicArray<int> arr1;
	arr1.append(10);
	arr1.append(20);
	arr1.append(30);
	arr1.append(40);
	arr1.append(50);
	std::cout << "   arr1: " << arr1 << std::endl;
	std::cout << "   Longitud: " << arr1.getLength() << ", Capacidad: " << arr1.getCapacity() << "\n" << std::endl;

	// 2. Acceso con operador []
	std::cout << "2. Acceso con operador []:" << std::endl;
	std::cout << "   arr1[2] = " << arr1[2] << std::endl;
	arr1[2] = 99;
	std::cout << "   Despues de arr1[2] = 99: " << arr1 << "\n" << std::endl;

	// 3. Constructor de copia
	std::cout << "3. Constructor de copia:" << std::endl;
	DynamicArray<int> arr2(arr1);
	std::cout << "   arr2 (copia de arr1): " << arr2 << std::endl;
	arr2[0] = 111;
	std::cout << "   arr1 (original): " << arr1 << std::endl;
	std::cout << "   arr2 (modificado): " << arr2 << "\n" << std::endl;

	// 4. Operador de asignacion de copia
	std::cout << "4. Operador de asignacion de copia:" << std::endl;
	DynamicArray<int> arr3;
	arr3 = arr1;
	std::cout << "   arr3 = arr1: " << arr3 << "\n" << std::endl;

	// 5. Constructor de movimiento
	std::cout << "5. Constructor de movimiento:" << std::endl;
	DynamicArray<int> arr4(5);
	arr4.append(100);
	arr4.append(200);
	arr4.append(300);
	std::cout << "   arr4 antes del movimiento: " << arr4 << std::endl;
	DynamicArray<int> arr5(std::move(arr4));
	std::cout << "   arr5 (movido desde arr4): " << arr5 << std::endl;
	std::cout << "   arr4 (despues del movimiento): Longitud = " << arr4.getLength() << "\n" << std::endl;

	// 6. Operador de asignacion de movimiento
	std::cout << "6. Operador de asignacion de movimiento:" << std::endl;
	DynamicArray<int> arr6;
	arr6.append(7);
	arr6.append(8);
	arr6.append(9);
	std::cout << "   arr6 antes: " << arr6 << std::endl;
	arr6 = std::move(arr5);
	std::cout << "   arr6 despues (movido desde arr5): " << arr6 << "\n" << std::endl;

	// 7. DynamicArray con strings
	std::cout << "7. DynamicArray con strings:" << std::endl;
	DynamicArray<std::string> arrStr;
	arrStr.append("Hola");
	arrStr.append("Mundo");
	arrStr.append("C++");
	std::cout << "   arrStr: " << arrStr << "\n" << std::endl;
}

void testMatrix() {
	std::cout << "========================================" << std::endl;
	std::cout << "        PRUEBAS DE MATRIX" << std::endl;
	std::cout << "========================================\n" << std::endl;

	// 1. Constructor y llenado de matriz
	std::cout << "1. Creacion y llenado de una matriz 3x3:" << std::endl;
	Matrix<int> mat1(3, 3);
	int contador = 1;
	for (size_t i = 0; i < mat1.getRows(); ++i) {
		for (size_t j = 0; j < mat1.getCols(); ++j) {
			mat1(i, j) = contador++;
		}
	}
	mat1.print();
	std::cout << std::endl;

	// 2. Acceso y modificacion de elementos
	std::cout << "2. Acceso a elementos:" << std::endl;
	std::cout << "   Elemento en (0, 0): " << mat1(0, 0) << std::endl;
	std::cout << "   Elemento en (1, 2): " << mat1(1, 2) << std::endl;
	std::cout << "   Elemento en (2, 2): " << mat1(2, 2) << "\n" << std::endl;

	// 3. Modificacion de elementos
	std::cout << "3. Modificacion de elementos:" << std::endl;
	mat1(1, 1) = 999;
	std::cout << "   Despues de mat1(1, 1) = 999:" << std::endl;
	mat1.print();
	std::cout << std::endl;

	// 4. Getters
	std::cout << "4. Dimensiones de la matriz:" << std::endl;
	std::cout << "   Filas: " << mat1.getRows() << std::endl;
	std::cout << "   Columnas: " << mat1.getCols() << "\n" << std::endl;

	// 5. Matriz con doubles
	std::cout << "5. Matriz 2x4 con doubles:" << std::endl;
	Matrix<double> mat2(2, 4);
	double valor = 1.5;
	for (size_t i = 0; i < mat2.getRows(); ++i) {
		for (size_t j = 0; j < mat2.getCols(); ++j) {
			mat2(i, j) = valor;
			valor += 1.5;
		}
	}
	mat2.print();
	std::cout << std::endl;

	// 6. Matriz de caracteres
	std::cout << "6. Matriz 3x3 de caracteres:" << std::endl;
	Matrix<char> mat3(3, 3);
	char letra = 'A';
	for (size_t i = 0; i < mat3.getRows(); ++i) {
		for (size_t j = 0; j < mat3.getCols(); ++j) {
			mat3(i, j) = letra++;
		}
	}
	mat3.print();
	std::cout << std::endl;
}

int main() {
	try {
		testDynamicArray();
		std::cout << "\n\n";
		testMatrix();

		std::cout << "========================================" << std::endl;
		std::cout << "   TODAS LAS PRUEBAS COMPLETADAS!" << std::endl;
		std::cout << "========================================" << std::endl;

	} catch (const std::exception &e) {
		std::cerr << "\n*** Error: " << e.what() << " ***" << std::endl;
		return 1;
	}

	return 0;
}