#include"RouteWise.h"

bool isNumber(string text)
{
	if (text.length() == 0)
	{
		return false;
	}
	int dots = 0;
	for (int i = 0; i < (int)text.length(); i++)
	{
		if (text[i] == '.')
		{
			dots++;
		}
		else if (text[i] < '0' || text[i] > '9')
		{
			return false;
		}
	}
	return dots <= 1 && text != ".";
}

// splits line at every '|' into parts[]; returns how many parts were found
int splitLine(string line, string parts[], int maxParts)
{
	int found = 0;
	string current = "";
	for (int i = 0; i < (int)line.length(); i++)
	{
		if (line[i] == '|' && found < maxParts - 1)
		{
			parts[found] = current;
			found++;
			current = "";
		}
		else {
			current = current + line[i];
		}
	}
	parts[found] = current;
	found++;
	return found;
}

string statusName(int status)
{
	if (status == STATUS_REGISTERED)
	{
		return "Registered";
	}
	else if (status == STATUS_PENDING)
	{
		return "Pending";
	}
	else if (status == STATUS_IN_TRANSIT)
	{
		return "In Transit";
	}
	else {
		return "Delivered";
	}
}

int readInt(string prompt)
{
	int value;
	cout << prompt;
	while (!(cin >> value))
	{
		if (cin.eof())
		{
			return 0;
		}
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input. Try again: ";
	}
	cin.ignore(1000, '\n');
	return value;
}

int readIntRange(string prompt, int low, int high)
{
	int value = readInt(prompt);
	while (value < low || value > high)
	{
		if (cin.eof())
		{
			return low;
		}
		cout << "Please enter a number between " << low << " and " << high << ": ";
		value = readInt("");
	}
	return value;
}

double readDouble(string prompt)
{
	double value;
	cout << prompt;
	while (!(cin >> value) || value <= 0)
	{
		if (cin.eof())
		{
			return 1;
		}
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Enter a positive number: ";
	}
	cin.ignore(1000, '\n');
	return value;
}

string readLine(string prompt)
{
	string text;
	cout << prompt;
	getline(cin, text);
	return text;
}

void getswap(HeapItem& a, HeapItem& b)
{
	HeapItem temp = a;
	a = b;
	b = temp;
}

bool isHigher(HeapItem a, HeapItem b)
{
	if (a.priority != b.priority)
	{
		return a.priority > b.priority;
	}
	return a.seq < b.seq;
}

int getMax(int a, int b)
{
	if (a > b)
	{
		return a;
	}
	else
	{
		return b;
	}
}

int getHeight(AVLNode* node)
{
	if (node == nullptr)
	{
		return 0;
	}
	return node->height;
}

int getBalance(AVLNode* root)
{
	if (root == nullptr)
	{
		return 0;
	}
	return getHeight(root->left) - getHeight(root->right);
}

AVLNode* leftRotate(AVLNode* root)
{
	AVLNode* child = root->right;
	AVLNode* childleft = child->left;
	child->left = root;
	root->right = childleft;
	root->height = 1 + getMax(getHeight(root->left), getHeight(root->right));
	child->height = 1 + getMax(getHeight(child->left), getHeight(child->right));
	return child;
}

AVLNode* rightRotate(AVLNode* root)
{
	AVLNode* child = root->left;
	AVLNode* childright = child->right;
	child->right = root;
	root->left = childright;
	root->height = 1 + getMax(getHeight(root->left), getHeight(root->right));
	child->height = 1 + getMax(getHeight(child->left), getHeight(child->right));
	return child;
}

