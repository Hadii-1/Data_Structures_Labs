#pragma once
#include<iostream>
#include<string>
#include<stdexcept>
using namespace std;

template<typename T>
struct Node {
	T data;
	Node<T>* next;
	Node<T>* prev;

public:
	Node() {
		next = nullptr;
		prev = nullptr;
	}
};

template<typename T>
class DoublyLinkedList {

	Node<T>* head;
	Node<T>* tail;
	int counter;
public:
	DoublyLinkedList() {
		counter = 0;
		head = nullptr;
		tail = nullptr;
	}

	void insertAtHead(T data) {
		Node<T>* temp = new Node<T>;
		temp->data = data;

		if (head == nullptr) {
			head = temp;
			tail = temp;
			counter++;
			return;
		}

		temp->next = head;
		head->prev = temp;
		head = temp;
		counter++;
	}

	void insertAtTail(T data) {
		Node<T>* temp = new Node<T>;
		temp->data = data;

		if (head == nullptr) {
			head = temp;
			tail = temp;
			counter++;
			return;
		}

		tail->next = temp;
		temp->prev = tail;
		tail = temp;
		temp->next = nullptr;
		counter++;
		return;
	}

	void removeFromStart() {
		if (head == nullptr) {
			return;
		}

		Node<T>* ptr = head;

		if (head == tail) {
			head = tail = nullptr;
		}
		else {
			head = head->next;
			head->prev = nullptr;
		}

		delete ptr;
		ptr = nullptr;
		counter--;
	}

	bool isEmpty() {
		return head == nullptr;
	}

	void removeFromEnd() {
		if (head == nullptr && tail == nullptr) {
			return;
		}

		Node<T>* ptr = tail;

		if (head == tail) {
			head = tail = nullptr;
		}
		else {
			tail = tail->prev;
			tail->next = nullptr;
		}

		delete ptr;
		ptr = nullptr;
		counter--;
	}

	void insertAfter(T existingData, T data) {
		Node<T>* traverse = head;

		while (traverse != nullptr) {

			if (traverse->data == existingData) {

				if (traverse == tail) {
					insertAtTail(data);
					return;
				}

				Node<T>* temp = new Node<T>;
				temp->data = data;

				temp->next = traverse->next;
				temp->prev = traverse;

				traverse->next->prev = temp;
				traverse->next = temp;
				counter++;

				return;
			}

			traverse = traverse->next;
		}

		cout << "The data does not exist" << endl;
	}

	void insertBefore(T existingData, T data) {
		Node<T>* traverse = head;

		while (traverse != nullptr) {

			if (traverse->data == existingData) {

				if (traverse == head) {
					insertAtHead(data);
					return;
				}

				Node<T>* temp = new Node<T>;
				temp->data = data;

				temp->next = traverse;
				temp->prev = traverse->prev;

				traverse->prev->next = temp;
				traverse->prev = temp;
				counter++;

				return;
			}

			traverse = traverse->next;
		}

		cout << "The data does not exist" << endl;
	}

	void insertAt(T data, int location) {

		if (location == 0) {
			insertAtHead(data);
			return;
		}

		Node<T>* temp = new Node<T>;
		temp->data = data;

		Node<T>* ptr = head;
		Node<T>* q = head->next;

		for (int i = 1; i < location; i++) {
			ptr = q;
			q = q->next;
		}

		ptr->next = temp;
		temp->prev = ptr;
		temp->next = q;

		if (q != nullptr)
			q->prev = temp;

		if (ptr == tail)
			tail = temp;

		counter++;
	}

	void deleteAtLocation(int location) {

		if (location == 0) {
			removeFromStart();
			return;
		}

		Node<T>* ptr = head;
		Node<T>* q = head->next;

		for (int i = 1; i < location; i++) {
			ptr = q;
			q = q->next;
		}

		Node<T>* store = q;
		q = q->next;

		ptr->next = q;

		if (q != nullptr) {
			q->prev = ptr;
		}

		delete store;
		store = nullptr;
		counter--;
	}

	void deleteAfter(T existingData) {

		Node<T>* traverse = head;

		while (traverse != nullptr) {

			if (traverse->data == existingData) {

				if (traverse->next == nullptr) {
					return;
				}

				Node<T>* ptr = traverse->next;

				if (ptr == tail) {
					tail = traverse;
					traverse->next = nullptr;
				}
				else {
					traverse->next = ptr->next;
					ptr->next->prev = traverse;
				}

				delete ptr;
				counter--;
				return;
			}

			traverse = traverse->next;
		}

		cout << "The data Does not Exist" << endl;
	}

	void deleteBefore(T existingData) {

		Node<T>* traverse = head;

		while (traverse != nullptr) {

			if (traverse->data == existingData) {

				if (traverse->prev == nullptr) {
					return;
				}

				Node<T>* ptr = traverse->prev;

				if (ptr == head) {
					removeFromStart();
				}
				else {
					traverse->prev = ptr->prev;
					ptr->prev->next = traverse;
					delete ptr;
					counter--;
				}

				return;
			}

			traverse = traverse->next;
		}
	}

	void remove(T data) {

		Node<T>* ptr = head;

		while (ptr != nullptr) {

			if (ptr->data == data) {

				if (ptr == head) {
					removeFromStart();
					return;
				}
				else if (ptr == tail) {
					removeFromEnd();
					return;
				}
				else {
					ptr->prev->next = ptr->next;
					ptr->next->prev = ptr->prev;
					delete ptr;
					ptr = nullptr;
					counter--;
					return;
				}

			}

			ptr = ptr->next;
		}

		cout << "The data does not exist" << endl;
	}

	Node<T>* gethead() {
		return head;
	}

	Node<T>* getTail() {
		return tail;
	}

	T getAtIndex(int index) {

		Node<T>* ptr = head;
		int count = 0;

		while (ptr != nullptr) {

			if (count == index) {
				return ptr->data;
			}

			ptr = ptr->next;
			count++;
		}

		throw out_of_range("Index out of range");
	}

	void display() {

		Node<T>* ptr = head;

		while (ptr != nullptr) {
			cout << ptr->data << " ";
			ptr = ptr->next;
		}

		cout << endl;
	}

	~DoublyLinkedList() {

		while (head != nullptr) {
			removeFromStart();
		}
	}
};