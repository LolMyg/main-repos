#include <iostream>
#include <string>
#include <vector>

class BigInteger { //массив больших чисел
public:
    std::vector<short> digits = {};

    void addDigit(short newDigit) { digits.push_back(newDigit); } //добавление числа

    std::vector<short> sum(std::vector<short> firstDigits, std::vector<short> secondDigits) { //сложение
        int maxLen = firstDigits.size() > secondDigits.size() ? firstDigits.size() : secondDigits.size();
        if (firstDigits.size() < maxLen) { 
            int diff = maxLen - firstDigits.size();
            firstDigits.insert(firstDigits.begin(), diff, 0);
        }
        if (secondDigits.size() < maxLen) {
            int diff = maxLen - secondDigits.size();
            secondDigits.insert(secondDigits.begin(), diff, 0);
        }
        std::vector<short> newDigits(maxLen + 1, 0);
        int temp = 0;
        for (int i = maxLen - 1; i >= 0; i--) {
            int res = firstDigits[i] + secondDigits[i] + temp;
            newDigits[i+1] = res % 10;
            temp = res / 10;
        }
        newDigits[0] = temp;
        trim(newDigits);
        return newDigits;
    }

    std::vector<short> sub(std::vector<short> firstDigits, std::vector<short> secondDigits) { //вычитание
        int maxLen = firstDigits.size() > secondDigits.size() ? firstDigits.size() : secondDigits.size();
        if (firstDigits.size() < maxLen) {
            int diff = maxLen - firstDigits.size();
            firstDigits.insert(firstDigits.begin(), diff, 0);
        }
        if (secondDigits.size() < maxLen) {
            int diff = maxLen - secondDigits.size();
            secondDigits.insert(secondDigits.begin(), diff, 0);
        }
        std::vector<short> newDigits(maxLen + 1, 0);
        int temp = 0;
        for (int i = maxLen - 1; i >= 0; i--) {
            int res = firstDigits[i] - secondDigits[i] - temp;
            if (res < 0) { res += 10; temp = 1; }
            else { temp = 0; }
            newDigits[i + 1] = res;
        }
        trim(newDigits);
        return newDigits;
    }

    std::vector<short> mult(std::vector<short> firstDigits, std::vector<short> secondDigits) { //умножение
        std::vector<short> newDigits(firstDigits.size() + secondDigits.size(), 0);
        for (int i = 0; i < firstDigits.size(); ++i) {
            for (int j = 0; j < secondDigits.size(); ++j) {
                newDigits[i + j + 1] += firstDigits[i] * secondDigits[j];
            }
        }
        for (int k = (int)newDigits.size() - 1; k >= 1; k--) {
            newDigits[k - 1] += newDigits[k] / 10;
            newDigits[k] %= 10;
        }
        trim(newDigits);
        return newDigits;
    }

    int comp(std::vector<short> firstDigits, std::vector<short> secondDigits) { //сравнение (больше ли первое второго)
        int maxLen = firstDigits.size() > secondDigits.size() ? firstDigits.size() : secondDigits.size();
        if (firstDigits.size() < maxLen) {
            int diff = maxLen - firstDigits.size();
            firstDigits.insert(firstDigits.begin(), diff, 0);
        }
        if (secondDigits.size() < maxLen) {
            int diff = maxLen - secondDigits.size();
            secondDigits.insert(secondDigits.begin(), diff, 0);
        }
        for (int i = 0; i < maxLen; i++) {
            if (firstDigits[i] < secondDigits[i]) { return -1; }
            if (firstDigits[i] > secondDigits[i]) { return 1; }
        }
        return 0;
    }

    void trim(std::vector<short>& digits) { //удаление ведущих нулей
        while (digits.size() > 1 && digits[0] == 0) {
            digits.erase(digits.begin());
        }
    }

    std::string get(std::vector<short> digits) { //вывод строкой
        std::string string = "\n";
        for (int i = 0; i < digits.size(); i++) {
            string += " " + std::to_string(digits[i]);
        }
        return string;
    }
    

};

int main()
{
    setlocale(LC_ALL, "ru");

    BigInteger bi, bi2;

    bi.addDigit(9); bi.addDigit(8); bi.addDigit(6); //первый массив
    bi2.addDigit(7); bi2.addDigit(6); bi2.addDigit(4); bi2.addDigit(5); //второй массив

    std::cout << bi.get(bi.sum(bi.digits, bi2.digits)) << " сложение";

    std::cout << bi.get(bi.sub(bi2.digits, bi.digits)) << " вычитание";

    std::cout << bi.get(bi.mult(bi.digits, bi2.digits)) << " умножение";

    std::cout << "\n" << bi.comp(bi.digits, bi2.digits) << " сравнение";
}