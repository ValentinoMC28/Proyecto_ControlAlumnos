#ifndef HEAP_H_INCLUDED
#define HEAP_H_INCLUDED
#include "Estudiante.h"
#include <vector>

class MaxHeap {
private:
    std::vector<Estudiante*> heap;
    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return (2 * i) + 1; }
    int rightChild(int i) { return (2 * i) + 2; }
    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    MaxHeap();
    void insert(Estudiante* est);
    Estudiante* extractMax();
    bool isEmpty();
};

class MinHeap {
private:
    std::vector<Estudiante*> heap;
    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return (2 * i) + 1; }
    int rightChild(int i) { return (2 * i) + 2; }
    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    MinHeap();
    void insert(Estudiante* est);
    Estudiante* extractMin();
    bool isEmpty();
};

#endif // HEAP_H_INCLUDED
