#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 04\i240696_Lab04\Task1.h"

// ===================================================
// INTEGER TESTS
// ===================================================
TEST(SmartDataProcessorIntTest, NormalCase) {
	int input[] = { 8, 3, 12, 1, 6 };
	int expected[] = { 1, 3, 6, 8, 12 };
	SmartDataProcessor<int> obj(5);
	obj.setData(input);
	obj.bubbleSort();
	int* result = obj.getData();
	for (int i = 0; i < 5; i++)
		EXPECT_EQ(result[i], expected[i]);
}
TEST(SmartDataProcessorIntTest, WithDuplicates) {
	int input[] = { 4, 2, 7, 2, 9, 4 };
	int expected[] = { 2, 2, 4, 4, 7, 9 };
	SmartDataProcessor<int> obj(6);

	obj.setData(input);
	obj.bubbleSort();
	int* result = obj.getData();
	for (int i = 0; i < 6; i++)
		EXPECT_EQ(result[i], expected[i]);
}
TEST(SmartDataProcessorIntTest, NegativeValues) {
	int input[] = { -3, 10, -1, 5, 0 };
	int expected[] = { -3, -1, 0, 5, 10 };
	SmartDataProcessor<int> obj(5);
	obj.setData(input);
	obj.bubbleSort();
	int* result = obj.getData();
	for (int i = 0; i < 5; i++)
		EXPECT_EQ(result[i], expected[i]);
}
// ===================================================
// FLOAT TESTS
// ===================================================
TEST(SmartDataProcessorFloatTest, NormalCase) {
	float input[] = { 3.2f, 1.5f, 4.8f, 2.1f, 0.9f };
	float expected[] = { 0.9f, 1.5f, 2.1f, 3.2f, 4.8f };
	SmartDataProcessor<float> obj(5);
	obj.setData(input);
	obj.bubbleSort();
	float* result = obj.getData();
	for (int i = 0; i < 5; i++)
		EXPECT_FLOAT_EQ(result[i], expected[i]);
}
// ===================================================
// DOUBLE TESTS
// ===================================================
TEST(SmartDataProcessorDoubleTest, NormalCase) {
	double input[] = { 12.3456, 9.8765, 3.1415, 7.7777 };
	double expected[] = { 3.1415, 7.7777, 9.8765, 12.3456 };

	SmartDataProcessor<double> obj(4);
	obj.setData(input);
	obj.bubbleSort();
	double* result = obj.getData();
	for (int i = 0; i < 4; i++)
		EXPECT_DOUBLE_EQ(result[i], expected[i]);
}
// ===================================================
// CHAR TESTS
// ===================================================
TEST(SmartDataProcessorCharTest, MixedCaseASCII) {
	char input[] = { 'A', 'b', 'D', 'a', 'C', 'e' };
	char expected[] = { 'A', 'C', 'D', 'a', 'b', 'e' };
	SmartDataProcessor<char> obj(6);
	obj.setData(input);
	obj.bubbleSort();
	char* result = obj.getData();
	for (int i = 0; i < 6; i++)
		EXPECT_EQ(result[i], expected[i]);
}

// ===================================================
// STRING SPECIALIZATION TESTS
// ===================================================
TEST(SmartDataProcessorStringTest, UpperCaseString) {
	std::string input = "HELLO";
	std::string expected = "EHLLO";
	SmartDataProcessor<std::string> obj(0);
	obj.setData(input);
	obj.bubbleSort();
	EXPECT_EQ(obj.getData(), expected);
}
TEST(SmartDataProcessorStringTest, LowerCaseString) {
	std::string input = "bubble";
	std::string expected = "bbbelu";

	SmartDataProcessor<std::string> obj(0);
	obj.setData(input);
	obj.bubbleSort();
	EXPECT_EQ(obj.getData(), expected);
}
TEST(SmartDataProcessorStringTest, RepeatedCharacters) {
	std::string input = "mississippi";
	std::string expected = "iiiimppssss";
	SmartDataProcessor<std::string> obj(0);
	obj.setData(input);
	obj.bubbleSort();
	EXPECT_EQ(obj.getData(), expected);
}
// ===================================================
// EDGE CASES
// ===================================================
TEST(SmartDataProcessorEdgeCase, SingleElement) {
	int input[] = { 42 };
	int expected[] = { 42 };
	SmartDataProcessor<int> obj(1);
	obj.setData(input);
	obj.bubbleSort();
	EXPECT_EQ(obj.getData()[0], expected[0]);
}