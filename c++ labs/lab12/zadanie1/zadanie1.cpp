#include <iostream>

int main()
{
    setlocale(LC_ALL, "ru");

    int size, count = 0;
    std::cout << "Введите размер массива: ";
    std::cin >> size;
    if (std::cin.fail() || size < 0) { std::cout << "Ошибка ввода"; return 1; }

    int* arr = new int[size]; //создание массива arr размера size

    for (int i = 0; i < size; i++) { //запись массива
        std::cout << "Значение массива arr[" << i << "]: ";
        std::cin >> arr[i];
        if (std::cin.fail()) { std::cout << "Ошибка ввода"; return 1; }
    }

    for (int j = 0; j < size; j++) { //проверка на четность
        if (arr[j] % 2 == 0) {
            count += 1;
        }
    }
    std::cout << "Колличество четных элементов: " << count;

    delete[] arr;
    arr = nullptr;
}