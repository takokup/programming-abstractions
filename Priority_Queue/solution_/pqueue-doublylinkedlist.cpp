#include "pqueue-doublylinkedlist.h"
#include "error.h"

DoublyLinkedListPriorityQueue::DoublyLinkedListPriorityQueue() {
    start = NULL;
    end = NULL;
    logicL = 0;
    minV = "";
}

DoublyLinkedListPriorityQueue::~DoublyLinkedListPriorityQueue() {
    while (start != NULL) {
        Cell* next = start->nxt;
        delete start;
        start = next;
    }
}

int DoublyLinkedListPriorityQueue::size() {
    return logicL;
}

bool DoublyLinkedListPriorityQueue::isEmpty() {
    return logicL == 0;
}

void DoublyLinkedListPriorityQueue::enqueue(string value) {
    Cell* newC = new Cell;
    newC->val = value;
    newC->nxt = NULL;
    if (isEmpty()) {
        newC->prev = NULL;
        start = newC;
        end = newC;
        minV = value;
    }
    else {
        if (value < minV) {
            minV = value;
        }
        end->nxt = newC;
        newC->prev = end;
        end = newC;
    }
    logicL++;
}

string DoublyLinkedListPriorityQueue::peek() {
    if (isEmpty()) {
        error("Queue is empty :(");
    }


    return minV;
}

string DoublyLinkedListPriorityQueue::dequeueMin() {
    string res = peek();
    Cell* curr = start;

    // Traverse the list to find and remove the cell with the minimum value.
    while (curr != NULL) {
        if (curr->val == res) {
            if (curr->prev != NULL) {
                // General case where the minimum is not the first cell.
                curr->prev->nxt = curr->nxt;
            }
            else {
                // Special case where the minimum is the first cell.
                start = curr->nxt;
            }
            if (curr->nxt != NULL) {
                curr->nxt->prev = curr->prev;
            }
            else {
                // Special case where the minimum is the last cell.
                end = curr->prev;
            }
            delete curr;
            break;
        }
        curr = curr->nxt;
    }
    logicL--;

    // Update minV if the list is not empty.
    if (!isEmpty()) {
        Cell* cur = start;
        minV = cur->val;
        while (cur != NULL) {
            if (cur->val < minV) {
                minV = cur->val;
            }
            cur = cur->nxt;
        }
    }
    else {
        minV = ""; // Reset minV if the list is empty.
    }

    return res;
}
