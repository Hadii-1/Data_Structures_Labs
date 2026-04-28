#pragma once

#include<iostream>
#include<string>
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

class StockAVL {
	Node* root;

	int height(Node* n) {
		if (n == nullptr) {
			return 0;
		}
		else
			return n->height;
	}
	int max(int a, int b) {
		if (a > b) {
			return a;
		}
		else
			return b;
	}
	int getBalance(Node* n) {
		if (!n) {
			return 0;

		}
		else
			return height(n->left) - height(n->right);
	}
	Node* rightRotate(Node* n) {
		Node* nLeft = n->left;
		Node* nLRight = nLeft->right;

		nLeft->right = n;
		n->left = nLRight;

		n->height = 1 + max(height(n->left), height(n->right));
		nLeft->height = 1 + max(height(nLeft->left), height(nLeft->right));

		return nLeft;
	}
	Node* leftRotate(Node* n) {
		Node* y = n->right;
		Node* T2 = y->left;

		y->left = n;
		n->right = T2;

		n->height = max(height(n->left), height(n->right)) + 1;
		y->height = max(height(y->left), height(y->right)) + 1;

		return y;
	}
	Node* insert(Node* node, Stock s, bool& success) {
		if (!node) {
			Node* n = new Node;
			n->data = s;
			n->left = nullptr;
			n->right = nullptr;
			n->height = 1;

			success = true;
			return n;
		}
		if (s.stockID < node->data.stockID) {
			node->left = insert(node->left, s, success);
		}
			
		else if (s.stockID > node->data.stockID) {
			node->right = insert(node->right, s, success);
		}
		else {
			success = false;
			return node;
		}
		node->height = 1 + max(height(node->left), height(node->right));
		int balance = getBalance(node);

		if (balance > 1 && s.stockID < node->left->data.stockID) {
			return rightRotate(node);
		}
		if (balance < -1 && s.stockID > node->right->data.stockID) {
			return leftRotate(node);
		}
		if (balance > 1 && s.stockID > node->left->data.stockID) {
			node->left = leftRotate(node->left);
			return rightRotate(node);
		}
		if (balance < -1 && s.stockID < node->right->data.stockID) {
			node->right = rightRotate(node->right);
			return leftRotate(node);
		}
		return node;
	}
	Node* findNode(Node* node, int id) {
		if (!node) {
			return nullptr;
		}
		if (id == node->data.stockID) {
			return node;
		}
		if (id < node->data.stockID) {
			return findNode(node->left,id);
		}
		return findNode(node->right, id);
	}
	Node* minValueNode(Node* node) {
		while (node->left != nullptr)
			node = node->left;
		return node;
	}
	Node* deleteNode(Node* root, int id, bool& success) {
		if (!root) {
			success = false;
			return root;
		}
		if (id < root->data.stockID) {
			root->left = deleteNode(root->left, id, success);
		}
		else if (id > root->data.stockID) {
			root->right = deleteNode(root->right, id, success);
		}
		else {
			success = true;
			if (!root->left || !root->right) {
				Node* temp;
				if (root->left != nullptr) {
					temp = root->left;
				}
				else {
					temp = root->right;
				}
				if (!temp) {
					delete root;
					return nullptr;
				}
				else {
					*root = *temp;
					delete temp;
				}
			}
			else {
				Node* temp =  minValueNode(root->right);
				root->data = temp->data;
				root->right = deleteNode(root->right, temp->data.stockID, success);
			}
		}
		root->height = 1 + max(height(root->left), height(root->right));
		int balance = getBalance(root);

		if (balance > 1 && getBalance(root->left) >= 0) {
			return rightRotate(root);
		}
			

		if (balance > 1 && getBalance(root->left) < 0) {
			root->left = leftRotate(root->left);
			return rightRotate(root);
		}

		if (balance < -1 && getBalance(root->right) <= 0) {
			return leftRotate(root);
		}
			

		if (balance < -1 && getBalance(root->right) > 0) {
			root->right = rightRotate(root->right);
			return leftRotate(root);
		}
		return root;
	}
	int countNodes(Node* node) {
		if (!node) {
			return 0;
		}
		return 1 + countNodes(node->left) + countNodes(node->right);
	}
	bool checkBalanced(Node* node) {
		if (!node) 
			return true;

		int b = getBalance(node);
		if (b > 1 || b < -1) {
			return false;
		}
		return checkBalanced(node->left) && checkBalanced(node->right);
	}

	void findMax(Node* node, Stock& res) {
		if (!node) {
			return;
		}
		if (node->data.price > res.price) {
			res = node->data;
		}
		findMax(node->left, res);
		findMax(node->right, res);
	}

	void findMin(Node* node, Stock& res) {
		if (!node) {
			return;
		}
		if (node->data.price < res.price) {
			res = node->data;
		}
		findMin(node->left, res);
		findMin(node->right, res);
	}
	void collectRange(Node* node, float minP, float maxP, Stock* arr, int& count) {
		if (!node) {
			return;
		}

		collectRange(node->left, minP, maxP, arr, count);

		if (node->data.price >= minP && node->data.price <= maxP) {
			arr[count++] = node->data;
		}
		collectRange(node->right, minP, maxP, arr, count);
	}

public:
	StockAVL() {
		root = nullptr;
	}


	bool addStock(int id, const char* name, float price) {
		Stock s;
		s.stockID = id;
		strcpy(s.name, name);
		s.price = price;

		bool success = false;
		root = insert(root, s, success);
		return success;
	}
	bool updatePrice(int id, float newPrice) {
		Node* n = findNode(root, id);
		if (!n) {
			return false;
		}

		n->data.price = newPrice;
		return true;
	}

	bool removeStock(int id) {
		bool success = false;
		root = deleteNode(root, id, success);
		return success;
	}

	Stock* findStock(int id) {
		Node* n = findNode(root, id);
		
		if (n != nullptr) {
			return &n->data;
		}
		else
			return nullptr;
	}

	Stock* getStocksInPriceRange(float minP, float maxP, int& count) {
		count = 0;
		Stock* arr = new Stock[1000]; 
		collectRange(root, minP, maxP, arr, count);
		return arr;
	}
	Stock getHighestPricedStock() {
		if (!root)
			return { -1, "", 0 };

		Stock res = root->data;
		findMax(root, res);
		return res;
	}

	Stock getLowestPricedStock() {
		if (!root) 
			return { -1, "", 0 };

		Stock res = root->data;
		findMin(root, res);
		return res;
	}

	bool isBalanced() {
		return checkBalanced(root);
	}

	int getHeight() {
		return height(root);
	}

	int getTotalStocks() {
		return countNodes(root);
	}
};