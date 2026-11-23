#include <iostream>

void push_back(int value);
void pop_back();
void insert(int index, int value);
void erase(int index);
void reserve();

int main()
{
    setlocale(LC_ALL, "ru");

    int size;
    std::cout << "Введите размер массива: ";
    std::cin >> size;
    if (std::cin.fail() || size < 0) { std::cout << "Ошибка ввода"; return 1; }

    int capacity = size * 2;
    int* data = new int[capacity];

    int* arr = new int[size]; //создание массива arr размера size

    for (int i = 0; i < size; i++) { //запись массива
        std::cout << "Значение массива arr[" << i << "]: ";
        std::cin >> arr[i];
        if (std::cin.fail()) { std::cout << "Ошибка ввода"; return 1; }
    }

    
}

void reserve() {
    if 
}