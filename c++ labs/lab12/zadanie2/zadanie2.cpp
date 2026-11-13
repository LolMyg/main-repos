#include <iostream>

int main()
{
    setlocale(LC_ALL, "ru");

    int size;
    std::cout << "Введите размер массива: ";
    std::cin >> size;
    if (std::cin.fail() || size < 0) { std::cout << "Ошибка ввода"; return 1; }

    int* arr = new int[size]; //создание массива arr размера size

    for (int i = 0; i < size; i++) { //запись массива
        std::cout << "Значение массива arr[" << i << "]: ";
        std::cin >> arr[i];
        if (std::cin.fail()) { std::cout << "Ошибка ввода"; return 1; }
    }

    int newsize = 0;

    for (int j = 0; j < size; j++) { //подсчет ненулевых элементов
        if (arr[j] != 0) {
            newsize++;
        }
    }

    if (newsize == 0) std::cout << "Все элементы нули";

    int* newarr = new int[newsize]; //создание нового массива
    int zapisano = 0;

    for (int x = 0; x < size; x++) { //запись старых ненулевых значений в новый массив
        if (arr[x] != 0) {
            newarr[zapisano] = arr[x];
            zapisano++;
        }
    }
    
    std::cout << "------------------------------------\n";

    for (int y = 0; y < newsize; y++) { //вывод массива
        std::cout << newarr[y] << '\n';
    }

    delete[] arr, newarr;
    arr = newarr = nullptr;
}