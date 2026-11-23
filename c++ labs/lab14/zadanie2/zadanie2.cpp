#include <iostream>
#include <string>
#include <vector>

class Student {
    std::string name = "noname";
    int age = -1;
    std::vector<double> grades;
public:

    Student() { std::cout << "\nStudent(): создан по умолчанию"; }

    Student(const std::string& name, int age) : name(name), age(age) { std::cout << "\nStudent(" << name << ", " << age << "): создан"; }

    ~Student() { std::cout << "\n~Student(): уничтожен <" << name << ">"; }

    Student(const Student& other) : name(other.name), age(other.age), grades(other.grades) { std::cout << "\nStudent(const Student&): скопирован <" << name << ">"; }

    double getAverage() const {
        if (grades.empty()) return 0;
        double sum = 0;
        for (size_t i = 0; i < grades.size(); i++) { sum += grades[i]; }
        return sum / grades.size();
    }

    void addGrade(double newGrade) { grades.push_back(newGrade); std::cout << "\nОценка добавлена(" << newGrade << ")"; }

    void set(const std::string& newName, int newAge) { name = newName; age = newAge; std::cout << "\nИмя и возраст изменены"; }

    void print() const { std::cout << "\nВывод:" << "\nИмя: " << name << "\nВозраст: " << age << "\nОценка: " << getAverage(); }

};

void fun(Student s) { std::cout << "\nStudent передан в функцию"; s.set("Проверка функции", 20); s.print(); }

Student returnfun(const Student& s) { return s; }

int main()
{
    setlocale(LC_ALL, "ru");

    std::string name = "Илья";
    int age = 18;
    double grade = 4.75;

    std::cout << "\n--------------------------------------------------Создание по умолчанию:";

    Student s0;
    s0.print();

    std::cout << "\n--------------------------------------------------Создание с параметрами:";

    Student s1(name, age);
    s1.addGrade(grade);
    s1.print();

    std::cout << "\n--------------------------------------------------Копирование:";

    Student s2(s1);
    s2.set("Степан", 19);
    s2.addGrade(5);
    s2.addGrade(3);
    s2.print();

    std::cout << "\n--------------------------------------------------Передача в функцию:";

    fun(s2);

    std::cout << "\n--------------------------------------------------Возврат из функции:";

    Student s4 = returnfun(s0);
    s4.set("Проверка функции возврата", 123);
    s4.print();

    std::cout << "\n--------------------------------------------------Деструкторы:";
}