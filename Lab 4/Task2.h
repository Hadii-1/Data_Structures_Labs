#pragma once
#include<iostream>
using namespace std;
struct EmployeeRecord {
	int employeeID;
	std::string name;
	float salary;
};
class EmployeeManagement {
	EmployeeRecord* arr;
	int Size;



public:
	EmployeeManagement( EmployeeRecord * ptr, int size) {
		this->Size = size;
		this->arr = ptr;
	

		

	}
	void bubbleSort(int employeeIDs[], int performaceScores[]) {
		for (int i = 0; i < Size; i++) {
			for (int j = 0; j < Size - i - 1; j++) {
				if (performaceScores[j] > performaceScores[j + 1]) {
					int temp = performaceScores[j];
					performaceScores[j] = performaceScores[j + 1];
					performaceScores[j + 1] = temp;
					// swap the employee id also parallel
					temp = employeeIDs[j];
					employeeIDs[j] = employeeIDs[j + 1];
					employeeIDs[j + 1] = temp;

				}
			}
		}
	}
	void bubbleSortEmployees() {
		for (int i = 0; i < Size; i++) {
			for (int j = 0; j < Size - i - 1; j++) {
				if (arr[j].salary > arr[j + 1].salary) {
					// swap
					EmployeeRecord temp = arr[j];
					arr[j] = arr[j + 1];
					arr[j + 1] = temp;

				}
			}
		}

	}
	int binarySearchBySalary(float targetSalary){

		return binarySearch(targetSalary, 0, Size - 1);
	}

	int binarySearch(float targetSalary, int start, int end) {

		if (start > end) {
			return -1;
		}


		int mid = (start + end) / 2;


		if (arr[mid].salary == targetSalary)
			return mid;

		// Search right half
		if (targetSalary > arr[mid].salary) {
			return binarySearch(targetSalary, mid + 1, end);
		}
		else {
			return binarySearch(targetSalary, start, mid - 1);
		}
	}

};

