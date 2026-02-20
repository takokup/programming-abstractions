
#include "pqueue-linkedlist.h"
#include "error.h"



LinkedListPriorityQueue::LinkedListPriorityQueue() {
	start = NULL;
	end = NULL;
	logL = 0;
}

LinkedListPriorityQueue::~LinkedListPriorityQueue() {
	while (start != NULL) {
		Cell* next = start->nxt;
		delete start;
		start = next;
		
	}

}

int LinkedListPriorityQueue::size() {
	return logL;
	

}

bool LinkedListPriorityQueue::isEmpty() {
	return logL == 0;
}



void LinkedListPriorityQueue::enqueue(string value) {

	Cell* nCell = new Cell;
	nCell->val = value;
	nCell->nxt = NULL;

	if (start == NULL ) {
		start = nCell;
		end = nCell;
	}
	else if (value < start->val) {
		nCell->nxt = start;
		start = nCell;
	}
	else {
		Cell* curr = start;
		while (curr->nxt != NULL && curr->nxt->val < value) {
			curr = curr->nxt;
		}
		nCell->nxt = curr->nxt;
		curr->nxt = nCell;
	}
	if (nCell->nxt == NULL) {
		end = nCell;
	}
	logL++;
}

string LinkedListPriorityQueue::peek() {
	if (size() == 0) {
		error("Queue is Empty :(");
	}
	return start->val;
}

string LinkedListPriorityQueue::dequeueMin() {
	
	string frst = peek();
	Cell* next = start->nxt;
	delete start;
	start = next;
	logL--;
	return frst;
}
