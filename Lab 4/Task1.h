#pragma once
#include<iostream>
#include<string>
using namespace std;

template<typename T>
class SmartDataProcessor {
	const int Size;
	T *arr;
public:
	SmartDataProcessor(int size) : Size(size){
		arr = new T[Size]{};

	}
	void setData(T* input) {
		for (int i = 0; i < Size; i++) {
			arr[i] = input[i];
		}
	}
	void bubbleSort() {
		for (int i = 0; i < Size - 1; i++) {    
			for (int j = 0; j < Size - i - 1; j++) {
				if (arr[j] > arr[j + 1]) {
					// swap 
					T temp = arr[j];
					arr[j] = arr[j+1];
					arr[j + 1] = temp;



				}
			}
		}
	}
	T* getData() {
		return this->arr;

	}
	~SmartDataProcessor() {
		delete[] arr;
		arr = nullptr;
	}
};
template<>
class SmartDataProcessor<string> {
    char* arr;
    int Size;

public:
    SmartDataProcessor(int size = 0) {
        arr = nullptr;
        Size = 0;
    }

    void setData(string str) {
        Size = str.length();
        arr = new char[Size + 1];     

        for (int i = 0; i < Size; i++) {
            arr[i] = str[i];
        }
        arr[Size] = '\0';          
    }

    void bubbleSort() {
        for (int i = 0; i < Size - 1; i++) {
            for (int j = 0; j < Size - i - 1; j++) {
                if (arr[j] > arr[j + 1]) {

                    char temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }

    char* getData() {
        return arr;
    }

    ~SmartDataProcessor() {
        delete[] arr;
        arr = nullptr;
    }
};

