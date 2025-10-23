#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <locale> 

// Класс для управления логикой программы
class NumberProcessor {
private:
    std::vector<int> numbers; // по зд: поле - контейнер для целых чисел

public:
    // по зд: метод загрузки чисел из файла
    bool loadNumbersFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
            return false; // по зд: защита от ошибок
        }

        int num;
        while (file >> num) {
            numbers.push_back(num);
        }
        file.close();
        return true;
    }

    // по зд: метод вывода содержимого контейнера через итератор
    void printNumbers() const {
        for (auto it = numbers.begin(); it != numbers.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
    }

    // по зд: метод выполнения сортировки с предикатом
    void sortNumbers() {
        std::sort(numbers.begin(), numbers.end(), [](int a, int b) {
            // Извлечение цифр для числа a
            int last_a = a % 10;
            int second_a = (a / 10) % 10;
            int first_a = a / 100;

            // Извлечение цифр для числа b
            int last_b = b % 10;
            int second_b = (b / 10) % 10;
            int first_b = b / 100;

            // по зд: сортировка по последней цифре
            if (last_a != last_b) {
                return last_a < last_b;
            }
            // по зд: если последние равны, сортировка по второй
            if (second_a != second_b) {
                return second_a < second_b;
            }
            // по зд: если последние и вторые равны, сортировка по первой
            return first_a < first_b;
            });
    }

    // по зд: геттер для проверки результата
    const std::vector<int>& getNumbers() const {
        return numbers;
    }
};

int main() {
    // по зд: установка русской локализации
    setlocale(LC_ALL, "Russian");

    NumberProcessor processor; // по зд: создание экземпляра класса

    // по зд: загрузка чисел из файла
    if (!processor.loadNumbersFromFile("input.txt")) {
        return 1; // по зд: выход при ошибке
    }

    // по зд: вывод содержимого контейнера до сортировки
    std::cout << "Содержимое контейнера до сортировки:" << std::endl;
    processor.printNumbers();

    // по зд: выполнение сортировки
    processor.sortNumbers();

    // по зд: вывод содержимого контейнера после сортировки
    std::cout << "Содержимое контейнера после сортировки:" << std::endl;
    processor.printNumbers();

    return 0;
}