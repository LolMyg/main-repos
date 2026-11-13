#include <iostream>
#include <string>

class Student { //публичный класс с данными студента
public:

    std::string name = "noname";
    int age = -1;
    double grade = 0.0;

    void set(std::string newName, int newAge, double newGrade) { name = newName; age = newAge; grade = newGrade; } //функция заполнения

    void print() { std::cout << "Имя: " << name << "\nВозраст: " << age << "\nОценка: " << grade; } //функция вывода
};

int main()
{
    setlocale(LC_ALL, "ru");

    std::string name = "Илья";
    int age = 18;
    double grade = 4.75;

    Student s; //создание объекта s

    s.set(name, age, grade);
    s.print();
}