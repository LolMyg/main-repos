#include <iostream>
#include <string>
#include <vector>

class BigInteger { //класс больших чисел
private:

    std::vector<int> digits = {0};

public:

    void addDigit(int newDigit) { digits.push_back(newDigit); }
    
};

int main()
{
    setlocale(LC_ALL, "ru");

    BigInteger bi; //создание объекта bi


}