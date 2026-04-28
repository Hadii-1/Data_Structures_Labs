#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 09\i240696_A_Lab09\Header.h"


// Test 1: Insert a single employee
TEST(EmployeeTreeTest, InsertSingleEmployee) {
	EmployeeTree tree;
	tree.insertEmployee(101, "Ahmed", 50000, 1);
	EXPECT_EQ(tree.totalNodes(), 1);
}
// Test 2: Insert multiple employees
TEST(EmployeeTreeTest, InsertMultipleEmployees) {
	EmployeeTree tree;
	tree.insertEmployee(101, "Ahmed", 50000, 1);
	tree.insertEmployee(102, "Fatima", 75000, 2);
	tree.insertEmployee(103, "Usman", 60000, 3);
	tree.insertEmployee(104, "Hassan", 55000, 1);
	tree.insertEmployee(105, "Areeba", 48000, 2);
	EXPECT_EQ(tree.totalNodes(), 5);
}
// Test 3: Update employee salary
TEST(EmployeeTreeTest, UpdateEmployeeSalary) {
	EmployeeTree tree;
	tree.insertEmployee(101, "Ahmed", 50000, 1);
	tree.updateEmployee(101, "Ahmed", 80000, 1);
	EXPECT_EQ(tree.totalNodes(), 1);
}
// Test 4: Update non-existing employee
TEST(EmployeeTreeTest, UpdateNonExistingEmployee) {
	EmployeeTree tree;
	tree.insertEmployee(101, "Ahmed", 50000, 1);

	tree.updateEmployee(999, "Unknown", 40000, 2);
	EXPECT_EQ(tree.totalNodes(), 1);
}
// Test 5: Delete employee
TEST(EmployeeTreeTest, DeleteEmployee) {
	EmployeeTree tree;
	tree.insertEmployee(101, "Ahmed", 50000, 1);
	tree.insertEmployee(102, "Fatima", 75000, 2);
	tree.insertEmployee(103, "Usman", 60000, 3);
	tree.deleteEmployee(102);
	EXPECT_GE(tree.totalNodes(), 2);
}
// Test 6: Delete non-existing employee
TEST(EmployeeTreeTest, DeleteNonExistingEmployee) {
	EmployeeTree tree;
	tree.insertEmployee(101, "Ahmed", 50000, 1);
	tree.deleteEmployee(999);
	EXPECT_EQ(tree.totalNodes(), 1);
}

TEST(EmployeeTreeTest, CountTotalNodes) {
	EmployeeTree tree;
	tree.insertEmployee(1, "A", 40000, 1);
	tree.insertEmployee(2, "B", 42000, 2);
	tree.insertEmployee(3, "C", 43000, 3);
	tree.insertEmployee(4, "D", 45000, 4);
	tree.insertEmployee(5, "E", 47000, 5);
	EXPECT_EQ(tree.totalNodes(), 5);
}
TEST(EmployeeTreeTest, CountLeafNodes) {
	EmployeeTree tree;
	tree.insertEmployee(1, "A", 40000, 1);
	tree.insertEmployee(2, "B", 42000, 2);
	tree.insertEmployee(3, "C", 43000, 3);
	EXPECT_GE(tree.totalLeaves(), 1);
}
TEST(EmployeeTreeTest, HeightOfTree) {
	EmployeeTree tree;
	tree.insertEmployee(1, "A", 40000, 1);

	tree.insertEmployee(2, "B", 42000, 2);
	tree.insertEmployee(3, "C", 43000, 3);
	tree.insertEmployee(4, "D", 45000, 4);
	EXPECT_GE(tree.heightTree(), 1);
}
// ------------------- SALARY TESTS -------------------
TEST(EmployeeTreeTest, AverageSalary) {
	EmployeeTree tree;
	tree.insertEmployee(1, "A", 40000, 1);
	tree.insertEmployee(2, "B", 60000, 2);
	tree.insertEmployee(3, "C", 80000, 3);
	tree.averageSalary();
	EXPECT_EQ(tree.totalNodes(), 3);
}
TEST(EmployeeTreeTest, HighestPaidEmployee) {
	EmployeeTree tree;
	tree.insertEmployee(1, "A", 40000, 1);
	tree.insertEmployee(2, "B", 90000, 2);
	tree.insertEmployee(3, "C", 85000, 3);
	tree.topEmployee();
	EXPECT_GE(tree.totalNodes(), 3);
}

TEST(EmployeeTreeTest, EmptyTreeNodes) {
	EmployeeTree tree;
	EXPECT_EQ(tree.totalNodes(), 0);
}
TEST(EmployeeTreeTest, EmptyTreeHeight) {
	EmployeeTree tree;
	EXPECT_EQ(tree.heightTree(), -1);
}
TEST(EmployeeTreeTest, DeleteEmptyTree) {
	EmployeeTree tree;
	tree.deleteEmployee(10);
	EXPECT_EQ(tree.totalNodes(), 0);
}