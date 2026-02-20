/*************************************************************
 * File: pqueue-heap.cpp
 *
 * Implementation file for the HeapPriorityQueue
 * class.
 */

 /*************************************************************
  * File: pqueue-heap.cpp
  *
  * Implementation file for the HeapPriorityQueue
  * class.
  */

#include "pqueue-heap.h"
#include "error.h"
#include <algorithm> // For std::swap

const int defSize = 10;

HeapPriorityQueue::HeapPriorityQueue() {
    logL = 0;
    allogL = defSize;
    arr = new string[allogL]; // Initialize array with default size
}

HeapPriorityQueue::~HeapPriorityQueue() {
    delete[] arr;
}

int HeapPriorityQueue::size() {
    return logL;
}

bool HeapPriorityQueue::isEmpty() {
    return logL == 0;
}

void HeapPriorityQueue::swap(int i, int j) {
    std::swap(arr[i], arr[j]);
}

void HeapPriorityQueue::enqueue(string value) {
    if (logL == allogL) {
        allogL *= 2;
        string* nArr = new string[allogL];
        for (int i = 0; i < logL; i++) {
            nArr[i] = arr[i];
        }
        delete[] arr;
        arr = nArr;
    }
    arr[logL] = value;
    logL++;
    int ind = logL - 1;
    while (ind > 0) {
        int parent = (ind - 1) / 2;
        if (arr[ind] < arr[parent]) {
            swap(ind, parent);
            ind = parent;
        }
        else {
            break;
        }
    }
}

string HeapPriorityQueue::peek() {
    if (isEmpty()) {
        error("Queue is empty");
    }
    return arr[0];
}

string HeapPriorityQueue::dequeueMin() {


    string minV = peek();
    if (logL == 1) {
        logL = 0;
        return minV;
    }
    swap(0, logL - 1);



    logL--;
    int index = 0;
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int sm = index;

        if (left < logL && arr[left] < arr[sm]) {
            sm = left;
        }

        if (right < logL && arr[right] < arr[sm]) {
            sm = right;
        }
        if (sm != index) {
            swap(index, sm);
            index = sm;
        }
        else {
            break;
        }
    }

    return minV;
}
