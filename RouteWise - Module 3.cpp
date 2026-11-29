#include"RouteWise.h"

UndoStack::UndoStack() {
	top = nullptr;
	numItems = 0;
}

UndoStack::~UndoStack() {
	makeNull();
}

bool UndoStack::isEmpty() {
	return (top == nullptr);
}

void UndoStack::push(UndoRecord record) {
	StackNode* newptr = new StackNode;
	newptr->data = record;
	newptr->next = top;
	top = newptr;
	numItems++;
}

bool UndoStack::pop(UndoRecord& record) {
	if (isEmpty()) {
		return false;
	}
	StackNode* tempptr = top;
	record = top->data;
	top = top->next;
	delete tempptr;
	numItems--;
	return true;
}

void UndoStack::makeNull() {
	UndoRecord x;
	while (pop(x)) {
	}
}

int UndoStack::getSize() {
	return numItems;
}

HistoryList::HistoryList() {
	head = nullptr;
	tail = nullptr;
	count = 0;
}

HistoryList::~HistoryList() {
	HistoryNode* current = head;
	while (current != nullptr) {
		HistoryNode* nextNode = current->next;
		delete current;
		current = nextNode;
	}
}

void HistoryList::addLast(int id) {
	HistoryNode* newNode = new HistoryNode;
	newNode->trackingId = id;
	newNode->next = nullptr;
	newNode->prev = tail;
	if (head == nullptr) {
		head = newNode;
	}
	else {
		tail->next = newNode;
	}
	tail = newNode;
	count++;
}

bool HistoryList::removeLast() {
	if (tail == nullptr) {
		return false;
	}
	HistoryNode* oldNode = tail;
	tail = tail->prev;
	if (tail == nullptr) {
		head = nullptr;
	}
	else {
		tail->next = nullptr;
	}
	delete oldNode;
	count--;
	return true;
}

HistoryNode* HistoryList::getHead() {
	return head;
}

int HistoryList::getCount() {
	return count;
}