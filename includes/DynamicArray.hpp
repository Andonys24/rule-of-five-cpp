#ifndef ARRAY
#define ARRAY

#include <exception>
#include <iostream>
#include <stdexcept>

template <typename T> class DynamicArray {
  private:
	//  ==== Atributos ====
	size_t cap;
	size_t len;
	T *array;

	// ==== Metodos Privados ====
	void generateArray();
	void deleteArray();
	void copyElementFrom(const DynamicArray<T> &other);
	void copyRawData(T *src, size_t count);
	void resize(size_t newCap);

  public:
	//   ==== Constructores ====
	// Contructor normal
	DynamicArray();
	DynamicArray(size_t cap);
	// Contructor de copia
	DynamicArray(const DynamicArray<T> &other);
	// Contructor de movimiento
	DynamicArray(DynamicArray<T> &&other) noexcept;

	//   ==== Sobrecarga de Operadores ====
	// Operador de asignacion de copia
	DynamicArray &operator=(const DynamicArray<T> &other);
	// Operador de asignacion de movimiento
	DynamicArray &operator=(DynamicArray<T> &&other) noexcept;
	// Escritura de datos
	T &operator[](size_t index);
	const T &operator[](size_t index) const;

	// Destructor
	~DynamicArray();

	//  ==== Getters y Setters ====
	size_t getLength() const;
	size_t getCapacity() const;

	// ==== Metodos Publicos ====
	void append(const T &value);
};

//  ==== Constructores ====
template <typename T> DynamicArray<T>::DynamicArray() : cap(0), len(0), array(nullptr) { generateArray(); }
template <typename T> DynamicArray<T>::DynamicArray(size_t cap) : cap(cap), len(0), array(nullptr) { generateArray(); }

//  ==== Constructor de Copia ====
template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray<T> &other) : cap(other.cap), len(other.len), array(nullptr) {
	this->generateArray();
	this->copyElementFrom(other);
}
//  ==== Constructor de Movimiento ====
template <typename T> DynamicArray<T>::DynamicArray(DynamicArray<T> &&other) noexcept : cap(0), len(0), array(nullptr) {
	// Mover los recursos del otro objeto
	this->cap = other.cap;
	this->len = other.len;
	this->array = other.array;

	// Anular el puntero del objeto original
	other.array = nullptr;
	other.cap = 0;
	other.len = 0;
}

//  ==== Destructor ====
template <typename T> DynamicArray<T>::~DynamicArray() {
	deleteArray();
	len = 0;
	cap = 0;
}

//  ==== Metodos Privados ====
template <typename T> void DynamicArray<T>::copyElementFrom(const DynamicArray<T> &other) {
	this->copyRawData(other.array, other.len);
}

template <typename T> void DynamicArray<T>::copyRawData(T *src, size_t count) {
	if (!src || count == 0)
		return;
	// 'src' Apunta al inicio del array original
	T *dest = this->array; // Apunta al inicio del array
	T *end = src + count;  // Apunta justo despues del ultimo elemento valido

	// Bucle de copia (estilo bajo nivel)
	while (src < end) {
		*dest = *src; // Copiar el contenido de la direccion src a dest
		dest++;		  // Mover el puntero de destino al siguiente espacio
		src++;		  // Mover el puntero de origen al siguiente elemento
	}
}

// Reservar espacio en el arreglo segun las dimenciones
template <typename T> void DynamicArray<T>::generateArray() {
	if (array != nullptr) // Proteccion contra fugas
		return;

	if (cap == 0) { // Validacion de capacidad minima
		array = nullptr;
		return;
	}

	// Reserva real
	try {
		array = new T[cap];
	} catch (const std::bad_alloc &e) {
		array = nullptr;
		cap = 0;
		throw;
	}
}

// Liberar memoria del arreglo
template <typename T> void DynamicArray<T>::deleteArray() {
	if (array != nullptr) {
		delete[] array;
		array = nullptr;
	}
}

// Redimenciona el arreglo cuando se quede sin espacio
template <typename T> void DynamicArray<T>::resize(size_t newCap) {
	// Guardar el viejo puntero
	T *oldArray = this->array;

	// Cambiar capacidad y pedir memoria nueva
	this->cap = newCap;
	this->array = nullptr;
	this->generateArray();

	// Si ahi datos los movemos
	this->copyRawData(oldArray, this->len);

	// Limpiar
	if (oldArray != nullptr)
		delete[] oldArray;
}

// ==== Metodos Privados ====
template <typename T> void DynamicArray<T>::append(const T &value) {
	if (len >= cap) {
		size_t newCap = (cap == 0) ? 2 : cap * 2;
		this->resize(newCap);
	}

	array[len] = value;
	len++;
}

//  ==== Getters Y setters ====
template <typename T> size_t DynamicArray<T>::getCapacity() const { return cap; }
template <typename T> size_t DynamicArray<T>::getLength() const { return len; }

//  ==== Sobrecarga de Operadores ====

// Operador de asignacion de copia
template <typename T> DynamicArray<T> &DynamicArray<T>::operator=(const DynamicArray<T> &other) {
	if (this != &other) {	  // Validar que los obj sean diferentes
		if (array != nullptr) // Si el array contiene algo se libera
			this->deleteArray();

		// Copiar los datos
		this->cap = other.cap;
		this->len = other.len;

		this->generateArray();
		this->copyElementFrom(other);
	}

	return *this;
}

// Operador de asignacion de movimiento
template <typename T> DynamicArray<T> &DynamicArray<T>::operator=(DynamicArray<T> &&other) noexcept {
	if (this != &other) {
		this->deleteArray();

		// 'Robar' el recurso
		this->cap = other.cap;
		this->len = other.len;
		this->array = other.array;

		// Anular el puntero del objeto original
		other.array = nullptr;
		other.cap = 0;
		other.len = 0;
	}

	return *this;
}

// Para modificar: array[0] = 5;
template <typename T> T &DynamicArray<T>::operator[](size_t index) {
	if (index >= len)
		throw std::out_of_range("Index out of bounds");

	return array[index];
}

template <typename T> const T &DynamicArray<T>::operator[](size_t index) const {
	if (index >= len)
		throw ::std::out_of_range("Index out of bounds (const)");

	return array[index];
}

template <typename T> std::ostream &operator<<(std::ostream &os, const DynamicArray<T> &da) {
	os << "[";
	for (size_t i = 0; i < da.getLength(); ++i) {
		os << da[i] << (i == da.getLength() - 1 ? "" : " ");
	}
	os << "]";
	return os;
}

#endif