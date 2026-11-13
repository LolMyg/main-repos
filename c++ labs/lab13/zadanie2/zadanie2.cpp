#include <iostream>
#include <string>
#include <vector>

class Student { //класс с данными студента
private:

    std::string name = "noname";
    int age = -1;
    std::vector<double> grades;

public:

    void addGrade(double newGrade) { grades.push_back(newGrade); } //функция добавления оценки

    double getAverage() const { //функция выдачи среднего арифметического оценок
        if (grades.empty()) return 0;
        double sum = 0;
        for (int i = 0; i < grades.size(); i++) { sum += grades[i]; }
        return sum / grades.size();
    }

    void set(std::string newName, int newAge) { name = newName; age = newAge; } //функция заполнения

    void print() { std::cout << "Имя: " << name << "\nВозраст: " << age << "\nОценка: " << getAverage(); } //функция вывода
};

int main()
{
    setlocale(LC_ALL, "ru");

    std::string name = "Илья";
    int age = 18;

    Student s; //создание объекта s

    s.set(name, age);

    s.addGrade(4);
    s.addGrade(3);
    s.addGrade(5);

    s.print();
}