AVLNode* insert(AVLNode* root, int key, Parcel* parcel)
{
	// dont exist in tree, create new node
	if (root == nullptr)
	{
		return new AVLNode(key, parcel);
	}
	// insert in existing tree
	if (key < root->data)
	{
		root->left = insert(root->left, key, parcel);
	}
	else if (key > root->data)
	{
		root->right = insert(root->right, key, parcel);
	}
	else
	{
		return root; // duplicate keys not allowed
	}

	// update height
	root->height = 1 + getMax(getHeight(root->left), getHeight(root->right));
	// update balance factor
	int balance = getBalance(root);

	// Left Left Case
	if (balance > 1 && key < root->left->data)
	{
		return rightRotate(root);
	}
	// Right Right Case
	else if (balance < -1 && key > root->right->data)
	{
		return leftRotate(root);
	}
	// Left Right Case
	else if (balance > 1 && key > root->left->data)
	{
		root->left = leftRotate(root->left);
		return rightRotate(root);
	}
	// Right Left Case
	else if (balance < -1 && key < root->right->data)
	{
		root->right = rightRotate(root->right);
		return leftRotate(root);
	}
	// No unbalancing
	else
	{
		return root;
	}
}

AVLNode* deleteNode(AVLNode* root, int key)
{
	// key not found
	if (root == nullptr)
	{
		return nullptr;
	}
	// key found
	if (key < root->data) { // key is in left subtree
		root->left = deleteNode(root->left, key);
	}
	else if (key > root->data) { // key is in right subtree
		root->right = deleteNode(root->right, key);
	}
	else {
		// leaf node
		if (root->left == nullptr && root->right == nullptr) {
			delete root;
			return nullptr;
		}
		//one child
		else if (root->left != nullptr && root->right == nullptr) { // only left child
			AVLNode* temp = root->left;
			delete root;
			return temp;
		}
		else if (root->left == nullptr && root->right != nullptr) {	// only right child
			AVLNode* temp = root->right;
			delete root;
			return temp;
		}
		// two children
		else {
			AVLNode* curr = root->right;
			while (curr->left != nullptr) {
				curr = curr->left;
			}
			root->data = curr->data;
			root->parcel = curr->parcel;
			root->right = deleteNode(root->right, curr->data);
		}
	}
	// update height
	root->height = 1 + getMax(getHeight(root->left), getHeight(root->right));
	// update balance factor
	int balance = getBalance(root);
	// Left side
	if (balance > 1) {
		// Left Left Case
		if (getBalance(root->left) >= 0) {
			return rightRotate(root);
		}
		// Left Right Case
		else {
			root->left = leftRotate(root->left);
			return rightRotate(root);
		}
	}
	// Right side
	else if (balance < -1) {
		// Right Right Case
		if (getBalance(root->right) <= 0) {
			return leftRotate(root);
		}
		// Right Left Case
		else {
			root->right = rightRotate(root->right);
			return leftRotate(root);
		}
	}
	else { // no unbalancing
		return root;
	}
}

void preOrder(AVLNode* root) {
	if (root == nullptr) {
		return;
	}
	cout << root->data << " ";
	preOrder(root->left);
	preOrder(root->right);
}

void inOrder(AVLNode* root) {
	if (root == nullptr) {
		return;
	}
	inOrder(root->left);
	cout << root->data << " ";
	inOrder(root->right);
}

void postOrder(AVLNode* root) {
	if (root == nullptr) {
		return;
	}
	postOrder(root->left);
	postOrder(root->right);
	cout << root->data << " ";
}

int avlSearchSteps(AVLNode* root, int key) {
	int steps = 0;
	AVLNode* temp = root;
	while (temp != nullptr) {
		steps++;
		if (key == temp->data) {
			return steps;
		}
		else if (key < temp->data) {
			temp = temp->left;
		}
		else {
			temp = temp->right;
		}
	}
	return steps;
}

void avlDestroy(AVLNode* root)
{
	if (root == nullptr)
	{
		return;
	}
	avlDestroy(root->left);
	avlDestroy(root->right);
	delete root;
}

