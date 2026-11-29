#include"RouteWise.h"

CircularQueue::CircularQueue(int s) {
	queueArray = new int[s];
	queueSize = s;
	front = -1;
	rear = -1;
	numItems = 0;
}

CircularQueue::~CircularQueue() {
	delete[] queueArray;
}

bool CircularQueue::isEmpty() {
	if (numItems == 0) {
		return true;
	}
	else {
		return false;
	}
}

bool CircularQueue::isFull() {
	if (numItems == queueSize) {
		return true;
	}
	else {
		return false;
	}
}

bool CircularQueue::enqueue(int num) {
	if (isFull()) {
		return false;
	}
	rear = (rear + 1) % queueSize;
	queueArray[rear] = num;
	numItems++;
	return true;
}

bool CircularQueue::dequeue(int& num) {
	if (isEmpty()) {
		return false;
	}
	front = (front + 1) % queueSize;
	num = queueArray[front];
	numItems--;
	return true;
}

IntStack::IntStack(int size) {
	stackArray = new int[size];
	stackSize = size;
	top = -1;
}

IntStack::~IntStack() {
	delete[] stackArray;
}

bool IntStack::isFull() {
	return (top == stackSize - 1);
}

bool IntStack::isEmpty() {
	return (top == -1);
}

bool IntStack::push(int num) {
	if (isFull()) {
		return false;
	}
	top++;
	stackArray[top] = num;
	return true;
}

bool IntStack::pop(int& num) {
	if (isEmpty()) {
		return false;
	}
	num = stackArray[top];
	top--;
	return true;
}

void Graph::addEdgeToList(int from, int to, int weight) {
	EdgeNode* newNode = new EdgeNode;
	newNode->to = to;
	newNode->weight = weight;
	newNode->next = nullptr;
	if (adj[from] == nullptr) {
		adj[from] = newNode;
	}
	else {
		EdgeNode* current = adj[from];
		while (current->next != nullptr) {
			current = current->next;
		}
		current->next = newNode;
	}
}

Graph::Graph() {
	count = 0;
	roadCount = 0;
	for (int i = 0; i < MAX_LOCATIONS; i++) {
		adj[i] = nullptr;
		for (int j = 0; j < MAX_LOCATIONS; j++) {
			matrix[i][j] = 0;
		}
	}
}

Graph::~Graph() {
	for (int i = 0; i < count; i++) {
		EdgeNode* current = adj[i];
		while (current != nullptr) {
			EdgeNode* nextNode = current->next;
			delete current;
			current = nextNode;
		}
	}
}

int Graph::getCount() {
	return count;
}

int Graph::getRoadCount() {
	return roadCount;
}

string Graph::getName(int index) {
	return names[index];
}

int Graph::findLocation(string name) {
	for (int i = 0; i < count; i++) {
		if (names[i] == name) {
			return i;
		}
	}
	return -1;
}

bool Graph::addLocation(string name) {
	if (name == "") {
		return false;
	}
	if (count == MAX_LOCATIONS) {
		return false;
	}
	if (findLocation(name) != -1) {
		return false;
	}
	names[count] = name;
	count++;
	return true;
}

bool Graph::addRoad(int a, int b, int weight) {
	if (a < 0 || b < 0 || a >= count || b >= count) {
		return false;
	}
	if (a == b) {
		return false;
	}
	if (weight <= 0) {
		return false;
	}
	if (matrix[a][b] != 0) {
		return false;
	}
	matrix[a][b] = weight;
	matrix[b][a] = weight;
	addEdgeToList(a, b, weight);
	addEdgeToList(b, a, weight);
	roadCount++;
	return true;
}

void Graph::displayLocations() {
	for (int i = 0; i < count; i++) {
		cout << (i + 1) << ". " << names[i] << endl;
	}
}

void Graph::displayList() {
	cout << "Adjacency List:" << endl;
	for (int i = 0; i < count; i++) {
		cout << names[i] << " : ";
		EdgeNode* current = adj[i];
		if (current == nullptr) {
			cout << "(no roads)";
		}
		while (current != nullptr) {
			cout << names[current->to] << "(" << current->weight << ")";
			if (current->next != nullptr) {
				cout << ", ";
			}
			current = current->next;
		}
		cout << endl;
	}
}

void Graph::displayMatrix() {
	cout << "Adjacency Matrix (row/column numbers match the location numbers, 0 = no road):" << endl;
	cout << "    ";
	for (int j = 0; j < count; j++) {
		cout << setw(4) << (j + 1);
	}
	cout << endl;
	for (int i = 0; i < count; i++) {
		cout << setw(4) << (i + 1);
		for (int j = 0; j < count; j++) {
			cout << setw(4) << matrix[i][j];
		}
		cout << endl;
	}
}

