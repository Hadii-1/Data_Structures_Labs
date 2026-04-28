#pragma once
#include<iostream>
using namespace std;

template <typename T>
class InventoryWallet {
    T CurrentQuantity;
    T* Removals;
    T* Additions;
    const int numOfOperations;
    int counterRemoval;
    int counterAddition;
    const int MaxSize = 10; // max size for keeping the add and remove val 
    int removeIndex;
    int addIndex;

public:
    InventoryWallet(T initialQuantity, int numOp) : numOfOperations(numOp) {
        CurrentQuantity = initialQuantity;
        Removals = new T[MaxSize];
        Additions = new T[MaxSize];
        counterRemoval = 0;
        counterAddition = 0;
        removeIndex = 0;
        addIndex = 0;
    }

    bool isRemovalAllowed() {
        return counterRemoval < numOfOperations;
    }

    bool isAdditionAllowed() {
        return counterAddition < numOfOperations;
    }

    bool RemoveItems(T value) {
        if (value <= CurrentQuantity && isRemovalAllowed()) {
            counterRemoval++;
            CurrentQuantity -= value;
            Removals[removeIndex] = value;
            removeIndex++; // moving to the next index
            return true;
        }
        else {
            return false;
        }
        
    }

    bool AddItems(T value) {
        if (isAdditionAllowed()) {
            counterAddition++;
            CurrentQuantity += value;
            Additions[addIndex] = value;
            addIndex++;
            return true;
        }
        else 
            return false;
    }

    T getQuantity() {
        return CurrentQuantity;
    }

    void Print() {
        cout << "Current Quantity : " << CurrentQuantity << endl;
    }

    ~InventoryWallet() {
        delete[] Additions;
        delete[] Removals;
        Additions = nullptr;
        Removals = nullptr;

    }
};
