#ifndef LAB2_2_SORTEDSEQUENCE_H
#define LAB2_2_SORTEDSEQUENCE_H

#include "../sequence_lib/ArraySequence.h"

template<typename TElement>
class SortedSequence : public ArraySequence<TElement> {
public:
    SortedSequence() : ArraySequence<TElement>() {}

    // Добавление элемента с сохранением сортировки
    void Add(const TElement& element) {
        int pos = 0;
        int len = this->GetLength();

        while (pos < len && this->Get(pos) < element) {
            pos++;
        }

        if (pos < len && this->Get(pos) == element) {
            return;
        }

        if (pos == len) {
            this->Append(element);
        } else {
            this->InsertAt(pos, element);
        }
    }

    // Поиск элемента (бинарный)
    int IndexOf(const TElement& element) const {
        int left = 0;
        int right = this->GetLength() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            TElement current = this->Get(mid);

            if (current == element) {
                return mid;
            } else if (current < element) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }

    bool Contains(const TElement& element) const {
        return IndexOf(element) != -1;
    }
};

#endif //LAB2_2_SORTEDSEQUENCE_H
