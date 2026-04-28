#include<iostream>
using namespace std;

struct Player {
	int playerID;
	char name[50];
	int score;
};

struct Node {
	Player data;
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

	void insert(int id, int score) {
		root = insert(root, id, score);
	}

	Node* insert(Node* root, int id, int score) {


		if (!searchDuplicate(root, id)) {
			cout << "Duplicate Player ID not allowed: " << id << endl;
			return root;
		}
		if (root == nullptr) {
			Node* temp = new Node;
			temp->data.playerID = id;
			temp->data.score = score;
			temp->left = temp->right = nullptr;
			temp->height = 1;
			return temp;
		}

	
		if (score > root->data.score) {
			root->left = insert(root->left, id, score);
		}
		else if (score < root->data.score) {
			root->right = insert(root->right, id, score);
		}
		else {
			// if scores are equal
			if (id < root->data.playerID) {
				root->left = insert(root->left, id, score);
			}
			else {
				root->right = insert(root->right, id, score);
			}
		}

		root->height = 1 + max(height(root->left), height(root->right));
		int balance = getBalance(root);

		
		if (balance > 1 && compare(id, score, root->left) < 0) {
			return rightRotate(root);
		}

		if (balance < -1 && compare(id, score, root->right) > 0) {
			return leftRotate(root);
		}

		if (balance > 1 && compare(id, score, root->left) > 0) {
			root->left = leftRotate(root->left);
			return rightRotate(root);
		}

		if (balance < -1 && compare(id, score, root->right) < 0) {
			root->right = rightRotate(root->right);
			return leftRotate(root);
		}

		return root;
	}


	int compare(int id, int score, Node* node) {
		if (score > node->data.score) return -1;
		if (score < node->data.score) return 1;
		if (id < node->data.playerID) return -1;
		return 1;
	}

	bool searchDuplicate(Node* root, int id) {
		if (root == nullptr) 
			return true;

		if (root->data.playerID == id) 
			return false;


		return searchDuplicate(root->left, id) &&
			searchDuplicate(root->right, id);
	}

	int max(int a, int b) {
		if(a > b) {
			return a;
		}
		else {
			return b;
		}
	}

	int height(Node* node) {
		if (node == nullptr)
			return 0;
		return node->height;
	}

	int getBalance(Node* node) {
		if (node == nullptr) return 0;
		return height(node->left) - height(node->right);
	}

	Node* rightRotate(Node* N) {
		Node* NLeft = N->left;
		Node* NleftR = NLeft->right;

		NLeft->right = N;
		N->left = NleftR;

		NLeft->height = max(height(NLeft->left), height(NLeft->right)) + 1;
		N->height = max(height(N->left), height(N->right)) + 1;

		cout << "Right Rotation on PlayerID " << N->data.playerID << endl;

		return NLeft;
	}

	Node* leftRotate(Node* N) {
		Node* NRight = N->right;
		Node* NrightL = NRight->left;

		NRight->left = N;
		N->right = NrightL;

		N->height = max(height(N->left), height(N->right)) + 1;
		NRight->height = max(height(NRight->left), height(NRight->right)) + 1;

		cout << "Left Rotation on PlayerID " << N->data.playerID << endl;

		return NRight;
	}

	void inorder(Node* root) {
		if (root != nullptr) {
			inorder(root->left);
			cout << "(" << root->data.playerID << "," << root->data.score << ") ";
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

