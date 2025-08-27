#include "Matrix.hpp"
#include <iostream>

int main() {
	std::cout << "--- Matriz de enteros ---" << std::endl;
	Matrix<int> mi(2, 3);
	mi(0, 0) = 1;
	mi(0, 1) = 2;
	mi(0, 2) = 3;
	mi(1, 0) = 4;
	mi(1, 1) = 5;
	mi(1, 2) = 6;
	mi.printMatrix();

	std::cout << "--- Transpuesta de enteros ---" << std::endl;
	Matrix<int> miT = Matrix<int>::transpose(mi);
	miT.printMatrix();

	std::cout << "--- Matriz de doubles ---" << std::endl;
	Matrix<double> md(2, 2);
	md(0, 0) = 3.14;
	md(0, 1) = 2.71;
	md(1, 0) = 1.41;
	md(1, 1) = 1.73;
	md.printMatrix();

	std::cout << "--- Matriz de strings ---" << std::endl;
	Matrix<std::string> ms(2, 2);
	ms(0, 0) = "Hola";
	ms(0, 1) = "Mundo";
	ms(1, 0) = "C++";
	ms(1, 1) = "Templates";
	ms.printMatrix();

	std::cout << "--- Copia y movimiento ---" << std::endl;
	Matrix<std::string> ms2 = ms;			  // copia
	Matrix<std::string> ms3 = std::move(ms2); // movimiento
	ms3.printMatrix();

	std::cout << "--- Acceso seguro (excepcion) ---" << std::endl;
	try {
		std::cout << ms3(5, 5) << std::endl; // fuera de rango
	} catch (const std::out_of_range &e) {
		std::cout << "Excepcion capturada: " << e.what() << std::endl;
	}

	return 0;
}