void printMenu()
{
	cout << endl;
	cout << "========================================" << endl << endl;
	cout << "        ROUTEWISE DELIVERY SYSTEM" << endl << endl;
	cout << "========================================" << endl;
	cout << " 1. Register Customer" << endl;
	cout << " 2. Register Parcel" << endl;
	cout << " 3. Search Parcel" << endl;
	cout << " 4. Add Normal Delivery Request" << endl;
	cout << " 5. Add Urgent Delivery Request" << endl;
	cout << " 6. Process Next Delivery" << endl;
	cout << " 7. Mark Parcel as Delivered" << endl;
	cout << " 8. Undo Last Operation" << endl;
	cout << " 9. Display Pending Deliveries" << endl;
	cout << "10. Display Parcel Records" << endl;
	cout << "11. Display City Network (add / display)" << endl;
	cout << "12. BFS Network Traversal" << endl;
	cout << "13. DFS Network Traversal" << endl;
	cout << "14. Find Shortest Delivery Route" << endl;
	cout << "15. Generate Minimum Delivery Network" << endl;
	cout << "16. Compare BST and AVL Performance" << endl;
	cout << "17. Display System Statistics" << endl;
	cout << "18. Exit" << endl;
	cout << "19. Load Demo Data" << endl;
	cout << "========================================" << endl;
}


/* -----------------------
	THE INTEGRATED SYSTEM
   ----------------------- */

int RouteWise::idealHeight(int n)
{
	int levels = 0;
	int nodesAtMost = 0;
	int levelNodes = 1;
	while (nodesAtMost < n) {
		nodesAtMost = nodesAtMost + levelNodes;
		levelNodes = levelNodes * 2;
		levels++;
	}
	return levels;
}

int RouteWise::chooseLocation(string prompt) {
	int number = readIntRange(prompt, 1, city.getCount());
	return number - 1;
}

bool RouteWise::createParcel(int trackingId, int customerId, string source, string destination, double weight, int priority) {
	if (trackingId <= 0) {
		return false;
	}
	if (hashTable.find(trackingId) != nullptr) {
		return false;
	}
	if (customers.find(customerId) == nullptr) {
		return false;
	}
	Parcel* parcel = parcels.add(trackingId, customerId, source, destination, weight, priority);
	hashTable.insert(parcel);
	bst.insertNode(trackingId, parcel);
	avlRoot = insert(avlRoot, trackingId, parcel);
	return true;
}

bool RouteWise::queueNormal(Parcel* parcel) {
	if (parcel->status != STATUS_REGISTERED) {
		return false;
	}
	arrivalCounter++;
	parcel->seq = arrivalCounter;
	parcel->urgent = false;
	parcel->status = STATUS_PENDING;
	normalQueue.enqueue(parcel->trackingId);
	return true;
}

bool RouteWise::queueUrgent(Parcel* parcel) {
	if (parcel->status != STATUS_REGISTERED) {
		return false;
	}
	arrivalCounter++;
	parcel->seq = arrivalCounter;
	parcel->urgent = true;
	parcel->status = STATUS_PENDING;
	pushUrgent(parcel);
	return true;
}

void RouteWise::pushUrgent(Parcel* parcel) {
	HeapItem item;
	item.priority = parcel->priority;
	item.seq = parcel->seq;
	item.id = parcel->trackingId;
	urgentHeap.insert(item);
}

Parcel* RouteWise::askParcel() {
	int id = readInt("Enter tracking ID: ");
	Parcel* parcel = hashTable.find(id);
	if (parcel == nullptr) {
		cout << "No parcel with tracking ID " << id << "." << endl;
	}
	return parcel;
}

RouteWise::RouteWise() : hashTable(31), urgentHeap(8) {
	avlRoot = nullptr;
	arrivalCounter = 0;
	loadData();
}

RouteWise::~RouteWise() {
	saveData();
	avlDestroy(avlRoot);
}

void RouteWise::registerCustomer() {
	int id = readInt("Customer ID: ");
	if (id <= 0) {
		cout << "Customer ID must be positive." << endl;
		return;
	}
	if (customers.find(id) != nullptr) {
		cout << "A customer with this ID already exists." << endl;
		return;
	}
	string name = readLine("Name: ");
	string phone = readLine("Phone number: ");
	string address = readLine("Address: ");
	customers.add(id, name, phone, address);
	saveData();
	cout << "Customer registered." << endl;
}

