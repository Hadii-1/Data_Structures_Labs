#pragma once

#include<iostream>
using namespace std;

template<typename T>
class List {
	T* arr;
	int capacity;
	int counter;
public:
	List(int capacity) {
		this->capacity = capacity;
		this->counter = 0;
		arr = new T[capacity];
	}
	void insert(T studentID) { // insert at the end of the list
		if (counter >= capacity) {
			cout << "List Size is full " << endl;
			return;
		}
		else {
			arr[counter] = studentID;
			counter++;
		}
	}
	void insertAt(T studentID, int location) {
		if (counter < capacity) {
			T temp = arr[location];
			arr[location] = studentID;
			counter++;
			for (int i = counter - 1; i > location; i--) {

				if (i == location + 1) {
					arr[i] = temp;
				}
				else {
					arr[i] = arr[i - 1];
				}
			}

		}
		else {
			cout << "List is full" << endl;
			return;

		}
	}
	void insertAfter(T studentID, T existingStudentID) {
		int index = 0;
		bool found = false;
		for (int i = 0; i < counter; i++) {
			if (arr[i] == existingStudentID) {
				index = i;
				found = true;
				index++;
				break;

			}
		}
		if (!found) {
			cout << "The student ID does not exists." << endl;
			return;
		}
		if (counter < capacity) {
			T temp = arr[index];
			arr[index] = studentID;
			counter++;
			for (int i = counter - 1; i > index; i--) {
				if (i == index + 1) {
					arr[i] = temp;
				}
				else {
					arr[i] = arr[i - 1];
				}
			}
		}
		else {
			cout << "Capacity is Full" << endl;
			return;
		}
	}
	void insertBefore(T studentID, T existingStudentID) {
		int index = 0;
		bool found = false;
		for (int i = 0; i < counter; i++) {
			if (arr[i] == existingStudentID) {
				index = i;
				found = true;
				break;
			}
		}
		if (!found) {
			cout << "The student ID does not exists." << endl;
			return;
		}
		if (counter < capacity) {
			counter++;
			T temp = arr[index];
			arr[index] = studentID;
			for (int i = counter - 1; i > index; i--) {
				if (i == index + 1) {
					arr[i] = temp;
				}
				else {
					arr[i] = arr[i - 1];
				}
			}
		}
		else {
			cout << "Capacity is Full." << endl;
			return;
		}

	}
	void remove(T studentID) {
		int index = 0;
		bool found = false;
		for (int i = 0; i < counter; i++) {
			if (arr[i] == studentID) {
				index = i;
				found = true;
				break;

			}
		}
		if (!found) {
			cout << "The Student ID does not exists" << endl;
			return;
		}

		if (index == counter - 1) {
			arr[index] = T();
			counter--;
			return;
		}
		counter--;
		for (int i = index; i < counter; i++) {
			arr[i] = arr[i + 1];
		}

	}
	void removeBefore(T studentID) {
		int index = 0;
		bool found = false;
		for (int i = 0; i < counter; i++) {
			if (arr[i] == studentID) {
				index = i;
				found = true;
				index--;
				break;
			}

		}
		if (!found || index < 0) {
			cout << "The Student ID does not exists" << endl;
			return;
		}

		if (index == counter - 1) {
			arr[index] = T();
			counter--;
			return;
		}
		counter--;
		for (int i = index; i < counter; i++) {
			arr[i] = arr[i + 1];
		}

	}
	void removeAfter(T studentID) {
		int index = 0;
		bool found = false;
		for (int i = 0; i < counter; i++) {
			if (arr[i] == studentID) {
				index = i;
				found = true;
				index++;
				break;
			}

		}
		if (!found || index >= counter) {
			cout << "The Student ID does not exists" << endl;
			return;
		}

		if (index == counter - 1) {
			arr[index] = T();
			counter--;
			return;
		}
		counter--;
		for (int i = index; i < counter; i++) {
			arr[i] = arr[i + 1];
		}
	}
	int search(T studentID) {
		for (int i = 0; i < counter; i++) {
			if (arr[i] == studentID) {
				return i;
			}
		}
		return -1;
	}
	bool isFull() {
		return capacity == counter;
	}
	bool isEmpty() {
		return counter == 0;
	}
	void print() {
		cout << "------------- All Students -------------" << endl;
		for (int i = 0; i < counter; i++) {
			cout << arr[i] << endl;
		}
	}
	void reverse() {
		for (int i = 0; i < counter / 2; i++) {
			T temp = arr[i];
			arr[i] = arr[counter - i - 1];
			arr[counter - i - 1] = temp;
		}
	}
	int DuplicateExists(T studentID, int index) { // searching after that index
		for (int i = index + 1; i < counter; i++) {
			if (arr[i] == studentID) {
				return i;
			}
		}
		return -1;

	}
	void removeAtIndex(int index) {
		for (int i = index; i < counter; i++) {
			arr[index] = arr[index + 1];
		}
		counter--;

	}
	void removeDuplicates() {
		for (int i = 0; i < counter; i++) {
			int index = DuplicateExists(arr[i], i);
			if (index != -1) {
				// then removing that index
				remove(index);
			}
		}

	}
	T subList(int start, int end) {
		int newSize = end - start;
		T newArr = new T[newSize];
		for (int i = 0; i < newSize; i++) {
			newArr[i] = arr[start + i];
		}
		return newArr;
	}
	~List() {
		delete[] arr;
	}
};