void Graph::bfs(int start, int dest) {
	bool visited[MAX_LOCATIONS];
	for (int i = 0; i < MAX_LOCATIONS; i++) {
		visited[i] = false;
	}
	CircularQueue q(MAX_LOCATIONS);
	visited[start] = true;
	q.enqueue(start);

	cout << "BFS order: ";
	int printed = 0;
	while (!q.isEmpty()) {
		int v;
		q.dequeue(v);
		if (printed > 0) {
			cout << " -> ";
		}
		cout << names[v];
		printed++;

		EdgeNode* current = adj[v];
		while (current != nullptr) {
			if (!visited[current->to]) {
				visited[current->to] = true;
				q.enqueue(current->to);
			}
			current = current->next;
		}
	}
	cout << endl;

	if (dest != -1) {
		if (visited[dest]) {
			cout << names[dest] << " is REACHABLE from " << names[start] << "." << endl;
		}
		else {
			cout << names[dest] << " is NOT reachable from " << names[start] << "." << endl;
		}
	}
}

void Graph::dfs(int start, int dest) {
	bool visited[MAX_LOCATIONS];
	for (int i = 0; i < MAX_LOCATIONS; i++) {
		visited[i] = false;
	}
	IntStack s(MAX_LOCATIONS * MAX_LOCATIONS);
	s.push(start);

	cout << "DFS order: ";
	int printed = 0;
	while (!s.isEmpty()) {
		int v;
		s.pop(v);
		if (visited[v]) {
			continue;
		}
		visited[v] = true;
		if (printed > 0) {
			cout << " -> ";
		}
		cout << names[v];
		printed++;

		int neighbours[MAX_LOCATIONS];
		int k = 0;
		EdgeNode* current = adj[v];
		while (current != nullptr) {
			neighbours[k] = current->to;
			k++;
			current = current->next;
		}
		for (int i = k - 1; i >= 0; i--) {
			if (!visited[neighbours[i]]) {
				s.push(neighbours[i]);
			}
		}
	}
	cout << endl;

	if (dest != -1) {
		if (visited[dest]) {
			cout << names[dest] << " is REACHABLE from " << names[start] << "." << endl;
		}
		else {
			cout << names[dest] << " is NOT reachable from " << names[start] << "." << endl;
		}
	}
}

void Graph::shortestPath(int src, int dst) {
	int dist[MAX_LOCATIONS];
	int parent[MAX_LOCATIONS];
	bool done[MAX_LOCATIONS];
	for (int i = 0; i < count; i++) {
		dist[i] = INF;
		parent[i] = -1;
		done[i] = false;
	}
	dist[src] = 0;

	for (int round = 0; round < count; round++) {
		int u = -1;
		for (int i = 0; i < count; i++) {
			if (!done[i] && dist[i] < INF) {
				if (u == -1) {
					u = i;
				}
				else if (dist[i] < dist[u]) {
					u = i;
				}
			}
		}
		if (u == -1) {
			break;
		}
		done[u] = true;

		EdgeNode* current = adj[u];
		while (current != nullptr) {
			int newDist = dist[u] + current->weight;
			if (newDist < dist[current->to]) {
				dist[current->to] = newDist;
				parent[current->to] = u;
			}
			current = current->next;
		}
	}

	cout << "Source: " << names[src] << endl;
	cout << "Destination: " << names[dst] << endl;
	if (dist[dst] == INF) {
		cout << "No route exists between these locations." << endl;
		return;
	}

	// walk back from destination to source using parent[]
	int path[MAX_LOCATIONS];
	int length = 0;
	int cur = dst;
	while (cur != -1) {
		path[length] = cur;
		length++;
		cur = parent[cur];
	}

	cout << "Recommended Route: ";
	for (int i = length - 1; i >= 0; i--) {
		cout << names[path[i]];
		if (i > 0) {
			cout << " -> ";
		}
	}
	cout << endl;
	cout << "Total Distance: " << dist[dst] << " km" << endl;
}

void Graph::minimumSpanningTree() {
	if (count < 2) {
		cout << "Add at least two locations and some roads first." << endl;
		return;
	}
	bool inTree[MAX_LOCATIONS];
	int key[MAX_LOCATIONS];
	int parent[MAX_LOCATIONS];
	for (int i = 0; i < count; i++) {
		inTree[i] = false;
		key[i] = INF;
		parent[i] = -1;
	}
	key[0] = 0;

	int total = 0;
	int edgesUsed = 0;
	for (int round = 0; round < count; round++) {
		int u = -1;
		for (int i = 0; i < count; i++) {
			if (!inTree[i] && key[i] < INF) {
				if (u == -1) {
					u = i;
				}
				else if (key[i] < key[u]) {
					u = i;
				}
			}
		}
		if (u == -1) {
			break;
		}
		inTree[u] = true;
		if (parent[u] != -1) {
			total = total + key[u];
			edgesUsed++;
		}
		for (int v = 0; v < count; v++) {
			if (matrix[u][v] != 0 && !inTree[v] && matrix[u][v] < key[v]) {
				key[v] = matrix[u][v];
				parent[v] = u;
			}
		}
	}

	cout << "Minimum Spanning Tree connections:" << endl;
	for (int i = 0; i < count; i++) {
		if (parent[i] != -1) {
			cout << names[parent[i]] << " -- " << names[i] << " (" << key[i] << " km)" << endl;
		}
	}
	cout << "Total network cost: " << total << " km" << endl;
	if (edgesUsed != count - 1) {
		cout << "WARNING: the network is not fully connected, so this covers only the locations reachable from " << names[0] << "." << endl;
	}
}