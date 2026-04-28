#pragma once
#include<iostream>
template <typename T>
struct Node {
	T data;
	Node<T>* next;

};

template<typename T>
class List {
	Node<T>* head;
	int counter;

public:
	List() {
		head = nullptr;
		counter = 0;
	}
	void insertAtHead(T studentID) {
		Node<T>* ptr = new Node<T>;
		ptr->data = studentID;
		ptr->next = head;
		head = ptr;
		counter++;
	}
	void insertAtTail(T studentID) {
		Node<T>* temp = new Node<T>;
		temp->data = studentID;
		temp->next = nullptr;
		if (head == nullptr) {
			head = temp;
			counter++;
			return;
		}
		Node<T>* ptr = head;
		while (ptr->next != nullptr) {
			ptr = ptr->next;
		}
		ptr->next = temp;
		counter++;

	}
	int getCounter() {
		return counter;
	}
	bool insertAfter(T studentID, T existingStudentID) {

		if (head == nullptr) {
			return false;
		}

		Node<T>* ptr = head;
		while (ptr != nullptr) {
			if (ptr->data == existingStudentID) {
				Node<T>* temp = new Node<T>;
				temp->data = studentID;
				temp->next = ptr->next;
				ptr->next = temp;
				counter++;
				return true;
			}
			ptr = ptr->next;
		}
		return false;   
	}

	bool insertBefore(T studentID, T existingStudentID) {
		if (head == nullptr) {
			return false;
		}

		if (head->data == existingStudentID) {
			insertAtHead(studentID);
			return true;
		}

		Node<T>* ptr = head;
		Node<T>* ptrPrevious = nullptr;

		while (ptr != nullptr) {
			if (ptr->data == existingStudentID) {
				Node<T>* temp = new Node<T>;
				temp->data = studentID;
				temp->next = ptr;
				ptrPrevious->next = temp;
				counter++;
				return true;
			}

			ptrPrevious = ptr;
			ptr = ptr->next;
		}
		return false;   
	}

	bool remove(T studentID) {
		if (head == nullptr) {
			return false;
		}

		if (head->data == studentID) {
			Node<T>* temp = head;
			head = head->next;
			delete temp;
			counter--;
			return true;
		}

		Node<T>* ptr = head;
		Node<T>* ptrPrevious = nullptr;

		while (ptr != nullptr) {
			if (ptr->data == studentID) {
				ptrPrevious->next = ptr->next;
				delete ptr;
				counter--;
				return true;
			}

			ptrPrevious = ptr;
			ptr = ptr->next;
		}
		return false;  
	}

	bool removeBefore(T existingStudentID) {
		if (head == nullptr || head->next == nullptr) {
			return false;
		}

		if (head->next->data == existingStudentID) {
			Node<T>* temp = head;
			head = head->next;
			delete temp;
			counter--;
			return true;
		}

		Node<T>* prevOfPrev = nullptr;
		Node<T>* Previous = head;
		Node<T>* ptr = head->next;

		while (ptr != nullptr) {
			if (ptr->data == existingStudentID) {
				if (prevOfPrev != nullptr) {
					prevOfPrev->next = ptr;
					delete Previous;
					counter--;
					return true;
				}
			}

			prevOfPrev = Previous;
			Previous = ptr;
			ptr = ptr->next;
		}
		return false;  
	}

	bool removeAfter(T student) {
		if (head == nullptr)
			return false;

		Node<T>* ptr = head;

		while (ptr != nullptr && ptr->next != nullptr) {
			if (ptr->data == student) {
				Node<T>* temp = ptr->next;
				ptr->next = ptr->next->next;
				delete temp;
				counter--;
				return true;
			}
			ptr = ptr->next;
		}
		return false;   
	}

	void print() {
		if (head == nullptr) {
			return;
		}
		Node<T>* ptr = head;
		while (ptr != nullptr) {
			std::cout << ptr->data << " ";
			ptr = ptr->next;
		}
		std::cout << std::endl;

	}
	bool isEmpty() {
		return head == nullptr;
	}
	Node<T>* search(T student) {
		if (head == nullptr)
			return nullptr;

		Node<T>* current = head;
		while (current != nullptr) {
			if (current->data == student) {   
				return current;
			}
			current = current->next;
		}
		return nullptr;
	}

	Node<T>* gethead(){
		return head;
	}
	void reverse() {
		Node<T>* current = head;
		List<T> reversedList;

		while (current != nullptr) {
			reversedList.insertAtHead(current->data);
			current = current->next;
		}


		current = head;
		while (current != nullptr) {
			Node<T>* temp = current;
			current = current->next;
			delete temp;
		}


		head = reversedList.head;
		counter = reversedList.counter;

		reversedList.head = nullptr;   
		reversedList.counter = 0;
	}
	void sorted_merge(List<T>& list2) {

		Node<T>* ptr1 = head;
		Node<T>* ptr2 = list2.gethead();

		List<T> mergedList;

		while (ptr1 != nullptr && ptr2 != nullptr) {

			if (ptr1->data <= ptr2->data) {
				mergedList.insertAtTail(ptr1->data);
				ptr1 = ptr1->next;
			}
			else {
				mergedList.insertAtTail(ptr2->data);
				ptr2 = ptr2->next;
			}
		}

		while (ptr1 != nullptr) {
			mergedList.insertAtTail(ptr1->data);
			ptr1 = ptr1->next;
		}

		while (ptr2 != nullptr) {
			mergedList.insertAtTail(ptr2->data);
			ptr2 = ptr2->next;
		}

		// delete old list
		Node<T>* current = head;
		while (current != nullptr) {
			Node<T>* temp = current;
			current = current->next;
			delete temp;
		}

		// update with merged list
		head = mergedList.head;
		counter = mergedList.counter;

		mergedList.head = nullptr;
		mergedList.counter = 0;
	}

	



	~List() {
		Node<T>* current = head;
		Node<T>* prev = nullptr;
		while (current != nullptr) {
			prev = current;
			current = current->next;
			delete prev;
			prev = nullptr;
		}
	}

};