void RouteWise::registerParcel() {
	int trackingId = readInt("Tracking ID: ");
	if (trackingId <= 0) {
		cout << "Tracking ID must be positive." << endl;
		return;
	}
	if (hashTable.find(trackingId) != nullptr) {
		cout << "This tracking ID is already used." << endl;
		return;
	}
	int customerId = readInt("Customer ID: ");
	if (customers.find(customerId) == nullptr) {
		cout << "Customer not found. Register the customer first (option 1)." << endl;
		return;
	}
	string source = readLine("Source: ");
	string destination = readLine("Destination: ");
	double weight = readDouble("Weight (kg): ");
	int priority = readIntRange("Priority (1 = lowest, 10 = highest): ", 1, 10);
	createParcel(trackingId, customerId, source, destination, weight, priority);
	saveData();
	cout << "Parcel registered. Status: Registered." << endl;
}

void RouteWise::searchParcel() {
	int id = readInt("Enter tracking ID: ");
	int probes = 0;
	Parcel* parcel = hashTable.find(id, probes);
	if (parcel == nullptr) {
		cout << "Parcel not found (" << probes << " slot(s) checked)." << endl;
		return;
	}
	parcel->display();
	Customer* owner = customers.find(parcel->customerId);
	if (owner != nullptr) {
		cout << "Owner: " << owner->name << " | " << owner->phone << endl;
	}
	cout << "Found in the hash table after checking " << probes << " slot(s)." << endl;
}

void RouteWise::addNormalRequest() {
	Parcel* parcel = askParcel();
	if (parcel == nullptr) {
		return;
	}
	if (!queueNormal(parcel)) {
		cout << "Only parcels with status Registered can be queued. Current status: " << statusName(parcel->status) << "." << endl;
		return;
	}
	saveData();
	cout << "Parcel " << parcel->trackingId << " added to the normal delivery queue." << endl;
}

void RouteWise::addUrgentRequest() {
	Parcel* parcel = askParcel();
	if (parcel == nullptr) {
		return;
	}
	if (!queueUrgent(parcel)) {
		cout << "Only parcels with status Registered can be queued. Current status: " << statusName(parcel->status) << "." << endl;
		return;
	}
	saveData();
	cout << "Parcel " << parcel->trackingId << " added to the urgent heap with priority " << parcel->priority << "." << endl;
}

void RouteWise::processNextDelivery() {
	Parcel* parcel = nullptr;
	if (!urgentHeap.isEmpty()) {
		HeapItem item;
		urgentHeap.extractMax(item);
		parcel = hashTable.find(item.id);
	}
	else if (!normalQueue.isEmpty()) {
		int id;
		normalQueue.dequeue(id);
		parcel = hashTable.find(id);
	}
	else {
		cout << "No pending deliveries." << endl;
		return;
	}

	UndoRecord record;
	record.trackingId = parcel->trackingId;
	record.action = ACTION_PROCESS;
	record.oldStatus = parcel->status;
	undoStack.push(record);

	parcel->status = STATUS_IN_TRANSIT;
	if (parcel->urgent) {
		cout << "Processing URGENT parcel (priority " << parcel->priority << "): ";
	}
	else {
		cout << "Processing NORMAL parcel: ";
	}
	cout << endl;
	parcel->display();
	saveData();
}

void RouteWise::markDelivered() {
	Parcel* parcel = askParcel();
	if (parcel == nullptr) {
		return;
	}
	if (parcel->status != STATUS_IN_TRANSIT) {
		cout << "Only parcels that are In Transit can be delivered. Current status: " << statusName(parcel->status) << "." << endl;
		return;
	}
	UndoRecord record;
	record.trackingId = parcel->trackingId;
	record.action = ACTION_DELIVER;
	record.oldStatus = parcel->status;
	undoStack.push(record);

	parcel->status = STATUS_DELIVERED;
	history.addLast(parcel->trackingId);
	saveData();
	cout << "Parcel " << parcel->trackingId << " marked as Delivered and added to history." << endl;
}

