#pragma once
#include <iostream>
using namespace std;

template <typename T>
class ParkingLot {
	T** arr;
	int row;
	int col;


public:
	ParkingLot(int row, int col) {
		this->row = row;
		this->col = col;

		arr = new T * [row];
		// making cols on each row
		for (int i = 0; i < row; i++) {
			arr[i] = new T[col];
		}
		for (int i = 0; i < row; i++) {
			for (int j = 0; j < col; j++) {
				arr[i][j] = T();
			}
		}
	}
	void ParkSlot(int row, int col, T value) {
		if (isAvailable(row, col))
			arr[row][col] = value;
		else
			cout << "Parking Slot is Taken!" << endl;
	}
	void RemoveVehicle(int row, int col) {
		if (isAvailable(row, col)) {
			cout << "Spot is already empty!" << endl;
		}
		else {
			cout << "Removing the vehicle" << endl;
			arr[row][col] = T();
		}
	}
	bool isAvailable(int row, int col) {
		return arr[row][col] == T();

	}
	void PrintParkingLot() {
		cout << "-------- Parking Lot --------" << endl;
		for (int i = 0; i < row; i++) {
			for (int j = 0; j < col; j++) {
				cout << arr[i][j] << " ";
			}
			cout << endl;
		}
	}




	~ParkingLot() {
		for (int i = 0; i < row; i++) {
			delete[] arr[i];
		}
		delete[] arr;
		arr = nullptr;
	}

};
// specialized class for bool 
template<>
class ParkingLot<bool> {
	bool** arr;
	int row;
	int col;

public:
	ParkingLot(int row, int col) {
		this->row = row;
		this->col = col;

		arr = new bool* [row];
		for (int i = 0; i < row; i++) {
			arr[i] = new bool[col];
		}
		// making it initially false;
		for (int i = 0; i < row; i++) {
			for (int j = 0; j < col; j++) {
				arr[i][j] = false;
			}
		}
	}
	bool isAvailable(int row, int col) {
		return arr[row][col] == false;

	}
	void ParkSlot(int row, int col, bool value) {
		if (isAvailable(row, col))
			arr[row][col] = value;
		else
			cout << "Parking Slot is Taken!" << endl;
	}
	void RemoveVehicle(int row, int col) {
		if (isAvailable(row, col)) {
			cout << "Spot is already empty!" << endl;
		}
		else {
			cout << "Removing the vehicle" << endl;
			arr[row][col] = false;
		}
	}

	void PrintParkingLot() {
		cout << "-------- Parking Lot --------" << endl;
		for (int i = 0; i < row; i++) {
			for (int j = 0; j < col; j++) {
				if (arr[i][j] == false)
					cout << "- ";
				else
					cout << "P ";
			}
			cout << endl;
		}
	}


	~ParkingLot() {
		for (int i = 0; i < row; i++) {
			delete[] arr[i];
		}
		delete[] arr;
	}



};
