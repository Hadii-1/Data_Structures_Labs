#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 04\i240696_Lab04\Task2.h"

TEST(EmployeeSortTest, SortBySalary) {
	EmployeeRecord* employees = new EmployeeRecord[5];
	employees[0] = { 101, "Alice", 50000 };

	employees[1] = { 102, "Bob", 75000 };
	employees[2] = { 103, "Charlie", 60000 };
	employees[3] = { 104, "Diana", 40000 };
	employees[4] = { 105, "Eve", 70000 };

	EmployeeRecord* expected = new EmployeeRecord[5];
	expected[0] = { 104, "Diana", 40000 };
	expected[1] = { 101, "Alice", 50000 };
	expected[2] = { 103, "Charlie", 60000 };
	expected[3] = { 105, "Eve", 70000 };
	expected[4] = { 102, "Bob", 75000 };
	EmployeeManagement obj(employees, 5);
	obj.bubbleSortEmployees();
	for (int i = 0; i < 5; i++) {
		EXPECT_EQ(employees[i].employeeID, expected[i].employeeID);
		EXPECT_EQ(employees[i].name, expected[i].name);
		EXPECT_FLOAT_EQ(employees[i].salary, expected[i].salary);
	}
}
TEST(SortingTest, BubbleSortTest) {
	int employeeIDs[] = { 101, 102, 103, 104, 105 };
	int performanceScores[] = { 85, 92, 78, 90, 88 };
	int expectedEmployeeIDs[] = { 103, 101, 105, 104, 102 };
	int expectedScores[] = { 78, 85, 88, 90, 92 };
	EmployeeRecord* employees = new EmployeeRecord[5];
	employees[0] = { 101, "Alice", 50000 };
	employees[1] = { 102, "Bob", 75000 };
	employees[2] = { 103, "Charlie", 60000 };
	employees[3] = { 104, "Diana", 40000 };
	employees[4] = { 105, "Eve", 70000 };
	EmployeeManagement obj(employees, 5);
	obj.bubbleSort(employeeIDs, performanceScores);
	for (int i = 0; i < 5; i++) {
		EXPECT_EQ(employeeIDs[i], expectedEmployeeIDs[i]);
		EXPECT_EQ(performanceScores[i], expectedScores[i]);
	}
}
// test for third part
TEST(EmployeeSearchTest, SearchExistingSalaryMiddle) {

	EmployeeRecord* employees = new EmployeeRecord[5];
	employees[0] = { 101, "Alice", 50000 };
	employees[1] = { 102, "Bob", 75000 };
	employees[2] = { 103, "Charlie", 60000 };
	employees[3] = { 104, "Diana", 40000 };
	employees[4] = { 105, "Eve", 70000 };
	EmployeeManagement obj(employees, 5);
	obj.bubbleSortEmployees();
	int index = obj.binarySearchBySalary(60000);
	EXPECT_NE(index, -1);
	EXPECT_FLOAT_EQ(employees[index].salary, 60000);
	EXPECT_EQ(employees[index].name, "Charlie");
}
TEST(EmployeeSearchTest, SearchExistingSalaryFirst) {
	EmployeeRecord* employees = new EmployeeRecord[5];
	employees[0] = { 101, "Alice", 50000 };
	employees[1] = { 102, "Bob", 75000 };
	employees[2] = { 103, "Charlie", 60000 };
	employees[3] = { 104, "Diana", 40000 };
	employees[4] = { 105, "Eve", 70000 };
	EmployeeManagement obj(employees, 5);
	obj.bubbleSortEmployees();
	int index = obj.binarySearchBySalary(40000);
	EXPECT_NE(index, -1);
	EXPECT_EQ(employees[index].employeeID, 104);
}
TEST(EmployeeSearchTest, SearchNonExistingSalary) {
	EmployeeRecord* employees = new EmployeeRecord[5];
	employees[0] = { 101, "Alice", 50000 };
	employees[1] = { 102, "Bob", 75000 };
	employees[2] = { 103, "Charlie", 60000 };
	employees[3] = { 104, "Diana", 40000 };
	employees[4] = { 105, "Eve", 70000 };
	EmployeeManagement obj(employees, 5);

	obj.bubbleSortEmployees();
	int index = obj.binarySearchBySalary(55000);
	EXPECT_EQ(index, -1);
}