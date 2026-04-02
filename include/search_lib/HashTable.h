#ifndef LAB2_2_HASHTABLE_H
#define LAB2_2_HASHTABLE_H

#include "IDictionary.h"
#include "../sequence_lib/ArraySequence.h"
#include <functional>
#include <cmath>

template<typename TKey, typename TElement>
class HashTable : public IDictionary<TKey, TElement> {
private:
    struct Entry {
        TKey key;
        TElement value;
        bool isActive;

        Entry() : isActive(false) {}
        Entry(const TKey& k, const TElement& v) : key(k), value(v), isActive(true) {}
        bool operator==(Entry e1) { return value == e1.value; }
    };

    ArraySequence<Entry>* table;
    int count;
    int capacity;
    std::function<int(const TKey&)> hashFunction;

    // Коэффициенты для перестройки
    static constexpr double SHRINK_FACTOR = 4.0;
    static constexpr double EXPAND_FACTOR = 2.0;
    static constexpr double LOAD_FACTOR_MAX = 0.75;
    static constexpr double LOAD_FACTOR_MIN = 0.25;

    int Hash(const TKey& key) const {
        return std::abs(hashFunction(key)) % capacity;
    }

    int Probe(int index, int attempt) const {
        // Линейное пробирование
        return (index + attempt) % capacity;
    }

    void Rehash(int newCapacity) {
        ArraySequence<Entry>* oldTable = table;
        int oldCapacity = capacity;

        capacity = newCapacity;
        table = new ArraySequence<Entry>();
        for (int i = 0; i < capacity; i++) {
            Entry emptyEntry;
            table->Append(emptyEntry);
        }
        count = 0;

        for (int i = 0; i < oldCapacity; i++) {
            Entry entry = oldTable->Get(i);
            if (entry.isActive) {
                Add(entry.key, entry.value);
            }
        }

        delete oldTable;
    }

    void CheckAndRehash() {
        double loadFactor = static_cast<double>(count) / capacity;

        if (loadFactor >= LOAD_FACTOR_MAX) {
            Rehash(static_cast<int>(capacity * EXPAND_FACTOR));
        } else if (loadFactor <= LOAD_FACTOR_MIN && capacity > 1) {
            int newCapacity = std::max(1, static_cast<int>(capacity / SHRINK_FACTOR));
            if (newCapacity < capacity) {
                Rehash(newCapacity);
            }
        }
    }

public:
    HashTable(std::function<int(const TKey&)> hashFunc, int initialCapacity = 16)
            : count(0), capacity(initialCapacity), hashFunction(hashFunc) {
        table = new ArraySequence<Entry>();
        for (int i = 0; i < capacity; i++) {
            Entry emptyEntry;
            table->Append(emptyEntry);
        }
    }

    ~HashTable() {
        delete table;
    }

    int GetCount() const override {
        return count;
    }

    int GetCapacity() const override {
        return capacity;
    }

    TElement Get(const TKey& key) const override {
        int index = Hash(key);
        int attempt = 0;

        while (attempt < capacity) {
            int probeIndex = Probe(index, attempt);
            Entry entry = table->Get(probeIndex);

            if (!entry.isActive) {
                break;
            }

            if (entry.isActive && entry.key == key) {
                return entry.value;
            }
            attempt++;
        }

        throw std::out_of_range("Key not found");
    }

    bool ContainsKey(const TKey& key) const override {
        int index = Hash(key);
        int attempt = 0;

        while (attempt < capacity) {
            int probeIndex = Probe(index, attempt);
            Entry entry = table->Get(probeIndex);

            if (!entry.isActive) {
                return false;
            }

            if (entry.isActive && entry.key == key) {
                return true;
            }
            attempt++;
        }

        return false;
    }

    void Add(const TKey& key, const TElement& element) override {
        if (ContainsKey(key)) {
            throw std::runtime_error("Key already exists");
        }

        if (count >= capacity * LOAD_FACTOR_MAX) {
            CheckAndRehash();
        }

        int index = Hash(key);
        int attempt = 0;

        while (attempt < capacity) {
            int probeIndex = Probe(index, attempt);
            Entry entry = table->Get(probeIndex);

            if (!entry.isActive) {
                table->Set(probeIndex, Entry(key, element));
                count++;
                CheckAndRehash();
                return;
            }
            attempt++;
        }

        throw std::runtime_error("Hash table is full");
    }

    void Remove(const TKey& key) override {
        int index = Hash(key);
        int attempt = 0;

        while (attempt < capacity) {
            int probeIndex = Probe(index, attempt);
            Entry entry = table->Get(probeIndex);

            if (!entry.isActive) {
                throw std::out_of_range("Key not found");
            }

            if (entry.isActive && entry.key == key) {
                Entry emptyEntry;
                table->Set(probeIndex, emptyEntry);
                count--;
                CheckAndRehash();
                return;
            }
            attempt++;
        }

        throw std::out_of_range("Key not found");
    }

    double GetLoadFactor() const {
        return static_cast<double>(count) / capacity;
    }
};

#endif //LAB2_2_HASHTABLE_H
