#include "Heap.h"
#include <utility>

// MAX HEAP
MaxHeap::MaxHeap() {}

void MaxHeap::heapifyUp(int i) {
    // Mientras el elemento actual tenga un PPA mayor que su padre,
    // intercambiar el elemento con su padre y subir un nivel.
    while (i > 0 && heap[parent(i)]->ppa < heap[i]->ppa) {
        std::swap(heap[parent(i)], heap[i]);
        i = parent(i);
    }
}

void MaxHeap::heapifyDown(int i) {
    // Comparar el nodo con sus hijos izquierdo y derecho.
    // Encontrar el mayor de los 3. Si el padre no es el mayor, intercambiar y continuar bajando.
    int maxIndex = i;
    int l = leftChild(i);
    int r = rightChild(i);

    if (l < heap.size() && heap[l]->ppa > heap[maxIndex]->ppa) {
        maxIndex = l;
    }
    if (r < heap.size() && heap[r]->ppa > heap[maxIndex]->ppa) {
        maxIndex = r;
    }

    if (i != maxIndex) {
        std::swap(heap[i], heap[maxIndex]);
        heapifyDown(maxIndex);
    }
}

void MaxHeap::insert(Estudiante* est) {
    // Insertar el nuevo estudiante al final del arreglo y luego "subirlo" (heapifyUp) a su posición correcta
    heap.push_back(est);
    heapifyUp(heap.size() - 1);
}

Estudiante* MaxHeap::extractMax() {
    // Retornar la raíz (el de mayor PPA), poner el último elemento en la raíz y "hundirlo" (heapifyDown)
    if (heap.empty()) return nullptr;

    Estudiante* result = heap[0];
    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
        heapifyDown(0);
    }
    return result;
}

bool MaxHeap::isEmpty() {
    return heap.empty();
}

// MIN HEAP
MinHeap::MinHeap() {}

void MinHeap::heapifyUp(int i) {
    // Mientras el elemento actual tenga un PPA menor que su padre,
    // intercambiar el elemento con su padre y subir un nivel.
    while (i > 0 && heap[parent(i)]->ppa > heap[i]->ppa) {
        std::swap(heap[parent(i)], heap[i]);
        i = parent(i);
    }
}

void MinHeap::heapifyDown(int i) {
    // Comparar el nodo con sus hijos.
    // Encontrar el menor de los 3. Si el padre no es el menor, intercambiar y continuar bajando.
    int minIndex = i;
    int l = leftChild(i);
    int r = rightChild(i);

    if (l < heap.size() && heap[l]->ppa < heap[minIndex]->ppa) {
        minIndex = l;
    }
    if (r < heap.size() && heap[r]->ppa < heap[minIndex]->ppa) {
        minIndex = r;
    }

    if (i != minIndex) {
        std::swap(heap[i], heap[minIndex]);
        heapifyDown(minIndex);
    }
}

void MinHeap::insert(Estudiante* est) {
    // Insertar el nuevo estudiante al final del arreglo y luego "subirlo" (heapifyUp) a su posición correcta
    heap.push_back(est);
    heapifyUp(heap.size() - 1);
}

Estudiante* MinHeap::extractMin() {
    // Retornar la raíz (el de menor PPA), poner el último elemento en la raíz y "hundirlo" (heapifyDown)
    if (heap.empty()) return nullptr;

    Estudiante* result = heap[0];
    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
        heapifyDown(0);
    }
    return result;
}

bool MinHeap::isEmpty() {
    return heap.empty();
}
