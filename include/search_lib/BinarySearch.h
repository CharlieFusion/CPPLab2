#ifndef LAB2_2_BINARYSEARCH_H
#define LAB2_2_BINARYSEARCH_H
#include <functional>
#include <cmath>

class BinarySearch {
public:
    // Типы пропорций деления
    enum class DivisionType {
        HALF,           // Пополам
        GOLDEN_RATIO,   // Золотое сечение
        RATIO_PAIR,     // Пара чисел
        FIBONACCI       // Числа Фибоначчи
    };

private:
    DivisionType divisionType;
    int ratioA;
    int ratioB;
    int fibonacciN;

    // Вычисление точки деления
    int GetDivisionPoint(int left, int right) const {
        int length = right - left;

        switch (divisionType) {
            case DivisionType::HALF:
                return left + length / 2;

            case DivisionType::GOLDEN_RATIO: {
                const double phi = (1.0 + std::sqrt(5.0)) / 2.0;
                return left + static_cast<int>(length / phi);
            }

            case DivisionType::RATIO_PAIR:
                if (ratioA == 0 || ratioB == 0) return left + length / 2;
                return left + length * ratioA / (ratioA + ratioB);

            case DivisionType::FIBONACCI: {
                int fib = GetFibonacci(fibonacciN);
                return left + length * fib / GetFibonacci(fibonacciN + 2);
            }

            default:
                return left + length / 2;
        }
    }

    int GetFibonacci(int n) const {
        if (n <= 0) return 0;
        if (n == 1) return 1;
        int a = 0, b = 1;
        for (int i = 2; i <= n; i++) {
            int c = a + b;
            a = b;
            b = c;
        }
        return b;
    }

public:
    BinarySearch() : divisionType(DivisionType::HALF), ratioA(1), ratioB(1), fibonacciN(5) {}

    void SetDivisionHalf() {
        divisionType = DivisionType::HALF;
    }

    void SetDivisionGoldenRatio() {
        divisionType = DivisionType::GOLDEN_RATIO;
    }

    void SetDivisionRatio(int a, int b) {
        divisionType = DivisionType::RATIO_PAIR;
        ratioA = a;
        ratioB = b;
    }

    void SetDivisionFibonacci(int n) {
        divisionType = DivisionType::FIBONACCI;
        fibonacciN = n;
    }

    // Шаблонный метод поиска
    template<typename T>
    int Search(const T* array, int size, const T& key, int& comparisons) const {
        comparisons = 0;
        int left = 0;
        int right = size - 1;

        while (left <= right) {
            comparisons++;
            int mid = GetDivisionPoint(left, right);

            if (array[mid] == key) {
                return mid;
            } else if (array[mid] < key) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }

    template<typename T>
    int Search(const SortedSequence<T>& seq, const T& key, int& comparisons) const {
        comparisons = 0;
        int left = 0;
        int right = seq.GetLength() - 1;

        while (left <= right) {
            comparisons++;
            int mid = GetDivisionPoint(left, right);
            T current = seq.Get(mid);

            if (current == key) {
                return mid;
            } else if (current < key) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }
};

#endif //LAB2_2_BINARYSEARCH_H
