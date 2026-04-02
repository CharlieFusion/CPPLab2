#include <iostream>
#include <string>
#include <chrono>
#include <fstream>
#include <random>
#include <vector>
#include <iomanip>

#include "../include/search_lib/Student.h"
#include "../include/search_lib/SortedSequence.h"
#include "../include/search_lib/BinarySearch.h"
#include "../include/search_lib/BinaryTree.h"
#include "../include/search_lib/HashTable.h"

// Хеш-функция для строк
int StringHash(const std::string& s) {
    int hash = 0;
    for (char c : s) {
        hash = hash * 31 + static_cast<int>(c);
    }
    return hash;
}

// Функция для генерации случайных студентов
Student GenerateRandomStudent(int id) {
    std::vector<std::string> lastNames = {"Иванов", "Петров", "Сидоров", "Кузнецов", "Смирнов", "Васильев"};
    std::vector<std::string> firstNames = {"Иван", "Петр", "Алексей", "Дмитрий", "Сергей", "Андрей"};
    std::vector<std::string> patronymics = {"Иванович", "Петрович", "Алексеевич", "Дмитриевич", "Сергеевич"};
    std::vector<std::string> groups = {"M25-510", "M25-511", "M25-512", "M25-513", "M25-514", "M25-515", "M25-516", "M25-517"};

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> lastNameDist(0, lastNames.size() - 1);
    std::uniform_int_distribution<> firstNameDist(0, firstNames.size() - 1);
    std::uniform_int_distribution<> patronymicDist(0, patronymics.size() - 1);
    std::uniform_int_distribution<> groupDist(0, groups.size() - 1);
    std::uniform_int_distribution<> yearDist(1990, 2005);
    std::uniform_int_distribution<> monthDist(1, 12);
    std::uniform_int_distribution<> dayDist(1, 28);

    return Student(
            lastNames[lastNameDist(gen)] + (id > 0 ? std::to_string(id) : ""),
            firstNames[firstNameDist(gen)],
            patronymics[patronymicDist(gen)],
            groups[groupDist(gen)],
            yearDist(gen),
            monthDist(gen),
            dayDist(gen)
    );
}

