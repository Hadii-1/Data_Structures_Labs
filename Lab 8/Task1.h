#pragma once
#include<iostream>
using namespace std;

struct Task {
	string Name;
	int TaskID;
	int ExecutionTime;
	Task* next;

public:
	Task(string name = "", int id = 0, int time = 0) {
		Name = name;
		TaskID = id;
		ExecutionTime = time;
		next = nullptr;
	}
};

template<typename T>
class TaskQueue {
	Task* front;
	Task* rear;
	int counter;
	int capacity;

public:
	TaskQueue(int cap) {
		front = nullptr;
		rear = nullptr;
		counter = 0;
		capacity = cap;
	}

	bool addTask(string name, int id, int time) {
		if (counter >= capacity) {
			return false;
		}

		if (front == nullptr) {
			front = rear = new Task(name, id, time);
			counter++;
			return true;
		}
		else {
			Task* temp = new Task(name, id, time);
			rear->next = temp;
			rear = temp;
			counter++;
			return true;
		}
	}

	bool terminateTask() {
		if (isEmpty()) {
			cout << "Underflow" << endl;
			return false;
		}

		Task* toDelete = front;
		front = front->next;
		delete toDelete;
		counter--;

		if (front == nullptr) {
			rear = nullptr;
		}

		return true;
	}

	void displayTask() {
		cout << "All the Tasks in the Queue : " << endl;
		int i = 1;
		Task* node = front;

		while (node != nullptr) {
			cout << "Task " << i << endl;
			cout << node->Name << endl << node->TaskID << endl << node->ExecutionTime << endl;
			i++;
			cout << endl;
			node = node->next;
		}
	}

	string getCurrentTask() {
		if (isEmpty()) {
			return "";
		}
		return front->Name;
	}

	bool isEmpty() {
		return (front == nullptr);
	}
};