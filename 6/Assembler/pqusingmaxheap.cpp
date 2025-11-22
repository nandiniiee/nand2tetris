#include <iostream>
#include <vector>
using namespace std;

class MaxHeap {
    vector<int> heap;

    // Helper: returns parent and children indices
    int parent(int i) { return (i - 1) / 2; }
    int left(int i) { return 2 * i + 1; }
    int right(int i) { return 2 * i + 2; }

    // Heapify-up (for insertion)
    void heapifyUp(int i) {
        while (i > 0 && heap[parent(i)] < heap[i]) {
            swap(heap[parent(i)], heap[i]);
            i = parent(i);
        }
    }

    // Heapify-down (for deletion)
    void heapifyDown(int i) {
        int largest = i;
        int l = left(i);
        int r = right(i);

        if (l < heap.size() && heap[l] > heap[largest])
            largest = l;
        if (r < heap.size() && heap[r] > heap[largest])
            largest = r;

        if (largest != i) {
            swap(heap[i], heap[largest]);
            heapifyDown(largest);
        }
    }

public:
    // Insert element
    void insert(int val) {
        heap.push_back(val);
        heapifyUp(heap.size() - 1);
    }

    // Get max element (root)
    int getMax() {
        if (heap.empty()) {
            cout << "Heap is empty\n";
            return -1;
        }
        return heap[0];
    }

    // Extract max (remove top)
    void extractMax() {
        if (heap.empty()) {
            cout << "Heap is empty\n";
            return;
        }
        heap[0] = heap.back();
        heap.pop_back();
        heapifyDown(0);
    }

    // Increase key (change priority)
    void increaseKey(int index, int newVal) {
        if (index >= heap.size() || newVal < heap[index]) {
            cout << "Invalid operation\n";
            return;
        }
        heap[index] = newVal;
        heapifyUp(index);
    }

    // Delete key at index
    void deleteKey(int index) {
        increaseKey(index, INT_MAX); // make it max
        extractMax();
    }

    // Display heap
    void display() {
        for (int x : heap)
            cout << x << " ";
        cout << "\n";
    }
};

int main() {
    MaxHeap pq;

    pq.insert(10);
    pq.insert(40);
    pq.insert(30);
    pq.insert(20);
    pq.insert(50);

    cout << "Max Heap: ";
    pq.display();

    cout << "Maximum element: " << pq.getMax() << "\n";

    pq.extractMax();
    cout << "After extractMax: ";
    pq.display();

    pq.increaseKey(2, 45);
    cout << "After increasing index 2 to 45: ";
    pq.display();

    pq.deleteKey(1);
    cout << "After deleting index 1: ";
    pq.display();

    return 0;
}
