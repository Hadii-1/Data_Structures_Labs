#pragma once
#include<iostream>
using namespace std;
template <class T>
T* UniqueIntersection(T* arr1, int size1, T* arr2, int size2, int& newSize) {
	int smallerSize;
	if (size1 < size2)
		smallerSize = size1;
	else
		smallerSize = size2;
	T* tempArr = new T[smallerSize]; // making till the smaller size 

	int count = 0;
	for (int i = 0; i < size1; i++) {
		for (int j = 0; j < size2; j++) {
			if (arr1[i] == arr2[j]) { // comparing

				bool alreadyPresent = false;



				for (int l = 0; l < count; l++) {

					if (tempArr[l] == arr1[i]) {

						alreadyPresent = true;
						break;
					}
				}
				if (!alreadyPresent) {

					tempArr[count] = arr1[i];
					count++;
				}
			}
		}
	}
	newSize = count;
	return tempArr;
}
