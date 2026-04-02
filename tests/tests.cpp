#include <iostream>
#include <cassert>
#include "../include/search_lib/SortedSequence.h"
#include "../include/search_lib/BinarySearch.h"
#include "../include/search_lib/BinaryTree.h"
#include "../include/search_lib/HashTable.h"

void TestSortedSequence() {
    std::cout << "Тестирование SortedSequence..." << std::endl;

    SortedSequence<int> seq;
    assert(seq.GetLength() == 0);
    assert(seq.GetIsEmpty() == 1);

    seq.Add(5);
    seq.Add(2);
    seq.Add(8);
    seq.Add(1);
    seq.Add(9);

    assert(seq.GetLength() == 5);
    assert(seq.Get(0) == 1);
    assert(seq.Get(1) == 2);
    assert(seq.Get(2) == 5);
    assert(seq.Get(3) == 8);
    assert(seq.Get(4) == 9);

    assert(seq.IndexOf(5) == 2);
    assert(seq.IndexOf(10) == -1);

    std::cout << "  OK" << std::endl;
}

void TestBinarySearch() {
    std::cout << "Тестирование бинарного поиска..." << std::endl;

    SortedSequence<int> seq;
    for (int i = 1; i <= 100; i++) {
        seq.Add(i);
    }

    BinarySearch bs;
    int comparisons;

    // Поиск существующего элемента
    int target = 42;
    int idx = bs.Search(seq, target, comparisons);
    assert(idx == 41);
    assert(comparisons > 0);

    // Поиск несуществующего элемента
    target = 101;
    idx = bs.Search(seq, target, comparisons);
    assert(idx == -1);

    // Различные пропорции деления
    bs.SetDivisionGoldenRatio();
    idx = bs.Search(seq, 42, comparisons);
    assert(idx == 41);

    bs.SetDivisionRatio(2, 3);
    idx = bs.Search(seq, 42, comparisons);
    assert(idx == 41);

    bs.SetDivisionFibonacci(5);
    idx = bs.Search(seq, 42, comparisons);
    assert(idx == 41);

    std::cout << "  OK" << std::endl;
}

void TestBinaryTree() {
    std::cout << "Тестирование бинарного дерева..." << std::endl;

    BinaryTree<std::string, int> tree;

    tree.Add("apple", 10);
    tree.Add("banana", 20);
    tree.Add("cherry", 30);
    tree.Add("date", 40);
    tree.Add("elderberry", 50);

    assert(tree.GetCount() == 5);
    assert(tree.ContainsKey("banana"));
    assert(!tree.ContainsKey("grape"));
    assert(tree.Get("cherry") == 30);
    assert(tree.IsBalanced());

    tree.Remove("banana");
    assert(tree.GetCount() == 4);
    assert(!tree.ContainsKey("banana"));

    std::cout << "  OK" << std::endl;
}

void TestHashTable() {
    std::cout << "Тестирование хеш-таблицы..." << std::endl;

    auto hashFunc = [](const std::string& s) {
        int hash = 0;
        for (char c : s) hash = hash * 31 + c;
        return hash;
    };

    HashTable<std::string, int> ht(hashFunc, 8);

    ht.Add("one", 1);
    ht.Add("two", 2);
    ht.Add("three", 3);
    ht.Add("four", 4);

    assert(ht.GetCount() == 4);
    assert(ht.ContainsKey("two"));
    assert(!ht.ContainsKey("five"));
    assert(ht.Get("three") == 3);

    ht.Remove("two");
    assert(ht.GetCount() == 3);
    assert(!ht.ContainsKey("two"));

    // Проверка перестройки
    for (int i = 0; i < 20; i++) {
        ht.Add("key" + std::to_string(i), i);
    }
    assert(ht.GetCount() == 23);
    assert(ht.GetCapacity() > 8);

    std::cout << "  OK" << std::endl;
}

int main() {
    std::cout << "Запуск тестов..." << std::endl;

    TestSortedSequence();
    TestBinarySearch();
    TestBinaryTree();
    TestHashTable();

    std::cout << "\nВсе тесты пройдены успешно!" << std::endl;

    return 0;
}
