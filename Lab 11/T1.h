#pragma once
#include<iostream>
using namespace std;


struct Stock {
	int stockID;
	char name[50];
	float price;
};
struct Node {
	Stock data;
	Node* left;
	Node* right;
	int height;
};

class AVLTree {
	Node* root;


public:
	AVLTree() {
		root = nullptr;
	}
	void insert(int id) {
		root = insert(root, id);
	}
	Node* insert(Node* root, int id) {

		// duplicate check
		if (!searchDuplicate(root, id)) {
			cout << "Duplicate ID not allowed: " << id << endl;
			return root;
		}

		// normal BST insert
		if (root == nullptr) {
			Node* temp = new Node;
			temp->data.stockID = id;
			temp->left = temp->right = nullptr;
			temp->height = 1;
			return temp;
		}

		if (id < root->data.stockID) {
			root->left = insert(root->left, id);
		}
		else if (id > root->data.stockID) {
			root->right = insert(root->right, id);
		}


		root->height = 1 + max(height(root->left), height(root->right));
		int balance = getBalance(root);

		if (balance > 1 && id < root->left->data.stockID) {
			return rightRotate(root);
		}
		if (balance < -1 && id > root->right->data.stockID) {
			return leftRotate(root);
		}
		if (balance > 1 && id > root->left->data.stockID) {
			root->left = leftRotate(root->left);
			return rightRotate(root);
		}
		if (balance < -1 && id < root->right->data.stockID) {
			root->right = rightRotate(root->right);
			return leftRotate(root);
		}

		return root;
	}
	bool searchDuplicate(Node* root, int id) {
		if (root == nullptr) {
			return true;
		}
		if (root->data.stockID == id) {
			return false;
		}
		if (root->data.stockID > id) {
			// search the left side 
			return searchDuplicate(root->left, id);
		}
		else if (root->data.stockID < id) {
			// search the right side 
			return searchDuplicate(root->right, id);

		}
		return true;

	}

	int max(int a, int b) {
		if (a > b) {
			return a;
		}
		else {
			return b;
		}
	}
	int getBalance(Node* node) {
		if (node == nullptr) {
			return 0;
		}
		return height(node->left) - height(node->right);
	}
	int height(Node* node) {
		if (node == nullptr) {
			return 0;
		}
		return node->height;
	}
	Node* rightRotate(Node* N) {
		Node* NLeft = N->left;
		Node* NleftR = NLeft->right;
		NLeft->right = N;
		N->left = NleftR;

		N->height = max(height(N->left), height(N->right)) + 1;
		NLeft->height = max(height(NLeft->left), height(NLeft->right)) + 1;

		cout << "Right Rotation on " << N->data.stockID << endl;

		return NLeft;
	}
	Node* leftRotate(Node* N) {
		Node* NRight = N->right;
		Node* NrightL = NRight->left;
		NRight->left = N;
		N->right = NrightL;
		N->height = max(height(N->left), height(N->right)) + 1;
		NRight->height = max(height(NRight->left), height(NRight->right)) + 1;

		cout << "Left Rotation on " << N->data.stockID << endl;

		return NRight;
	}
	void inorder(Node* root) {
		if (root != nullptr) {
			inorder(root->left);
			cout << root->data.stockID << " ";
			inorder(root->right);
		}
	}
	void display() {
		inorder(root);
		cout << endl;
	}
	void destroy(Node* node) {
		if (node != nullptr) {
			destroy(node->left);
			destroy(node->right);
			delete node;
		}
	}
	~AVLTree() {
		destroy(root);
	}



};