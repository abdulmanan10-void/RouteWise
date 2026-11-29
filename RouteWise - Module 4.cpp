#include"RouteWise.h"

BSTNode::BSTNode(int k, Parcel* p) {
	key = k;
	parcel = p;
	left = nullptr;
	right = nullptr;
}

int BST::heightOf(BSTNode* node) {
	if (node == nullptr) {
		return 0;
	}
	int leftHeight = heightOf(node->left);
	int rightHeight = heightOf(node->right);
	if (leftHeight > rightHeight) {
		return leftHeight + 1;
	}
	else {
		return rightHeight + 1;
	}
}

void BST::destroySubTree(BSTNode* node) {
	if (node == nullptr) {
		return;
	}
	destroySubTree(node->left);
	destroySubTree(node->right);
	delete node;
}

BST::BST() {
	root = nullptr;
	count = 0;
}

BST::~BST() {
	destroySubTree(root);
}

bool BST::insertNode(int key, Parcel* parcel) {
	BSTNode* newNode = new BSTNode(key, parcel);
	if (root == nullptr) {
		root = newNode;
		count++;
		return true;
	}
	BSTNode* temp = root;
	while (true) {
		if (key < temp->key) {
			if (temp->left != nullptr) {
				temp = temp->left;
			}
			else {
				temp->left = newNode;
				count++;
				return true;
			}
		}
		else if (key > temp->key) {
			if (temp->right != nullptr) {
				temp = temp->right;
			}
			else {
				temp->right = newNode;
				count++;
				return true;
			}
		}
		else {
			delete newNode; // duplicate key
			return false;
		}
	}
}

Parcel* BST::search(int key) {
	BSTNode* temp = root;
	while (temp != nullptr) {
		if (key == temp->key) {
			return temp->parcel;
		}
		else if (key < temp->key) {
			temp = temp->left;
		}
		else {
			temp = temp->right;
		}
	}
	return nullptr;
}

void BST::inOrderHelper(BSTNode* node) {
	if (node == nullptr) {
		return;
	}
	inOrderHelper(node->left);
	cout << node->key << " ";
	inOrderHelper(node->right);
}

void BST::preOrderHelper(BSTNode* node) {
	if (node == nullptr) {
		return;
	}
	cout << node->key << " ";
	preOrderHelper(node->left);
	preOrderHelper(node->right);
}

void BST::postOrderHelper(BSTNode* node) {
	if (node == nullptr) {
		return;
	}
	postOrderHelper(node->left);
	postOrderHelper(node->right);
	cout << node->key << " ";
}

void BST::inOrder() {
	inOrderHelper(root);
}

void BST::preOrder() {
	preOrderHelper(root);
}

void BST::postOrder() {
	postOrderHelper(root);
}

int BST::searchSteps(int key) {
	int steps = 0;
	BSTNode* temp = root;
	while (temp != nullptr) {
		steps++;
		if (key == temp->key) {
			return steps;
		}
		else if (key < temp->key) {
			temp = temp->left;
		}
		else {
			temp = temp->right;
		}
	}
	return steps;
}

int BST::getHeight() {
	return heightOf(root);
}

int BST::getCount() {
	return count;
}

AVLNode::AVLNode(int val, Parcel* p) {
	data = val;
	parcel = p;
	height = 1;
	left = right = nullptr;
}