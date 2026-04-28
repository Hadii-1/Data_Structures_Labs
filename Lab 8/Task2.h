#pragma once
#include<iostream>
using namespace std;
struct Node {
	string Name;
	int LineNumber;
	int noPara;
	Node* next;
	public:
		Node(string name= "", int l=0, int p=0) {
			this->Name = name;
			this->LineNumber = l;
			this->noPara = p;
			next = nullptr;
		}
};

template<typename T>
class CallStack {
	Node* Top;
	
	int capacity;
	int counter;
public:
	CallStack(int cap) {
		Top = nullptr;
		 
		capacity =cap;
		counter = 0;
	}
	bool callFunction(string name , int l , int p) {
		if (counter >= capacity) {
			cout << "Maximum capacity reached" << endl;
			return false;
		}

		Node* temp = new Node( name , l  , p);
		counter++;
		if (Top == nullptr) {
			Top = temp;
			return true;
		}
		else {
			temp->next = Top;
			Top = temp;
			return true;
		}
		
	}
	bool returnFromFunction() {
		if (isEmpty()) {
			return false;
		}
		Node* temp = Top;
		Top = Top->next;
		delete temp;
		counter--;
		return true;


	}
	bool isEmpty() {
		return Top == nullptr;
	}
	void displayCallStack() {
		// from top to bottm
		Node* temp = Top;
		int i = 1;
		while (temp != nullptr) {
			cout << "Function " << i << endl;
			cout << temp->Name << endl << temp->LineNumber << endl << temp->noPara << endl;
			cout << endl;
			i++;
			temp = temp->next;
		}
	}
	string getCurrentFunction() {
		if (isEmpty()) {
			return "";
		}
		else {
			return Top->Name;
		}
	}
};