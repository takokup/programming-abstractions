#include "pqueue-vector.h"
#include "vector.h"
#include "error.h"

VectorPriorityQueue::VectorPriorityQueue() {
    vec = new Vector<string>;
    minInd = 0;
}

VectorPriorityQueue::~VectorPriorityQueue() {
    delete vec;
}

int VectorPriorityQueue::size() {
    return vec->size();
}

bool VectorPriorityQueue::isEmpty() {
    return vec->isEmpty();
}

void VectorPriorityQueue::enqueue(string value) {
    vec->add(value);
    if (size() != 1) {
        if (value < (*vec)[minInd]) {
            minInd = size() - 1;
        }
    }
}

string VectorPriorityQueue::peek() {
    if (isEmpty()) {
        error("Queue is Empty ;(");
    }
    return (*vec)[minInd];
}

string VectorPriorityQueue::dequeueMin() {
    string min = peek();
    vec->remove(minInd);

    // Update minInd to the new minimum element in the vector
    if (!isEmpty()) {
        minInd = 0;
        for (int i = 1; i < vec->size(); i++) {
            if ((*vec)[i] < (*vec)[minInd]) {
                minInd = i;
            }
        }
    }

    return min;
}
