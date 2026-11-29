#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
using namespace std;

//  ROUTEWISE - Smart Delivery and Route Optimization System


const int STATUS_REGISTERED = 0;
const int STATUS_PENDING = 1;
const int STATUS_IN_TRANSIT = 2;
const int STATUS_DELIVERED = 3;

const int ACTION_PROCESS = 1;
const int ACTION_DELIVER = 2;

const int MAX_LOCATIONS = 50;
const int INF = 1000000000;

/* --------------------------------------
		  MODULE 1 : CUSTOMER LIST 
   -------------------------------------- */

class Customer
{
public:
	int id;
	string name;
	string phone;
	string address;
	Customer* next;
	Customer(int i, string n, string p, string a);
};

class CustomerList
{
private:
	Customer* head;
	Customer* tail;
	int count;
public:
	CustomerList();
	~CustomerList();
	Customer* find(int id);
	bool add(int id, string name, string phone, string address);
	void display();
	int getCount();
	Customer* getHead();
};

/* -----------------------------
    PARCEL RECORD + PARCEL LIST 
   ----------------------------- */
class Parcel
{
public:
	int trackingId;
	int customerId;
	string source;
	string destination;
	double weight;
	int priority;
	int status;
	bool urgent;
	int seq; // arrival number, used to break priority ties (FIFO)
	Parcel* next;
	Parcel(int t, int c, string s, string d, double w, int p);
	void display();
};

class ParcelList
{
private:
	Parcel* head;
	Parcel* tail;
	int count;
public:
	ParcelList();
	~ParcelList();
	Parcel* add(int t, int c, string s, string d, double w, int p);
	void display();
	int getCount();
	int countWithStatus(int status);
	Parcel* getHead();
};

/* -------------------------------------------------------------
        HASH TABLE with LINEAR PROBING (key = tracking ID)
   ------------------------------------------------------------- */
class HashTable
{
private:
	Parcel** table;
	int capacity;
	int count;
	int collisions;
	int hashFunction(int key);
	void placeParcel(Parcel* parcel);
	void rehash();
public:
	HashTable(int cap);
	~HashTable();
	Parcel* find(int key, int& probes);
	Parcel* find(int key);
	bool insert(Parcel* parcel);
	int getCapacity();
	int getCount();
	int getCollisions();
};

/* ----------------------------------
    MODULE 2 : NORMAL DELIVERY QUEUE 
   ---------------------------------- */
class QueueNode
{
public:
	int value;
	QueueNode* next;
};

class LinkedQueue
{
private:
	QueueNode* front;
	QueueNode* rear;
	int numItems;
public:
	LinkedQueue();
	~LinkedQueue();
	bool isEmpty();
	void enqueue(int num);
	void enqueueFront(int num);
	bool dequeue(int& num);
	void makeNull();
	QueueNode* getFront();
	int getSize();
};

/* ----------------------
    URGENT DELIVERY HEAP  
   ---------------------- */
class HeapItem
{
public:
	int priority;
	int seq;
	int id;
};

class MaxHeap
{
private:
	HeapItem* arr;
	int size;        // how many elements are in the heap right now
	int total_size;  // how many elements the array can hold
public:
	MaxHeap(int n);
	~MaxHeap();
	void percolateUp(int index);
	void heapify(int index);
	void insert(HeapItem item);
	bool extractMax(HeapItem& result);
	bool isEmpty();
	int getSize();
	HeapItem* getSortedCopy(int& n);
};

/* -----------------------
    MODULE 3 : UNDO STACK
   ----------------------- */
class UndoRecord
{
public:
	int trackingId;
	int action;     // ACTION_PROCESS or ACTION_DELIVER
	int oldStatus;  // status before the operation
};

class StackNode
{
public:
	UndoRecord data;
	StackNode* next;
};

class UndoStack
{
private:
	StackNode* top;
	int numItems;
public:
	UndoStack();
	~UndoStack();
	bool isEmpty();
	void push(UndoRecord record);
	bool pop(UndoRecord& record);
	void makeNull();
	int getSize();
};

/* -----------------------------
    MODULE 3 : DELIVERY HISTORY 
   ----------------------------- */
class HistoryNode
{
public:
	int trackingId;
	HistoryNode* prev;
	HistoryNode* next;
};

class HistoryList
{
private:
	HistoryNode* head;
	HistoryNode* tail;
	int count;
public:
	HistoryList();
	~HistoryList();
	void addLast(int id);
	bool removeLast();
	HistoryNode* getHead();
	int getCount();
};

/* -------------------------------
    MODULE 4 : BINARY SEARCH TREE
   ------------------------------- */

class BSTNode
{
public:
	int key;
	Parcel* parcel;
	BSTNode* left;
	BSTNode* right;
	BSTNode(int k, Parcel* p);
};

