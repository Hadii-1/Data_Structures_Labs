#pragma once
#include<iostream>
using namespace std;
// circular linked List
template<typename T>
struct Node {
	T data;
	Node<T>* next;

};
template <typename T>
class Scheduler {
	Node<T>* head;

public:
	Scheduler() {
		head = nullptr;
	}

	void insertAtHead(T Process) {
		Node<T>* ptr = new Node<T>;
		ptr->data = Process;

		if (head == nullptr) {
			head = ptr;
			ptr->next = head;
			return;
		}

		ptr->next = head;
		head = ptr;
		pointEndToStart();
	}
	void insertAtTail(T studentID) {
		Node<T>* temp = new Node<T>;
		temp->data = studentID;
		temp->next = nullptr;
		if (head == nullptr) {
			head = temp;
			temp->next = head;
			return;
		}
		Node<T>* ptr = head;
		while (ptr->next != head) {
			ptr = ptr->next;
		}
		ptr->next = temp;
		temp->next = head;
	}
	void insertAt(T process, int position) {
		if (position == 1) {
			insertAtHead(process);
			return;
		}
		Node<T>* ptr = head->next;
		Node<T>* prev = head;
		Node<T>* temp = new Node<T>;
		temp->data = process;
		int count = 2;
		while (ptr != head) {
			if (ptr->next == head && count < position) {
				insertAtTail(process);
				delete temp;
				return;
			}

			if (count == position) {
				prev->next = temp;
				temp->next = ptr;
				return;
			}
			else {
				count++;
				prev = ptr;
				ptr = ptr->next;
			}
		}
		insertAtTail(process);
		delete temp;
	}
	bool isEmpty() {
		return head == nullptr;
	}
	void remove(T process) {
		Node<T>* ptr = head;
		if (ptr->data == process) {
			removeFromFirst();
			return;
		}
		Node<T>* prev = head;
		ptr = ptr->next;
		while (ptr != head) {
			if (ptr->data == process) {
				prev->next = ptr->next;
				delete ptr;
				ptr = nullptr;
				return;
			}
			else {
				prev = ptr;
				ptr = ptr->next;
			}

		}
	}
	void removeFromFirst() {
		if (head == nullptr) {
			return;
		}
		if (head->next == head) {
			delete head;
			head = nullptr;
			return;
		}
		Node<T>* ptr = head;
		head = head->next;
		delete ptr;
		ptr = nullptr;
		pointEndToStart();

	}
	void removeFromEnd() {
		if (head == nullptr) {
			return;
		}
		if (head->next == head) {
			delete head;
			head = nullptr;
			return;
		}
		Node<T>* prev = head;
		Node<T>* ptr = head->next;

		while (ptr->next != head) {
			prev = ptr;
			ptr = ptr->next;

		}
		prev->next = head;
		delete ptr;
		ptr = nullptr;

	}
	void pointEndToStart() {
		if (head == nullptr) return;
		Node<T>* prev = head;
		Node<T>* ptr = head->next;
		while (ptr != head) {
			prev = ptr;
			ptr = ptr->next;
		}
		prev->next = head;
		return;
	}
	void print() {
		if (head == nullptr) {
			cout << "The list is empty" << endl;
			return;
		}
		Node<T>* ptr = head;
		do {
			cout << ptr->data << " ";
			ptr = ptr->next;
		} while (ptr != head);
		cout << endl;

	}
	Node<T>* gethead() {
		return head;
	}
	T getAtIndex(int index) {
		if (head == nullptr) {
			throw "The list is empty";
		}
		Node<T>* ptr = head;
		int count = 0;
		do {
			if (count == index) {
				return ptr->data;
			}
			count++;
			ptr = ptr->next;
		} while (ptr != head);

		cout << "Index out of bounds";
		return T();
	}
};