void RouteWise::undoLastOperation() {
	UndoRecord record;
	if (!undoStack.pop(record)) {
		cout << "Nothing to undo." << endl;
		return;
	}
	Parcel* parcel = hashTable.find(record.trackingId);

	if (record.action == ACTION_PROCESS) {
		parcel->status = STATUS_PENDING;
		if (parcel->urgent) {
			pushUrgent(parcel);
		}
		else {
			normalQueue.enqueueFront(parcel->trackingId);
		}
		cout << "Undo: processing of parcel " << parcel->trackingId << " reversed. It is Pending again." << endl;
	}
	else {
		parcel->status = STATUS_IN_TRANSIT;
		history.removeLast();
		cout << "Undo: delivery of parcel " << parcel->trackingId << " reversed. It is In Transit again." << endl;
	}
	saveData();
}

void RouteWise::displayPendingDeliveries() {
	cout << "--- Urgent deliveries (dispatch order) ---" << endl;
	if (urgentHeap.isEmpty()) {
		cout << "None." << endl;
	}
	else {
		int n = 0;
		HeapItem* items = urgentHeap.getSortedCopy(n);
		for (int i = 0; i < n; i++) {
			cout << (i + 1) << ". ";
			Parcel* parcel = hashTable.find(items[i].id);
			parcel->display();
		}
		delete[] items;
	}

	cout << "--- Normal deliveries (arrival order) ---" << endl;
	if (normalQueue.isEmpty()) {
		cout << "None." << endl;
	}
	else {
		QueueNode* current = normalQueue.getFront();
		int position = 1;
		while (current != nullptr) {
			cout << position << ". ";
			Parcel* parcel = hashTable.find(current->value);
			parcel->display();
			position++;
			current = current->next;
		}
	}
}

void RouteWise::displayParcelRecords() {
	cout << "--- All parcels (registration order) ---" << endl;
	parcels.display();
	cout << "--- BST inorder (sorted) ---" << endl;
	bst.inOrder();
	cout << endl;
	cout << "--- BST preorder ---" << endl;
	bst.preOrder();
	cout << endl;
	cout << "--- BST postorder ---" << endl;
	bst.postOrder();
	cout << endl;
	cout << "--- AVL inorder (sorted) ---" << endl;
	inOrder(avlRoot);
	cout << endl;
	cout << "--- AVL preorder ---" << endl;
	preOrder(avlRoot);
	cout << endl;
	cout << "--- Customers ---" << endl;
	customers.display();
	cout << "--- Delivery history (oldest first) ---" << endl;
	if (history.getHead() == nullptr) {
		cout << "No completed deliveries." << endl;
	}
	else {
		HistoryNode* current = history.getHead();
		while (current != nullptr) {
			Parcel* parcel = hashTable.find(current->trackingId);
			parcel->display();
			current = current->next;
		}
	}
}

void RouteWise::loadSampleNetwork() {
	string places[8] = { "Warehouse", "City Center", "University", "Hospital", "Airport", "Railway Station", "Industrial Area", "Residential Area" };
	for (int i = 0; i < 8; i++) {
		city.addLocation(places[i]);
	}
	string from[12] = { "Warehouse", "Warehouse", "Warehouse", "City Center", "City Center", "City Center", "University", "University", "Hospital", "Airport", "Railway Station", "Industrial Area" };
	string to[12] = { "City Center", "Industrial Area", "Railway Station", "University", "Hospital", "Railway Station", "Airport", "Hospital", "Residential Area", "Residential Area", "Industrial Area", "Residential Area" };
	int km[12] = { 4, 6, 7, 5, 3, 4, 9, 4, 5, 7, 3, 8 };
	for (int i = 0; i < 12; i++) {
		city.addRoad(city.findLocation(from[i]), city.findLocation(to[i]), km[i]);
	}
}

