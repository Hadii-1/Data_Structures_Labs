#include<iostream>
#include"Task1.h"
using namespace std;
int main() {
	// testing the list
	List<int> list;
	list.insertAtTail(1);
	list.insertAtTail(2);
	list.insertAtTail(3);
	list.insertAtTail(4);
	list.print();
	list.reverse();
	list.print();
	
	List<int> L1, L2;
	L1.insertAtTail(1);
	L1.insertAtTail(3);
	L1.insertAtTail(5);
	L2.insertAtTail(2);
	L2.insertAtTail(4);
	L2.insertAtTail(6);

	L1.sorted_merge(L2);
	L1.print();
	// merged list: 1 2 3 4 5 6
	
}