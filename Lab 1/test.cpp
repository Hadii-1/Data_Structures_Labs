#include "pch.h"
#include "C:\Users\HADI\Desktop\i240696_Lab01\i240696_01\Task1.h"
#include "C:\Users\HADI\Desktop\i240696_Lab01\i240696_01\Task2.h"
//============= Task 1 =======================
TEST(absVal, IntegerVal) {
  EXPECT_EQ(absInt(25),25);
  EXPECT_EQ(absInt(-25), 25);
}
TEST(absVal, doubleVal){
	EXPECT_EQ(absInt(10.5), 10.5);
	EXPECT_EQ(absInt(-10.5), 10.5);
}
TEST(absVal, zero) {
	EXPECT_EQ(absInt(0), 0);
	
}
TEST(swaping, integer) {
	int a = 5;
	int b = 6;
	swapChar(a, b);
	EXPECT_EQ(a, 6);
	EXPECT_EQ(b, 5);
;

}
TEST(swaping, doubleval) {
	double a = 5.5;
	double b = 6.6;
	swapChar(a, b);
	EXPECT_EQ(a, 6.6);
	EXPECT_EQ(b, 5.5);
	

}
TEST(swaping, charval) {
	char a = 'A';
	char b = 'B';
	swapChar(a, b);
	EXPECT_EQ(a, 'B');
	EXPECT_EQ(b, 'A');


}
TEST(swaping, equalVal) {
	char a = 'A';
	char b = 'A';
	swapChar(a, b);
	EXPECT_EQ(a, 'A');
	EXPECT_EQ(b, 'A');
}
TEST(swaping, NegativeNumbers) {
	int a = -5;
	int b = -10;
	swapChar(a, b);
	EXPECT_EQ(a, -10);
	EXPECT_EQ(b, -5);
}

TEST(divideInt, integer) {
	EXPECT_EQ(divideInt(10, 2), 5);
	
}
TEST(divideInt, doubleval) {
	EXPECT_DOUBLE_EQ(divideInt(10.5, 2.5), 4.2);
}
TEST(divideInt, zerotest) {
	EXPECT_DOUBLE_EQ(divideInt(5, 0), -1);
}
TEST(divideInt, Doublezerotest) {
	EXPECT_DOUBLE_EQ(divideInt<double>(5.5, 0), -1);
}
TEST(FACTORIAL, integer) {
	EXPECT_EQ(factInt(5), 120);
	
}

TEST(FACTORIAL, zero) {
	EXPECT_EQ(factInt(0), 1);
}
TEST(FACTORIAL, Negativenum) {
	EXPECT_EQ(factInt(-5), -1);
}
TEST(FACTORIAL, doubleval) {
	EXPECT_DOUBLE_EQ(FactorialDouble(5.0), 120.0);
}
// Test with integers no intersecion 
TEST(UniqueIntersection, NoIntersection) {
	int arr1[] = {1, 2, 3};
	int arr2[] = {4, 5, 6};
	int newSize = 0;
	int* result = UniqueIntersection(arr1, 3, arr2, 3, newSize);
	EXPECT_EQ(newSize, 0);
	delete[] result;
}
// Test with integers with intersection
TEST(UniqueIntersection, WithIntersection) {
	int arr1[] = {1, 2, 3, 4};
	int arr2[] = {3, 4, 5, 6};
	int newSize = 0;
	int* result = UniqueIntersection(arr1, 4, arr2, 4, newSize);
	EXPECT_EQ(newSize, 2);
	EXPECT_EQ(result[0], 3);
	EXPECT_EQ(result[1], 4);
	delete[] result;
}
// string with common names
TEST(UniqueIntersection, StringWithCommonNames) {
	string arr1[] = {"Ali", "Hadi", "Zahid"};
	string arr2[] = {"Hadi", "David", "John"};
	int newSize = 0;
	string* result = UniqueIntersection(arr1, 3, arr2, 3, newSize);
	EXPECT_EQ(newSize, 1);
	EXPECT_EQ(result[0], "Hadi");
	delete[] result;
}
// no common names
TEST(UniqueIntersection, StringNoCommonNames) {
	string arr1[] = {"Ali", "Hadi", "Zahid"};
	string arr2[] = {"David", "Adam", "John"};
	int newSize = 0;
	string* result = UniqueIntersection(arr1, 3, arr2, 3, newSize);
	EXPECT_EQ(newSize, 0);
	delete[] result;
}
//empty arrays
TEST(UniqueIntersection, EmptyArrays) {
	int arr1[] = {0};
	int arr2[] = {0};
	int newSize = 0;
	int* result = UniqueIntersection(arr1, 1, arr2, 1, newSize);
	EXPECT_EQ(newSize, 1); 
	delete[] result;
}