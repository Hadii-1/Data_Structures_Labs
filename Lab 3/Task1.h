#pragma once
#include<iostream>
using namespace std;
//-------------------------
template<typename K>
struct Maxtemp {
	int second; 
	K first;
};
//----------------------------------------
template <typename T>
class WeatherMatrix {
	int Cities; // rows
	int Days; // cols 
	T** arr;
	Maxtemp<T>obj;
public:
	WeatherMatrix(int city, int day) {
		this->Cities = city;
		this->Days = day;
		// allocating memory 
		arr = new T * [Cities];
		for (int i = 0; i < Cities; i++) {
			arr[i] = new T[Days];
		}
	}
	void setValue(int i, int j, T value) {
		arr[i][j] = value;
	}
	T getValue(int i, int j) {
		return arr[i][j];
	}
	void rotate90() {
		// copy the elements here ;
		T** arr2 = new T * [Cities];
		for (int i = 0; i < Cities; i++) {
			arr2[i] = new T[Days];
		}
		for (int i = 0; i < Cities; i++) {
			for (int j = 0; j < Days; j++) {
				arr2[i][j] = arr[i][j];
			}
		}

		// deleteing just in case for the rectangle
		for (int i = 0; i < Cities; i++) {
			delete[]arr[i];
		}
		delete[]arr;
		//allocating the new memory for rectangle rotation 
		arr = new T * [Days];
		for (int i = 0; i < Days; i++) {
			arr[i] = new T[Cities];
		}
		// getting the new rows and cols
		int temp = Cities;
		Cities = Days;
		Days = temp;

		// rotating 90 degrees

		for (int i = 0; i < Cities; i++) {
			for (int j = 0; j < Days; j++) {
				arr[i][j] = arr2[Days - 1 - j][i];
			}
		}

		// delalocating the arr2
		for (int i = 0; i < Days; i++) {
			delete[]arr2[i];
		}
		delete[] arr2;


	}
	void addConstant(T value) {
		for (int i = 0; i < Cities; i++) {
			for (int j = 0; j < Days; j++) {
				arr[i][j] += value;
			}
		}
	}
	void scale(T factor) {
		for (int i = 0; i < Cities; i++) {
			for (int j = 0; j < Days; j++) {
				arr[i][j] *= factor;
			}
		}
	}
	Maxtemp<T> dayMax(int dayIndex) {
		// max temp on the given day
		
		int index = 0;
		T currentMax = arr[dayIndex][0];
		for (int j = 1; j < Days; j++) {
			if (currentMax < arr[dayIndex][j]) {
				currentMax = arr[dayIndex][j];
				index = j;
			}
		}
		obj.first = currentMax;
		obj.second = index;
		return obj;
		
	}
	void PrintHeatMap() {
		cout << "----------- Temperature Grid -----------" << endl;
		for (int i = 0; i < Cities; i++) {
			for (int j = 0; j < Days; j++) {
				cout << arr[i][j] << " ";
			}
			cout << endl;
		}
	}
	~WeatherMatrix() {
		for (int i = 0; i < Cities; i++) {
			delete[]arr[i];
		}
		delete[] arr;
	}
};
