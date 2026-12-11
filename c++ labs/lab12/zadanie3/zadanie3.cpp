#include <iostream>
#include <string>
#include <format>

class Vector {
	int size = 0;
	int* arr = new int[size];

	void resize(int y) { //изменение размера
		size += y;
		int* newarr = new int[size];
		for (int i = 0; i < size; i++) {
			newarr[i] = arr[i];
		}
		delete[] arr;
		arr = newarr;
	}

public:

	bool test(int index) { return index < size && index >= 0; } //проверка корректности индекса

	void push_back(int x) { resize(1); arr[size - 1] = x; } //добавление элемента в конец

	void pop_back() { //удаление последнего элемента
		if (size > 0) { resize(-1); return; }
		std::cout << "нулевой массив";
		return;
	} 

	void insert(int el, int index) { //вставить элемент по индексу
		if (test(index)) {
			resize(1);
			for (int i = size - 1; i >= index; i--) {
				arr[i] = arr[i - 1];
			}
			arr[index] = el;
			return;
		}
		std::cout << "некорректный индекс";
		return;
	}

	void erase(int index) { //удалить элемент по индексу
		if (index == size - 1) { pop_back(); }
		if (test(index)) {
			for (int i = index; i < size; i++) {
				arr[i] = arr[i + 1];
			}
			resize(-1);
			return;
		}
		std::cout << "некорректный индекс";
		return;
	}

	int const get(int index) { //получить элемент по индексу
		if (test(index)) { return arr[index]; }
		std::cout << "\nнекорректный индекс\n";
		return 0;
	}

	std::string const getall() { //получить весь массив
		std::string strarr = "[";
		for (int i = 0; i < size; i++) {
			strarr += std::format(" {}",arr[i]);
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