#include"RouteWise.h"

Customer::Customer(int i, string n, string p, string a) 
{
	id = i;
	name = n;
	phone = p;
	address = a;
	next = nullptr;
}

CustomerList::CustomerList() 
{
	head = nullptr;
	tail = nullptr;
	count = 0;
}

CustomerList::~CustomerList() 
{
	Customer* current = head;
	while (current != nullptr) 
	{
		Customer* nextNode = current->next;
		delete current;
		current = nextNode;
	}
}

Customer* CustomerList::find(int id) 
{
	Customer* current = head;
	while (current != nullptr) 
	{
		if (current->id == id) 
		{
			return current;
		}
		current = current->next;
	}
	return nullptr;
}

bool CustomerList::add(int id, string name, string phone, string address) 
{
	if (find(id) != nullptr) 
	{
		return false;
	}
	Customer* newNode = new Customer(id, name, phone, address);
	if (head == nullptr) 
	{
		head = newNode;
		tail = newNode;
	}
	else 
	{
		tail->next = newNode;
		tail = newNode;
	}
	count++;
	return true;
}

void CustomerList::display() 
{
	if (head == nullptr) 
	{
		cout << "No customers registered." << endl;
		return;
	}
	Customer* current = head;
	while (current != nullptr) 
	{
		cout << "Customer " << left << setw(5) << current->id << setw(16) << current->name << setw(14) << current->phone << current->address << endl;
		current = current->next;
	}
}

int CustomerList::getCount() 
{
	return count;
}

Customer* CustomerList::getHead() 
{
	return head;
}

Parcel::Parcel(int t, int c, string s, string d, double w, int p) 
{
	trackingId = t;
	customerId = c;
	source = s;
	destination = d;
	weight = w;
	priority = p;
	status = STATUS_REGISTERED;
	urgent = false;
	seq = 0;
	next = nullptr;
}

void Parcel::display() 
{
	cout << "ID: " << left << setw(6) << trackingId << " Cust: " << setw(4) << customerId << setw(18) << source << " -> " << setw(18) << destination << fixed << setprecision(1) << setw(6) << weight << " kg  Prio: " << setw(3) << priority << statusName(status) << endl;
	cout.unsetf(ios::fixed);
}

ParcelList::ParcelList() 
{
	head = nullptr;
	tail = nullptr;
	count = 0;
}

ParcelList::~ParcelList() 
{
	Parcel* current = head;
	while (current != nullptr)
	{
		Parcel* nextNode = current->next;
		delete current;
		current = nextNode;
	}
}

Parcel* ParcelList::add(int t, int c, string s, string d, double w, int p) 
{
	Parcel* newNode = new Parcel(t, c, s, d, w, p);
	if (head == nullptr) 
	{
		head = newNode;
		tail = newNode;
	}
	else 
	{
		tail->next = newNode;
		tail = newNode;
	}
	count++;
	return newNode;
}

void ParcelList::display() 
{
	if (head == nullptr) 
	{
		cout << "No parcels registered." << endl;
		return;
	}
	Parcel* current = head;
	while (current != nullptr) 
	{
		current->display();
		current = current->next;
	}
}

int ParcelList::getCount() 
{
	return count;
}

Parcel* ParcelList::getHead() 
{
	return head;
}

int ParcelList::countWithStatus(int status) 
{
	int total = 0;
	Parcel* current = head;
	while (current != nullptr) 
	{
		if (current->status == status) 
		{
			total++;
		}
		current = current->next;
	}
	return total;
}

int HashTable::hashFunction(int key) 
{
	int index = key % capacity;
	if (index < 0) {
		index = index + capacity;
	}
	return index;
}

void HashTable::placeParcel(Parcel* parcel) 
{
	int index = hashFunction(parcel->trackingId);
	while (table[index] != nullptr) 
	{
		collisions++;
		index = (index + 1) % capacity;
	}
	table[index] = parcel;
	count++;
}

void HashTable::rehash() 
{
	int oldCapacity = capacity;
	Parcel** oldTable = table;
	int savedCollisions = collisions;

	capacity = capacity * 2 + 1;
	table = new Parcel * [capacity];
	for (int i = 0; i < capacity; i++) 
	{
		table[i] = nullptr;
	}
	count = 0;

	for (int i = 0; i < oldCapacity; i++) 
	{
		if (oldTable[i] != nullptr) 
		{
			placeParcel(oldTable[i]);
		}
	}
	collisions = savedCollisions;
	delete[] oldTable;
}

HashTable::HashTable(int cap) 
{
	capacity = cap;
	count = 0;
	collisions = 0;
	table = new Parcel * [capacity];
	for (int i = 0; i < capacity; i++) 
	{
		table[i] = nullptr;
	}
}

HashTable::~HashTable() 
{
	// parcels are owned by ParcelList, only delete the array
	delete[] table;
}

Parcel* HashTable::find(int key, int& probes) 
{
	probes = 0;
	int index = hashFunction(key);
	while (table[index] != nullptr) 
	{
		probes++;
		if (table[index]->trackingId == key) 
		{
			return table[index];
		}
		index = (index + 1) % capacity;
	}
	return nullptr;
}

Parcel* HashTable::find(int key) 
{
	int probes = 0;
	return find(key, probes);
}

bool HashTable::insert(Parcel* parcel) 
{
	if (find(parcel->trackingId) != nullptr) 
	{
		return false;
	}
	if ((count + 1) * 10 > capacity * 7) 
	{
		rehash();
	}
	placeParcel(parcel);
	return true;
}

int HashTable::getCapacity() 
{
	return capacity;
}

int HashTable::getCount() 
{
	return count;
}

int HashTable::getCollisions() 
{
	return collisions;
}