class BST
{
private:
	BSTNode* root;
	int count;
	int heightOf(BSTNode* node);
	void destroySubTree(BSTNode* node);
	void inOrderHelper(BSTNode* node);
	void preOrderHelper(BSTNode* node);
	void postOrderHelper(BSTNode* node);
public:
	BST();
	~BST();
	bool insertNode(int key, Parcel* parcel);
	Parcel* search(int key);
	int searchSteps(int key);
	void inOrder();
	void preOrder();
	void postOrder();
	int getHeight();
	int getCount();
};

/* ---------------------
    MODULE 4 : AVL TREE
   --------------------- */
class AVLNode
{
public:
	int data;
	int height;
	Parcel* parcel;
	AVLNode* left;
	AVLNode* right;
	AVLNode(int val, Parcel* p);
};

/* ----------------------------------------
    MODULES 5-8 : GRAPH SUPPORT STRUCTURES
   ---------------------------------------- */

class CircularQueue
{
private:
	int* queueArray;
	int queueSize;
	int front;
	int rear;
	int numItems;
public:
	CircularQueue(int s);
	~CircularQueue();
	bool isEmpty();
	bool isFull();
	bool enqueue(int num);
	bool dequeue(int& num);
};

class IntStack
{
private:
	int* stackArray;
	int stackSize;
	int top;
public:
	IntStack(int size);
	~IntStack();
	bool isFull();
	bool isEmpty();
	bool push(int num);
	bool pop(int& num);
};

class EdgeNode
{
public:
	int to;
	int weight;
	EdgeNode* next;
};

class Graph
{
private:
	string names[MAX_LOCATIONS];
	EdgeNode* adj[MAX_LOCATIONS];                 // adjacency list
	int matrix[MAX_LOCATIONS][MAX_LOCATIONS];     // adjacency matrix (0 = no road)
	int count;
	int roadCount;
	void addEdgeToList(int from, int to, int weight);
public:
	Graph();
	~Graph();
	int getCount();
	int getRoadCount();
	int getWeight(int a, int b);
	string getName(int index);
	int findLocation(string name);
	bool addLocation(string name);
	bool addRoad(int a, int b, int weight);
	void displayLocations();
	void displayList();
	void displayMatrix();
	void bfs(int start, int dest);
	void dfs(int start, int dest);
	void shortestPath(int src, int dst);
	void minimumSpanningTree();
};

/* -----------------------
    THE INTEGRATED SYSTEM
   ----------------------- */
class RouteWise
{
private:
	CustomerList customers;
	ParcelList parcels;
	HashTable hashTable;
	BST bst;
	AVLNode* avlRoot;
	LinkedQueue normalQueue;
	MaxHeap urgentHeap;
	UndoStack undoStack;
	HistoryList history;
	Graph city;
	int arrivalCounter;
	int idealHeight(int n);
	int chooseLocation(string prompt);
	bool createParcel(int trackingId, int customerId, string source, string destination, double weight, int priority);
	bool queueNormal(Parcel* parcel);
	bool queueUrgent(Parcel* parcel);
	void pushUrgent(Parcel* parcel);
	Parcel* askParcel();
	void saveData();
	void loadData();
	void loadCustomers();
	void loadParcels();
	void loadNetwork();
	void loadHistory();
	void rebuildNormalQueue();
public:
	RouteWise();
	~RouteWise();
	void registerCustomer();
	void registerParcel();
	void searchParcel();
	void addNormalRequest();
	void addUrgentRequest();
	void processNextDelivery();
	void markDelivered();
	void undoLastOperation();
	void displayPendingDeliveries();
	void displayParcelRecords();
	void loadSampleNetwork();
	void networkMenu();
	void networkTraversal(bool useBfs);
	void findShortestRoute();
	void generateMST();
	void compareBSTandAVL();
	void displayStatistics();
	void loadDemoData();
};

string statusName(int status);
bool isNumber(string text);
int splitLine(string line, string parts[], int maxParts);
int readInt(string prompt);
int readIntRange(string prompt, int low, int high);
double readDouble(string prompt);
string readLine(string prompt);
void getswap(HeapItem& a, HeapItem& b);
bool isHigher(HeapItem a, HeapItem b);
int getMax(int a, int b);
int getHeight(AVLNode* node);
int getBalance(AVLNode* root);
AVLNode* leftRotate(AVLNode* root);
AVLNode* rightRotate(AVLNode* root);
AVLNode* insert(AVLNode* root, int key, Parcel* parcel);
AVLNode* deleteNode(AVLNode* root, int key);
void preOrder(AVLNode* root);
void inOrder(AVLNode* root);
void postOrder(AVLNode* root);
int avlSearchSteps(AVLNode* root, int key);
void avlDestroy(AVLNode* root);
void printMenu();