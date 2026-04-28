#pragma once
#include<iostream>
using namespace std;


struct node {
	int ID;
	string name;
	float salary;
	int deptID;
	
	node* left;
	node* right;

	node() {
		name = "";
		ID = 0;
		deptID = 0;
		salary = 0;
		left = right = nullptr;
	}
	node(int id, string n, float s, int d) {
		ID = id;
		name = n;
		salary = s;
		deptID = d;
		left = right = nullptr;
	}
};
class EmployeeTree {
	node* root;
public:
	EmployeeTree() {
		root = nullptr;
	}

	int height(node* r){
		if (r == nullptr)
			return -1;

		int leftHeight = height(r->left);
		int rightHeight = height(r->right);

		if (leftHeight > rightHeight)
			return leftHeight + 1;
		else
			return rightHeight + 1;
	}

	void inorder(node* r) {
		if (r == nullptr) return;

		inorder(r->left);
		cout << r->ID << " "<< r->name << " "<< r->salary << " "<< r->deptID << endl;
		inorder(r->right);
	}
	node* findNode(node* n, int id) {
		if (n == nullptr) {
			return nullptr;
		}
		// if found at the root
		if (n->ID == id) {
			return n;
		}
		// traverse to the left side
		node* left = findNode(n->left, id);
		if (left != nullptr) {
			return left;
		}


		// traverse right
		return findNode(n->right, id);
	}
	int countNodes(node* r) {
		if (r == nullptr) {
			return 0;
		}
		return countNodes(r->left) + countNodes(r->right) + 1;
	}
	int countLeaves(node* r) {
		if (r == nullptr) {
			return 0;
		}
		// if any node does not have both left and right it is leaf node
		if (r->left == nullptr && r->right == nullptr) {
			return 1;
		}
		// now move left and righ 
		return countLeaves(r->left) + countLeaves(r->right);
	}
	float salarySum(node* r) {
		// if no root
		if (r == nullptr) {
			return 0;
		}
		// add salary of current node , lefts and rights
		return r->salary + salarySum(r->left) + salarySum(r->right);
	}
	node* highestSalary(node* r) {
		if (r == nullptr) {
			return nullptr;
		}
		// need to keep track of the max 
		node* movingLeft = highestSalary(r->left);
		node* movingRight = highestSalary(r->right);
		node* currentMax = r;
		// if left exist and it is greater than max
		if (movingLeft != nullptr && movingLeft->salary > currentMax->salary) {
			currentMax = movingLeft;
		}
		if (movingRight != nullptr && movingRight->salary > currentMax->salary) {
			currentMax = movingRight;
		}
		return currentMax;
	}
	int belowSalary(node * r , float val) {
		if (r == nullptr) {
			return 0;
		}
		int counter = 0;
		if (r->salary < val) {
			counter = 1;
		}
		return counter + belowSalary(r->left , val) + belowSalary(r->right, val);

	}
	void displayEmployees() {
		inorder(root);
	}
	void updateEmployee(int id, string name, float salary, int dept) {

		node* emp = findNode(root, id);

		if (emp != nullptr) {
			emp->name = name;
			emp->salary = salary;
			emp->deptID = dept;
		}
	}
	bool insertLevel(node*& r, int level, int id, string name, float sal, int dep) {
		if (level == 0) {
			if (r == nullptr) {
				r = new node(id, name, sal, dep); 
				if (root == nullptr) root = r;     
				return true;
			}
			return false;
		}

		if (r == nullptr) 
			return false;  

		if (insertLevel(r->left, level - 1, id, name, sal, dep))
			return true;

		return insertLevel(r->right, level - 1, id, name, sal, dep);
	}
	node* deleteNode(node* r, int id) {
		if (r == nullptr)
			return nullptr;

		if (r->ID == id) {

			if (r->left == nullptr && r->right == nullptr) {
				delete r;
				return nullptr;
			}

			if (r->left == nullptr) {
				node* temp = r->right;
				delete r;
				return temp;
			}

			if (r->right == nullptr) {
				node* temp = r->left;
				delete r;
				return temp;
			}

			node* temp = r->right;
			while (temp->left)
				temp = temp->left;

			r->ID = temp->ID;
			r->name = temp->name;
			r->salary = temp->salary;
			r->deptID = temp->deptID;

			r->right = deleteNode(r->right, temp->ID);
		}
		else {
			r->left = deleteNode(r->left, id);
			r->right = deleteNode(r->right, id);
		}

		return r;
	}
	int totalNodes() {
		return countNodes(root);
	}

	int totalLeaves() {
		return countLeaves(root);
	}

	int heightTree() {
		return height(root);
	}
	void averageSalary() {

		int total = totalNodes();
		if (total == 0) {
			cout << "Average Salary: 0"<< endl;
			return;
		}

		float avg = salarySum(root) / total;

		cout << "Average Salary: " << avg << endl;
	}
	void insertEmployee(int id, string name, float salary, int dept) {

		int h = height(root);

		for (int i = 0; i <= h + 1; i++) {
			if (insertLevel(root, i, id, name, salary, dept))
				return;
		}
	}
	void deleteEmployee(int id) {
		root = deleteNode(root, id);
	}
	void topEmployee() {

		node* emp = highestSalary(root);

		if (emp != nullptr) {
			cout << "Highest Paid: "
				<< emp->name
				<< " Salary: "
				<< emp->salary << endl;
		}
	}

	int countBelowSalary(float value) {
		return belowSalary(root, value);
	}

};