// Функция для измерения времени выполнения
template<typename Func>
long long MeasureTime(Func func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

// Класс для сравнения алгоритмов
class SearchBenchmark {
private:
    SortedSequence<Student> students;
    std::vector<std::string> searchKeys;
    BinarySearch binarySearch;
    BinaryTree<std::string, int> tree;
    HashTable<std::string, int> hashTable;

public:
    SearchBenchmark() : tree(), hashTable(StringHash, 32) {}

    void GenerateTestData(int count) {
        std::cout << "Генерация " << count << " студентов..." << std::endl;

        for (int i = 0; i < count; i++) {
            Student s = GenerateRandomStudent(i);
            students.Add(s);
        }

        // Заполнение дерева и хеш-таблицы
        for (int i = 0; i < students.GetLength(); i++) {
            Student s = students.Get(i);
            tree.Add(s.GetFullName(), i);
            hashTable.Add(s.GetFullName(), i);
        }

        // Подготовка ключей для поиска
        searchKeys.clear();
        for (int i = 0; i < std::min(100, count); i++) {
            int idx = rand() % count;
            searchKeys.push_back(students.Get(idx).GetFullName());
        }
    }

    void RunBinarySearchTest() {
        std::cout << "\n--- Бинарный поиск ---" << std::endl;

        // Тест с делением пополам
        binarySearch.SetDivisionHalf();
        long long totalTime = 0;
        int totalComparisons = 0;
        int foundCount = 0;

        for (const auto& key : searchKeys) {
            Student target;
            for (int i = 0; i < students.GetLength(); i++) {
                if (students.Get(i).GetFullName() == key) {
                    target = students.Get(i);
                    break;
                }
            }

            int comparisons;
            auto time = MeasureTime([&]() {
                int idx = binarySearch.Search(students, target, comparisons);
                if (idx != -1) foundCount++;
            });
            totalTime += time;
            totalComparisons += comparisons;
        }

        std::cout << "  Пополам:" << std::endl;
        std::cout << "    Время: " << totalTime << " мкс" << std::endl;
        std::cout << "    Сравнений: " << totalComparisons << std::endl;
        std::cout << "    Найдено: " << foundCount << "/" << searchKeys.size() << std::endl;

        // Тест с золотым сечением
        binarySearch.SetDivisionGoldenRatio();
        totalTime = 0;
        totalComparisons = 0;
        foundCount = 0;

        for (const auto& key : searchKeys) {
            Student target;
            for (int i = 0; i < students.GetLength(); i++) {
                if (students.Get(i).GetFullName() == key) {
                    target = students.Get(i);
                    break;
                }
            }

            int comparisons;
            auto time = MeasureTime([&]() {
                int idx = binarySearch.Search(students, target, comparisons);
                if (idx != -1) foundCount++;
            });
            totalTime += time;
            totalComparisons += comparisons;
        }

        std::cout << "  Золотое сечение:" << std::endl;
        std::cout << "    Время: " << totalTime << " мкс" << std::endl;
        std::cout << "    Сравнений: " << totalComparisons << std::endl;
        std::cout << "    Найдено: " << foundCount << "/" << searchKeys.size() << std::endl;

        // Тест с пропорцией 2:3
        binarySearch.SetDivisionRatio(2, 3);
        totalTime = 0;
        totalComparisons = 0;
        foundCount = 0;

        for (const auto& key : searchKeys) {
            Student target;
            for (int i = 0; i < students.GetLength(); i++) {
                if (students.Get(i).GetFullName() == key) {
                    target = students.Get(i);
                    break;
                }
            }

            int comparisons;
            auto time = MeasureTime([&]() {
                int idx = binarySearch.Search(students, target, comparisons);
                if (idx != -1) foundCount++;
            });
            totalTime += time;
            totalComparisons += comparisons;
        }

        std::cout << "  Пропорция 2:3:" << std::endl;
        std::cout << "    Время: " << totalTime << " мкс" << std::endl;
        std::cout << "    Сравнений: " << totalComparisons << std::endl;
        std::cout << "    Найдено: " << foundCount << "/" << searchKeys.size() << std::endl;

        // Тест с числами Фибоначчи
        binarySearch.SetDivisionFibonacci(8);
        totalTime = 0;
        totalComparisons = 0;
        foundCount = 0;

        for (const auto& key : searchKeys) {
            Student target;
            for (int i = 0; i < students.GetLength(); i++) {
                if (students.Get(i).GetFullName() == key) {
                    target = students.Get(i);
                    break;
                }
            }

            int comparisons;
            auto time = MeasureTime([&]() {
                int idx = binarySearch.Search(students, target, comparisons);
                if (idx != -1) foundCount++;
            });
            totalTime += time;
            totalComparisons += comparisons;
        }

        std::cout << "  Фибоначчи (n=8):" << std::endl;
        std::cout << "    Время: " << totalTime << " мкс" << std::endl;
        std::cout << "    Сравнений: " << totalComparisons << std::endl;
        std::cout << "    Найдено: " << foundCount << "/" << searchKeys.size() << std::endl;
    }

    void RunBinaryTreeTest() {
        std::cout << "\n--- Бинарное дерево ---" << std::endl;

        long long totalTime = 0;
        int foundCount = 0;

        for (const auto& key : searchKeys) {
            auto time = MeasureTime([&]() {
                if (tree.ContainsKey(key)) {
                    foundCount++;
                    tree.Get(key);
                }
            });
            totalTime += time;
        }

        std::cout << "  Поиск по ключу:" << std::endl;
        std::cout << "    Время: " << totalTime << " мкс" << std::endl;
        std::cout << "    Найдено: " << foundCount << "/" << searchKeys.size() << std::endl;
        std::cout << "    Высота дерева: " << tree.GetHeight() << std::endl;
        std::cout << "    Сбалансировано: " << (tree.IsBalanced() ? "Да" : "Нет") << std::endl;
    }

    void RunHashTableTest() {
        std::cout << "\n--- Хеш-таблица ---" << std::endl;

        long long totalTime = 0;
        int foundCount = 0;

        for (const auto& key : searchKeys) {
            auto time = MeasureTime([&]() {
                if (hashTable.ContainsKey(key)) {
                    foundCount++;
                    hashTable.Get(key);
                }
            });
            totalTime += time;
        }

        std::cout << "  Поиск по ключу:" << std::endl;
        std::cout << "    Время: " << totalTime << " мкс" << std::endl;
        std::cout << "    Найдено: " << foundCount << "/" << searchKeys.size() << std::endl;
        std::cout << "    Количество элементов: " << hashTable.GetCount() << std::endl;
        std::cout << "    Вместимость: " << hashTable.GetCapacity() << std::endl;
        std::cout << "    Коэффициент загрузки: " << hashTable.GetLoadFactor() << std::endl;
    }

    void ExportToCSV(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Не удалось открыть файл: " << filename << std::endl;
            return;
        }

        file << "Размер данных,Бинарный поиск (мкс),Бинарное дерево (мкс),Хеш-таблица (мкс)\n";

        std::vector<int> sizes = {10, 50, 100, 500, 1000, 5000, 10000};

        for (int size : sizes) {
            std::cout << "Тестирование на " << size << " элементах..." << std::endl;

            SortedSequence<Student> testSeq;
            BinaryTree<std::string, int> testTree;
            HashTable<std::string, int> testHash(StringHash, 32);

            for (int i = 0; i < size; i++) {
                Student s = GenerateRandomStudent(i);
                testSeq.Add(s);
                testTree.Add(s.GetFullName(), i);
                testHash.Add(s.GetFullName(), i);
            }

            std::vector<std::string> testKeys;
            for (int i = 0; i < std::min(50, size); i++) {
                int idx = rand() % size;
                testKeys.push_back(testSeq.Get(idx).GetFullName());
            }

            // Бинарный поиск
            BinarySearch bs;
            bs.SetDivisionHalf();
            long long bsTime = 0;
            for (const auto& key : testKeys) {
                Student target;
                for (int j = 0; j < testSeq.GetLength(); j++) {
                    if (testSeq.Get(j).GetFullName() == key) {
                        target = testSeq.Get(j);
                        break;
                    }
                }
                int comparisons;
                auto time = MeasureTime([&]() { bs.Search(testSeq, target, comparisons); });
                bsTime += time;
            }

            // Бинарное дерево
            long long treeTime = 0;
            for (const auto& key : testKeys) {
                auto time = MeasureTime([&]() {
                    if (testTree.ContainsKey(key)) {
                        testTree.Get(key);
                    }
                });
                treeTime += time;
            }

            // Хеш-таблица
            long long hashTime = 0;
            for (const auto& key : testKeys) {
                auto time = MeasureTime([&]() {
                    if (testHash.ContainsKey(key)) {
                        testHash.Get(key);
                    }
                });
                hashTime += time;
            }

            file << size << "," << bsTime << "," << treeTime << "," << hashTime << "\n";
        }

        file.close();
        std::cout << "Результаты экспортированы в " << filename << std::endl;
    }

    void PrintStudents() {
        std::cout << "\n=== Список студентов ===" << std::endl;
        for (int i = 0; i < students.GetLength() && i < 20; i++) {
            std::cout << i << ". " << students.Get(i).ToString() << std::endl;
        }
        if (students.GetLength() > 20) {
            std::cout << "... и еще " << (students.GetLength() - 20) << " студентов" << std::endl;
        }
    }

    void ManualSearch() {
        std::cout << "\n=== Ручной поиск ===" << std::endl;
        std::cout << "Введите ФИО студента для поиска (или 'exit' для выхода): ";

        std::string input;
        std::cin.ignore();
        std::getline(std::cin, input);

        if (input == "exit") return;

        // Бинарный поиск
        Student target;
        bool found = false;
        for (int i = 0; i < students.GetLength(); i++) {
            if (students.Get(i).GetFullName() == input) {
                target = students.Get(i);
                found = true;
                break;
            }
        }

        if (found) {
            std::cout << "\nСтудент найден:" << std::endl;
            std::cout << "  " << target.ToString() << std::endl;

            int comparisons;
            int idx = binarySearch.Search(students, target, comparisons);
            std::cout << "\nБинарный поиск:" << std::endl;
            std::cout << "  Индекс: " << idx << std::endl;
            std::cout << "  Сравнений: " << comparisons << std::endl;

            auto time = MeasureTime([&]() { binarySearch.Search(students, target, comparisons); });
            std::cout << "  Время: " << time << " мкс" << std::endl;

            if (tree.ContainsKey(input)) {
                auto treeTime = MeasureTime([&]() { tree.Get(input); });
                std::cout << "\nБинарное дерево:" << std::endl;
                std::cout << "  Время: " << treeTime << " мкс" << std::endl;
            }

            if (hashTable.ContainsKey(input)) {
                auto hashTime = MeasureTime([&]() { hashTable.Get(input); });
                std::cout << "\nХеш-таблица:" << std::endl;
                std::cout << "  Время: " << hashTime << " мкс" << std::endl;
            }
        } else {
            std::cout << "Студент с ФИО \"" << input << "\" не найден." << std::endl;
        }
    }
};

void PrintMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "   СРАВНЕНИЕ АЛГОРИТМОВ ПОИСКА" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Сгенерировать тестовые данные" << std::endl;
    std::cout << "2. Запустить все тесты" << std::endl;
    std::cout << "3. Выполнить ручной поиск" << std::endl;
    std::cout << "4. Показать список студентов" << std::endl;
    std::cout << "5. Экспортировать результаты в CSV" << std::endl;
    std::cout << "0. Выход" << std::endl;
    std::cout << "Выберите действие: ";
}

int main() {
    std::cout << "Лабораторная работа №2: Алгоритмы поиска" << std::endl;
    std::cout << "Студент: Иванов И.И." << std::endl;
    std::cout << "Группа: ИУ7-11Б" << std::endl;

    SearchBenchmark benchmark;
    bool dataGenerated = false;

    int choice;
    do {
        PrintMenu();
        std::cin >> choice;

        switch (choice) {
            case 1: {
                int count;
                std::cout << "Введите количество студентов для генерации: ";
                std::cin >> count;
                if (count > 0) {
                    benchmark.GenerateTestData(count);
                    dataGenerated = true;
                }
                break;
            }
            case 2:
                if (!dataGenerated) {
                    std::cout << "Сначала сгенерируйте тестовые данные!" << std::endl;
                    break;
                }
                benchmark.RunBinarySearchTest();
                benchmark.RunBinaryTreeTest();
                benchmark.RunHashTableTest();
                break;
            case 3:
                if (!dataGenerated) {
                    std::cout << "Сначала сгенерируйте тестовые данные!" << std::endl;
                    break;
                }
                benchmark.ManualSearch();
                break;
            case 4:
                if (!dataGenerated) {
                    std::cout << "Сначала сгенерируйте тестовые данные!" << std::endl;
                    break;
                }
                benchmark.PrintStudents();
                break;
            case 5:
                if (!dataGenerated) {
                    std::cout << "Сначала сгенерируйте тестовые данные!" << std::endl;
                    break;
                }
                benchmark.ExportToCSV("benchmark_results.csv");
                break;
            case 0:
                std::cout << "До свидания!" << std::endl;
                break;
            default:
                std::cout << "Неверный выбор!" << std::endl;
        }
    } while (choice != 0);

    return 0;
}