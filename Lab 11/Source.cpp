//#include"T1.h"
#include"Header.h"

// task 1
//int main() {
//	AVLTree t;
//
//	int arr[] = { 30, 20, 40, 10, 25, 35, 50, 5, 2, 60, 15, 45 };
//
//	for (int i = 0; i < 12; i++) {
//		t.insert(arr[i]);
//	}
//	t.display();
//
//
//	return 0;
//}

// task 2

int main() {
	AVLTree t;


	t.insert(1, 50);
	t.insert(2, 40);
	t.insert(3, 30); 

	t.insert(4, 60);
	t.insert(5, 70);  
	t.insert(6, 65);  
	t.insert(7, 20);
	t.insert(8, 25);  
	t.insert(9, 10);
	t.insert(10, 80);
	t.insert(11, 75);
	t.insert(12, 85);
	t.insert(13, 5);
	t.insert(14, 15);
	t.insert(15, 90);
	t.insert(16, 95);
	t.insert(17, 35);
	t.insert(18, 45);
	t.insert(19, 55);
	t.insert(20, 100);

	t.display();

	return 0;
}