void RouteWise::networkMenu() {
	int choice = -1;
	while (choice != 0) {
		cout << endl;
		cout << "--- City Delivery Network ---" << endl;
		cout << "1. Add location" << endl;
		cout << "2. Add road" << endl;
		cout << "3. Display network (list and matrix)" << endl;
		cout << "4. Load sample network" << endl;
		cout << "0. Back" << endl;
		choice = readIntRange("Choice: ", 0, 4);

		if (choice == 1) {
			string name = readLine("Location name: ");
			if (city.addLocation(name)) {
				saveData();
				cout << "Location added." << endl;
			}
			else {
				cout << "Could not add (empty name, duplicate, or network is full)." << endl;
			}
		}
		else if (choice == 2) {
			if (city.getCount() < 2) {
				cout << "Add at least two locations first." << endl;
			}
			else {
				city.displayLocations();
				int a = chooseLocation("First location number: ");
				int b = chooseLocation("Second location number: ");
				int w = readInt("Road length / cost (positive): ");
				if (city.addRoad(a, b, w)) {
					saveData();
					cout << "Road added." << endl;
				}
				else {
					cout << "Could not add (same location, road already exists, or weight not positive)." << endl;
				}
			}
		}
		else if (choice == 3) {
			if (city.getCount() == 0) {
				cout << "The network is empty." << endl;
			}
			else {
				city.displayList();
				cout << endl;
				city.displayMatrix();
			}
		}
		else if (choice == 4) {
			loadSampleNetwork();
			saveData();
			cout << "Sample network loaded." << endl;
		}
	}
}

void RouteWise::networkTraversal(bool useBfs) {
	if (city.getCount() == 0) {
		cout << "The network is empty. Use option 11 first." << endl;
		return;
	}
	city.displayLocations();
	int start = chooseLocation("Start location number: ");
	int dest = -1;
	int wantDest = readIntRange("Check if a destination is reachable? (1 = yes, 0 = no): ", 0, 1);
	if (wantDest == 1) {
		dest = chooseLocation("Destination location number: ");
	}
	if (useBfs) {
		city.bfs(start, dest);
	}
	else {
		city.dfs(start, dest);
	}
}

void RouteWise::findShortestRoute() {
	if (city.getCount() < 2) {
		cout << "The network needs at least two locations. Use option 11 first." << endl;
		return;
	}
	city.displayLocations();
	int src = chooseLocation("Source location number: ");
	int dst = chooseLocation("Destination location number: ");
	city.shortestPath(src, dst);
}

void RouteWise::generateMST() {
	city.minimumSpanningTree();
}

void RouteWise::compareBSTandAVL() {
	int n = parcels.getCount();
	cout << "--- Current parcel index (" << n << " parcels) ---" << endl;
	cout << left << setw(25) << "BST height" << ": " << bst.getHeight() << endl;
	cout << left << setw(25) << "AVL height" << ": " << getHeight(avlRoot) << endl;
	cout << "Smallest possible height: " << idealHeight(n) << endl;

	cout << endl;
	int big = readIntRange("Experiment: insert IDs 1..N in sorted order. Enter N (1-500): ", 1, 500);
	BST testBst;
	AVLNode* testAvl = nullptr;
	for (int k = 1; k <= big; k++) {
		testBst.insertNode(k, nullptr);
		testAvl = insert(testAvl, k, nullptr);
	}
	cout << "N = " << big << endl;
	cout << "BST height: " << testBst.getHeight() << "   steps to find " << big << ": " << testBst.searchSteps(big) << endl;
	cout << "AVL height: " << getHeight(testAvl) << "   steps to find " << big << ": " << avlSearchSteps(testAvl, big) << endl;
	cout << "Smallest possible height: " << idealHeight(big) << endl;
	cout << "Sorted input turns a plain BST into a linked list. The AVL tree keeps its height close to log2(N)." << endl;
	avlDestroy(testAvl);
}

