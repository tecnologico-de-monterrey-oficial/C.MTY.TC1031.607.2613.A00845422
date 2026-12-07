#ifndef EVIDENCE4_HEAP_H
#define EVIDENCE4_HEAP_H

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T, typename Compare>
class Heap {
private:
    std::vector<T> heap;
    Compare compare;
    std::size_t comparisonCount = 0;

    bool hasPriority(std::size_t first, std::size_t second) {
        comparisonCount++;
        return compare(heap[first], heap[second]);
    }

    void siftUp(std::size_t child) {
        while (child > 0) {
            const std::size_t parent = (child - 1) / 2;

            if (!hasPriority(child, parent)) {
                break;
            }

            std::swap(heap[child], heap[parent]);
            child = parent;
        }
    }

    void siftDown(std::size_t parent) {
        while (parent < size() / 2) {
            const std::size_t left = 2 * parent + 1;
            const std::size_t right = left + 1;
            std::size_t bestChild = left;

            if (right < size() && hasPriority(right, left)) {
                bestChild = right;
            }

            if (!hasPriority(bestChild, parent)) {
                break;
            }

            std::swap(heap[parent], heap[bestChild]);
            parent = bestChild;
        }
    }

public:
    explicit Heap(Compare priorityCompare)
        : compare(priorityCompare) {}

    std::size_t size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }

    std::size_t comparisons() const {
        return comparisonCount;
    }

    const T& top() const {
        if (empty()) {
            throw std::out_of_range("Heap vacio");
        }

        return heap.front();
    }

    void push(const T& data) {
        heap.push_back(data);
        siftUp(size() - 1);
    }

    T pop() {
        if (empty()) {
            throw std::out_of_range("Heap vacio");
        }

        T data = std::move(heap.front());

        if (size() > 1) {
            heap.front() = std::move(heap.back());
        }

        heap.pop_back();
        siftDown(0);

        return data;
    }
};

#endif