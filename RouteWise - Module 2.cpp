#include"RouteWise.h"

LinkedQueue::LinkedQueue()
{
	front = nullptr;
	rear = nullptr;
	numItems = 0;
}

LinkedQueue::~LinkedQueue()
{
	makeNull();
}

bool LinkedQueue::isEmpty()
{
	if (numItems == 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void LinkedQueue::enqueue(int num)
{
	QueueNode* temp = new QueueNode;
	temp->value = num;
	temp->next = nullptr;
	if (isEmpty())
	{
		front = temp;
		rear = temp;
	}
	else
	{
		rear->next = temp;
		rear = temp;
	}
	numItems++;
}

void LinkedQueue::enqueueFront(int num)
{
	QueueNode* temp = new QueueNode;
	temp->value = num;
	temp->next = front;
	front = temp;
	if (rear == nullptr)
	{
		rear = temp;
	}
	numItems++;
}

bool LinkedQueue::dequeue(int& num)
{
	if (isEmpty())
	{
		return false;
	}
	QueueNode* temp = front;
	num = front->value;
	front = front->next;
	delete temp;
	numItems--;
	if (front == nullptr)
	{
		rear = nullptr;
	}
	return true;
}

void LinkedQueue::makeNull()
{
	int x;
	while (!isEmpty())
	{
		dequeue(x);
	}
}

QueueNode* LinkedQueue::getFront()
{
	return front;
}

int LinkedQueue::getSize()
{
	return numItems;
}

MaxHeap::MaxHeap(int n)
{
	arr = new HeapItem[n];
	size = 0;
	total_size = n;
}

MaxHeap::~MaxHeap()
{
	delete[] arr;
}

void MaxHeap::percolateUp(int index)
{
	while (index > 0 && isHigher(arr[index], arr[(index - 1) / 2]))
	{
		getswap(arr[index], arr[(index - 1) / 2]);
		index = (index - 1) / 2;
	}
}

void MaxHeap::heapify(int index)
{
	int largest = index;
	int left = 2 * index + 1;
	int right = 2 * index + 2;

	if (left < size && isHigher(arr[left], arr[largest]))
	{
		largest = left;
	}

	if (right < size && isHigher(arr[right], arr[largest]))
	{
		largest = right;
	}

	if (largest != index)
	{
		getswap(arr[index], arr[largest]);
		heapify(largest);
	}
}

void MaxHeap::insert(HeapItem item)
{
	if (size == total_size)
	{
		int newTotal = total_size * 2;
		HeapItem* bigger = new HeapItem[newTotal];
		for (int i = 0; i < size; i++)
		{
			bigger[i] = arr[i];
		}
		delete[] arr;
		arr = bigger;
		total_size = newTotal;
	}

	arr[size] = item;
	int index = size;
	size++;
	percolateUp(index);
}

bool MaxHeap::extractMax(HeapItem& result)
{
	if (size == 0)
	{
		return false;
	}

	result = arr[0];
	arr[0] = arr[size - 1];   // last element goes to the root
	size--;

	if (size > 0)
	{
		heapify(0);           // step down
	}

	return true;
}

bool MaxHeap::isEmpty()
{
	if (size == 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}

int MaxHeap::getSize()
{
	return size;
}

HeapItem* MaxHeap::getSortedCopy(int& n)
{
	n = size;
	int cap = size;
	if (cap < 1) {
		cap = 1;
	}
	MaxHeap temp(cap);
	for (int i = 0; i < size; i++)
	{
		temp.arr[i] = arr[i];
	}
	temp.size = size;

	HeapItem* result = new HeapItem[cap];
	int index = 0;
	HeapItem item;
	while (temp.extractMax(item))
	{
		result[index] = item;
		index++;
	}
	return result;
}