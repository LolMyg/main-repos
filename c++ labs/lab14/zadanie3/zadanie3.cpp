#include <iostream>
#include <string>
#include <format>

class Vector {
	int size_ = 0;
	int capacity_ = 0;
	int* arr = new int[capacity_];

	void resize() { //изменение размера
		if (size_ == 0) { capacity_++; }
		else { capacity_ = size_ * 2; }
		int* newarr = new int[capacity_];
		for (int i = 0; i < size_; i++) {
			newarr[i] = arr[i];
		}
		delete[] arr;
		arr = newarr;
	}

public:

	Vector() = default; //конструктор

	~Vector() { delete[] arr; } //деструктор

	Vector(const Vector& other) : size_(other.size_), capacity_(other.capacity_), arr(new int[other.capacity_]) { //конструктор копирования
		for (int i = 0; i < other.size_; i++) {
			arr[i] = other.arr[i];
		}
	}

	Vector& operator=(const Vector& other) { //оператор присваивания
		if (this == &other) return *this;
		int* newarr = new int[other.capacity_];
		for (int i = 0; i < other.size_; i++) {
			newarr[i] = other.arr[i];
		}
		delete[] arr;
		arr = newarr;
		size_ = other.size_;
		capacity_ = other.capacity_;
		return *this;
	}

	bool test(int index) { return index < size_ && index >= 0; } //проверка корректности индекса

	void push_back(int x) { if (size_==capacity_) { resize(); } size_++;arr[size_ - 1] = x; } //добавление элемента в конец
	
	void pop_back() { //удаление последнего элемента
		if (size_ > 0) {
			size_--;
			return;
		}
		std::cout << "\nнулевой массив\n";
		return;
	}

	void insert(int el, int index) { //вставить элемент по индексу
		if (test(index)) {
			if (size_ == capacity_) { resize(); }
			size_++;
			for (int i = size_ - 1; i >= index; i--) {
				arr[i] = arr[i - 1];
			}
			arr[index] = el;
			return;
		}
		std::cout << "\nнекорректный индекс\n";
		return;
	}

	void erase(int index) { //удалить элемент по индексу
		if (index == size_ - 1) { pop_back(); return; }

		if (test(index)) {
			for (int i = index; i < size_-1; i++) {
				arr[i] = arr[i + 1];
			}
			size_--;
			return;
		}
		std::cout << "\nнекорректный индекс\n";
		return;
	}

	int const at(int index) { //получить элемент по индексу
		if (test(index)) { return arr[index]; }
		std::cout << "\nнекорректный индекс\n";
		return 0;
	}
	
	int size() const { return size_; } //получить логический размер массива

	int capacity() const { return capacity_; } //получить фактический размер массива

	std::string const getall() { //получить весь массив
		std::string strarr = "[";
		for (int i = 0; i < size_; i++) {
			strarr += std::format(" {}", arr[i]);
		}
		strarr += " ]\n";
		return strarr;
	}
};


int main() {
	setlocale(LC_ALL, "ru");

	Vector v;

	std::cout << "\nИсходный массив: \n";
	v.push_back(12); v.push_back(13); v.push_back(55); v.push_back(3424); v.push_back(1); v.push_back(76); v.push_back(67);
	std::cout << v.getall();

	std::cout << "\nМассив после удаления последнего элемента: \n";
	v.pop_back();
	std::cout << v.getall();

	std::cout << "\nМассив после вставки 3 элемента: \n";
	v.insert(33, 3);
	std::cout << v.getall();

	std::cout << "\nМассив после удаления 4 элемента: \n";
	v.erase(4);
	std::cout << v.getall();
}