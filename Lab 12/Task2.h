#pragma once
#include <iostream>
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
	Node(Player p) {
		data = p;
		left = right = nullptr;
		height = 1;
	}
};

class LeaderboardAVL {
	Node* root;
	int totalPlayers;

	int getHeight(Node* n) {
		if (n != nullptr) {
			return n->height;
		}
		else
			return 0;
	}
	int getBalance(Node* n) {
		if (n != nullptr) {
			return getHeight(n->left) - getHeight(n->right);
		}
		else
			return 0;
	}
	int max(int a, int b) {
		if (a > b) {
			return a;
		}
		else
			return b;
	}
	bool isLess(Player a, Player b) {
		if (a.score != b.score) {
			return a.score > b.score;
		}
		return a.playerID < b.playerID;
	}
	Node* rightRotate(Node* n) {
		Node* nLeft = n->left;
		Node* nLRight = nLeft->right;

		nLeft->right = n;
		n->left = nLRight;

		n->height = 1 + max(getHeight(n->left), getHeight(n->right));
		nLeft->height = 1 + max(getHeight(nLeft->left), getHeight(nLeft->right));

		return nLeft;
	}
	Node* leftRotate(Node* n) {
		Node* y = n->right;
		Node* T2 = y->left;

		y->left = n;
		n->right = T2;

		n->height = max(getHeight(n->left), getHeight(n->right)) + 1;
		y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

		return y;
	}

	Node* insert(Node* node, Player p) {
		if (!node) {
			return new Node(p);
		}
	
		if (isLess(p, node->data)) {
			node->left = insert(node->left, p);
		}
		else {
			node->right = insert(node->right, p);
		}
			
		node->height = 1 + max(getHeight(node->left), getHeight(node->right));

		int balance = getBalance(node);

		// Rotations
		if (balance > 1 && isLess(p, node->left->data)) {
			return rightRotate(node);
		}
			

		if (balance < -1 && !isLess(p, node->right->data)) {
			return leftRotate(node);
		}
			

		if (balance > 1 && !isLess(p, node->left->data)) {
			node->left = leftRotate(node->left);
			return rightRotate(node);
		}

		if (balance < -1 && isLess(p, node->right->data)) {
			node->right = rightRotate(node->right);
			return leftRotate(node);
		}

		return node;
	}
	Node* getMin(Node* node) {
		while (node->left)
			node = node->left;
		return node;
	}

	Node* deleteNode(Node* node, Player p) {
		if (!node) {
			return node;
		}

		if (isLess(p, node->data)) {
			node->left = deleteNode(node->left, p);
		}
			
		else if (isLess(node->data, p)) {
			node->right = deleteNode(node->right, p);
		}
	
		else {
			if (!node->left || !node->right) {
				Node* temp = node->left ? node->left : node->right;

				if (!temp) {
					temp = node;
					node = nullptr;
				}
				else
					*node = *temp;

				delete temp;
			}
			else {
				Node* temp = getMin(node->right);
				node->data = temp->data;
				node->right = deleteNode(node->right, temp->data);
			}
		}

		if (!node) {
			return node;
		}

		node->height = 1 + max(getHeight(node->left), getHeight(node->right));
		int balance = getBalance(node);

		
		if (balance > 1 && getBalance(node->left) >= 0) {
			return rightRotate(node);
		}
		if (balance > 1 && getBalance(node->left) < 0) {
			node->left = leftRotate(node->left);
			return rightRotate(node);
		}

		if (balance < -1 && getBalance(node->right) <= 0) {
			return leftRotate(node);
		}
			

		if (balance < -1 && getBalance(node->right) > 0) {
			node->right = rightRotate(node->right);
			return leftRotate(node);
		}

		return node;
	}
	Player* findByID(Node* node, int id) {
		if (!node) {
			return nullptr;
		}
		if (node->data.playerID == id) {
			return &node->data;
		}
		Player* left = findByID(node->left, id);
		if (left) {
			return left;
		}
		return findByID(node->right, id);
	}
	// traversing 
	void topK(Node* node, Player* arr, int k, int& count) {
		if (!node || count >= k) {
			return;
		}

		topK(node->left, arr, k, count);

		if (count < k) {
			arr[count++] = node->data;
		}
			

		topK(node->right, arr, k, count);
	}
	void displayDesc(Node* node) {
		if (!node) return;
		displayDesc(node->left);
		cout << node->data.name << " (" << node->data.score << ")" << endl;
		displayDesc(node->right);
	}
	int countHigher(Node* node, int score) {
		if (!node) {
			return 0;
		}
		if (node->data.score > score) {
			return 1 + countHigher(node->left, score) + countHigher(node->right, score);
		}
		return countHigher(node->left, score);

	} 

	bool checkBalance(Node* node) {
		if (!node) {
			return true;
		}
		int bf = getBalance(node);
		if (bf > 1 || bf < -1) {
			return false;
		}

		return checkBalance(node->left) && checkBalance(node->right);
	}

	public:
		LeaderboardAVL() {
			root = nullptr;
			totalPlayers = 0;
		}

		bool addPlayer(int id, const char* name, int score) {
			if (findPlayer(id)) {
				return false;
			}

			Player p;

			p.playerID = id;
			strcpy(p.name, name);
			p.score = score;

			root = insert(root, p);
			totalPlayers++;
			return true;
		}
		bool removePlayer(int id) {
			Player* p = findPlayer(id);
			if (!p) {
				return false;
			}

			root = deleteNode(root, *p);
			totalPlayers--;
			return true;
		}

		bool updateScore(int id, int newScore) {
			Player* p = findPlayer(id);
			if (!p) {
				return false;
			}

			Player temp = *p;
			removePlayer(id);

			temp.score = newScore;
			root = insert(root, temp);
			totalPlayers++;

			return true;
		}


		Player* findPlayer(int id) {
			return findByID(root, id);
		}

		Player getTopPlayer() {
			Node* curr = root;
			while (curr && curr->left) {
				curr = curr->left;
			}
				
			return curr->data;
		}

		Player getLowestPlayer() {
			Node* curr = root;
			while (curr && curr->right) {
				curr = curr->right;
			}
				
			return curr->data;
		}

		Player* getTopKPlayers(int k, int& outCount) {
			Player* arr = new Player[k];
			outCount = 0;
			topK(root, arr, k, outCount);
			return arr;
		}

		int getRank(int id) {
			Player* p = findPlayer(id);
			if (!p) {
				return -1;
			}

			int higher = countHigher(root, p->score);
			return higher + 1;
		}

		bool isBalanced() {
			return checkBalance(root);
		}

		int getHeight() {
			return getHeight(root);
		}

		int getTotalPlayers() {
			return totalPlayers;
		}

		void displayDescending() {
			displayDesc(root);
		}
};