#pragma once
#include<iostream>
using namespace std;

template <typename T>
class VitalsAnalytics {
	int days;
	int wards;
	int patient;
	T*** readings;  // readings[days][ wards][patient]
public:
	VitalsAnalytics(int d, int w, int p) {
		days = d;
		wards = w;
		patient = p;
		// allocating memory
		readings = new T * *[days];
		for (int i = 0; i < days; i++) {

			readings[i] = new T * [wards];

			for (int j = 0; j < wards; j++) {

				readings[i][j] = new T[patient];
			}
		}

		// intializing 
		for (int i = 0; i < days; i++) {
			for (int j = 0; j < wards; j++) {
				for (int k = 0; k < patient; k++) {
					readings[i][j][k] = T();
				}
			}
		}
	}
	void setReading(int day, int w, int p, T value) {
		readings[day][w][p] = value;
	}
	T  getReading(int d, int w, int p) {
		return readings[d][w][p];
	}
	T* patientTrend(int patientID) {
		T* newArr = new T[days]{};
		T sum;
		for (int i = 0; i < days; i++) {
			for (int j = 0; j < wards; j++) {
				sum += readings[i][j][patientID];

			}
			newArr[i] = sum / (T)wards;
			
		}
		return newArr;
	}
	int wardPeakDay(int wardID) {
		T maxSum = T();         
		int peakDay = 0; //  index        

		for (int i = 0; i < days; i++) {
			T daySum = T();    
			for (int j = 0; j < patient; j++) {
				daySum += readings[i][wardID][j];
			}
			if (i == 0 || daySum > maxSum) {
				maxSum = daySum;
				peakDay = i;
			}
		}

		return peakDay;
	}
	int comparePatients(int p1, int p2) {
		T p1Sum = T();
		T p2Sum = T();
		for (int i = 0; i < days; i++) {
			for (int j = 0; j < wards; j++) {
				p1Sum += readings[i][j][p1];
				p2Sum += readings[i][j][p2];
			}
		}
		if (p1Sum > p2Sum)
			return 1;
		else if (p2Sum > p1Sum)
			return -1;
		else
			return 0;
	}



	~VitalsAnalytics() {
		for (int i = 0; i < days; i++) {
			for (int j = 0; j < wards; j++) {
				delete[] readings[i][j];
			}
		}
		for (int i = 0; i < days; i++) {
			delete[] readings[i];
		}
		delete[] readings;
	}
};