void RouteWise::displayStatistics() {
	cout << "--- System statistics ---" << endl;
	cout << left << setw(25) << "Customers registered" << ": " << customers.getCount() << endl;
	cout << left << setw(25) << "Parcels registered" << ": " << parcels.getCount() << endl;
	cout << left << setw(25) << "  Registered" << ": " << parcels.countWithStatus(STATUS_REGISTERED) << endl;
	cout << left << setw(25) << "  Pending" << ": " << parcels.countWithStatus(STATUS_PENDING) << endl;
	cout << left << setw(25) << "  In Transit" << ": " << parcels.countWithStatus(STATUS_IN_TRANSIT) << endl;
	cout << left << setw(25) << "  Delivered" << ": " << parcels.countWithStatus(STATUS_DELIVERED) << endl;
	cout << left << setw(25) << "Normal queue size" << ": " << normalQueue.getSize() << endl;
	cout << left << setw(25) << "Urgent heap size" << ": " << urgentHeap.getSize() << endl;
	cout << left << setw(25) << "Undo stack size" << ": " << undoStack.getSize() << endl;
	cout << left << setw(25) << "Delivery history size" << ": " << history.getCount() << endl;
	cout << left << setw(25) << "Hash table" << ": " << hashTable.getCount() << " / " << hashTable.getCapacity() << " slots, " << hashTable.getCollisions() << " collision(s)" << endl;
	cout << left << setw(25) << "BST height / AVL height" << ": " << bst.getHeight() << " / " << getHeight(avlRoot) << endl;
	cout << left << setw(25) << "Locations / roads" << ": " << city.getCount() << " / " << city.getRoadCount() << endl;
}

void RouteWise::loadDemoData() {
	customers.add(1, "Ali Khan", "0300-1111111", "Model Town");
	customers.add(2, "Sara Ahmed", "0301-2222222", "Gulberg");
	customers.add(3, "Usman Raza", "0302-3333333", "Satellite Town");
	customers.add(4, "Hina Malik", "0303-4444444", "Peoples Colony");

	createParcel(1001, 1, "Warehouse", "Airport", 2.5, 3);
	createParcel(1002, 2, "Warehouse", "Hospital", 1.0, 9);
	createParcel(1003, 3, "Warehouse", "University", 4.2, 5);
	createParcel(1004, 4, "Warehouse", "Residential Area", 0.8, 5);
	createParcel(1005, 1, "Warehouse", "Railway Station", 7.5, 8);
	createParcel(1006, 2, "Warehouse", "Industrial Area", 12.0, 2);
	createParcel(1007, 3, "Warehouse", "City Center", 3.3, 9);
	createParcel(1008, 4, "Warehouse", "Airport", 6.1, 1);
	createParcel(1009, 1, "Warehouse", "Hospital", 0.5, 7);
	createParcel(1010, 2, "Warehouse", "University", 2.2, 4);

	queueNormal(hashTable.find(1001));
	queueNormal(hashTable.find(1003));
	queueNormal(hashTable.find(1004));
	queueNormal(hashTable.find(1006));
	queueUrgent(hashTable.find(1002));
	queueUrgent(hashTable.find(1005));
	queueUrgent(hashTable.find(1007));
	queueUrgent(hashTable.find(1009));

	loadSampleNetwork();
	saveData();
	cout << "Demo data loaded: 4 customers, 10 parcels (1001-1010), 8 locations, 12 roads." << endl;
	cout << "1001, 1003, 1004, 1006 are queued as normal. 1002, 1005, 1007, 1009 are queued as urgent." << endl;
	cout << "1008 and 1010 are still Registered." << endl;
}

int Graph::getWeight(int a, int b) {
	if (a < 0 || b < 0 || a >= count || b >= count) {
		return 0;
	}
	return matrix[a][b];
}

/* ----------------------------------------------------------------------
	FILE STORAGE  (customers.txt, parcels.txt, network.txt, history.txt)
   ---------------------------------------------------------------------- */

void RouteWise::saveData() {
	ofstream file("customers.txt");
	Customer* c = customers.getHead();
	while (c != nullptr) {
		file << c->id << "|" << c->name << "|" << c->phone << "|" << c->address << "\n";
		c = c->next;
	}
	file.close();

	file.open("parcels.txt");
	Parcel* p = parcels.getHead();
	while (p != nullptr) {
		file << p->trackingId << "|" << p->customerId << "|" << p->source << "|" << p->destination << "|" << p->weight << "|" << p->priority << "|" << p->status << "|" << p->urgent << "|" << p->seq << "\n";
		p = p->next;
	}
	file.close();

	file.open("network.txt");
	file << city.getCount() << "\n";
	for (int i = 0; i < city.getCount(); i++) {
		file << city.getName(i) << "\n";
	}
	for (int i = 0; i < city.getCount(); i++) {
		for (int j = i + 1; j < city.getCount(); j++) {
			int weight = city.getWeight(i, j);
			if (weight > 0) {
				file << i << "|" << j << "|" << weight << "\n";
			}
		}
	}
	file.close();

	file.open("history.txt");
	HistoryNode* h = history.getHead();
	while (h != nullptr) {
		file << h->trackingId << "\n";
		h = h->next;
	}
	file.close();
}

