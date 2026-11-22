#include <iostream>
#include <string>

class Student {
public:
    std::string name = "noname";
    int age = -1;
    double grade = 0;

    Student() { std::cout << "\nStudent(): создан по умолчанию"; } //конструктор по умолчанию

    Student(std::string name, int age, double grade) { 
        this->name = name; this->age = age; this->grade = grade;
        std::cout << "\nStudent(" << name << ", " << age << ", " << grade << "): создан"; } //параметризованный конструктор

    ~Student() { std::cout << "\n~Student(): уничтожен <" << name << ">"; } //деструктор

    void set(std::string newName, int newAge, double newGrade) { name = newName; age = newAge; grade = newGrade; }

    void print() const { std::cout << "\nИмя: " << name << "\nВозраст: " << age << "\nОценка: " << grade; }

};

int main()
{
    setlocale(LC_ALL, "ru");

    std::string name = "Илья";
    int age = 18;
    double grade = 4.75;

    Student s1; //объект, созданный конструктором по умолчанию
    s1.print();

    std::cout << "\n--------------------------------------------------";

    Student s2(name, age, grade); //объект, созданный конструктором с параметрами
    s2.print();

    std::cout << "\n--------------------------------------------------";

    Student s3 = s2; //копирование объекта
    s3.set("Степан", 19, 4.3);
    s3.print();

    std::cout << "\n--------------------------------------------------";
}