void RouteWise::loadCustomers() {
	ifstream file("customers.txt");
	string line;
	string parts[4];
	while (getline(file, line)) {
		if (splitLine(line, parts, 4) != 4) {
			continue;
		}
		if (!isNumber(parts[0]) || parts[0].find('.') != string::npos) {
			continue;
		}
		int id = stoi(parts[0]);
		if (id > 0) {
			customers.add(id, parts[1], parts[2], parts[3]);
		}
	}
	file.close();
}

void RouteWise::loadParcels() {
	ifstream file("parcels.txt");
	string line;
	string parts[9];
	while (getline(file, line)) {
		if (splitLine(line, parts, 9) != 9) {
			continue;
		}
		bool ok = true;
		for (int i = 0; i < 9; i++) {
			if (i != 2 && i != 3 && !isNumber(parts[i])) {
				ok = false;
			}
		}
		if (!ok) {
			continue;
		}
		int trackingId = stoi(parts[0]);
		int customerId = stoi(parts[1]);
		int status = stoi(parts[6]);
		if (trackingId <= 0 || status > STATUS_DELIVERED) {
			continue;
		}
		if (customers.find(customerId) == nullptr || hashTable.find(trackingId) != nullptr) {
			continue;
		}
		Parcel* parcel = parcels.add(trackingId, customerId, parts[2], parts[3], stod(parts[4]), stoi(parts[5]));
		parcel->status = status;
		parcel->urgent = (parts[7] != "0");
		parcel->seq = stoi(parts[8]);
		hashTable.insert(parcel);
		bst.insertNode(trackingId, parcel);
		avlRoot = insert(avlRoot, trackingId, parcel);
		if (parcel->seq > arrivalCounter) {
			arrivalCounter = parcel->seq;
		}
		if (status == STATUS_PENDING && parcel->urgent) {
			pushUrgent(parcel);
		}
	}
	file.close();
	rebuildNormalQueue();
}

// normal parcels must go back into the queue in arrival (seq) order
void RouteWise::rebuildNormalQueue() {
	int lastSeq = 0;
	while (true) {
		Parcel* best = nullptr;
		Parcel* current = parcels.getHead();
		while (current != nullptr) {
			if (current->status == STATUS_PENDING && !current->urgent && current->seq > lastSeq) {
				if (best == nullptr || current->seq < best->seq) {
					best = current;
				}
			}
			current = current->next;
		}
		if (best == nullptr) {
			return;
		}
		normalQueue.enqueue(best->trackingId);
		lastSeq = best->seq;
	}
}

void RouteWise::loadNetwork() {
	ifstream file("network.txt");
	string line;
	if (!getline(file, line) || !isNumber(line)) {
		return;
	}
	int number = stoi(line);
	for (int i = 0; i < number && i < MAX_LOCATIONS; i++) {
		if (getline(file, line)) {
			city.addLocation(line);
		}
	}
	string parts[3];
	while (getline(file, line)) {
		if (splitLine(line, parts, 3) != 3) {
			continue;
		}
		if (!isNumber(parts[0]) || !isNumber(parts[1]) || !isNumber(parts[2])) {
			continue;
		}
		city.addRoad(stoi(parts[0]), stoi(parts[1]), stoi(parts[2]));
	}
	file.close();
}

void RouteWise::loadHistory() {
	ifstream file("history.txt");
	string line;
	while (getline(file, line)) {
		if (!isNumber(line)) {
			continue;
		}
		int id = stoi(line);
		if (hashTable.find(id) != nullptr) {
			history.addLast(id);
		}
	}
	file.close();
}

void RouteWise::loadData() {
	loadCustomers();
	loadParcels();
	loadNetwork();
	loadHistory();
}