#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 10\i240696_A_Lab10\Task1.h"

TEST(PatientBSTTest, InsertWithDuplicateCheck) {
	PatientBST bst;
	EXPECT_TRUE(bst.insertPatient(101, "Ahmed", "Flu", 3.5));
	EXPECT_TRUE(bst.insertPatient(205, "Fatima", "Diabetes", 7.2));
	EXPECT_FALSE(bst.insertPatient(101, "Ahmed", "Flu", 3.5));
}

TEST(PatientBSTTest, SearchReturnsPointer) {
	PatientBST bst;
	bst.insertPatient(101, "Ahmed", "Flu", 3.5);
	Patient* p = bst.searchPatient(101);
	ASSERT_NE(p, nullptr);
	EXPECT_EQ(p->PatientName, "Ahmed");
	EXPECT_EQ(p->Disease, "Flu");

	EXPECT_EQ(bst.searchPatient(999), nullptr);
}

TEST(PatientBSTTest, UpdateSeverity) {
	PatientBST bst;
	bst.insertPatient(101, "Ahmed", "Flu", 3.5);

	EXPECT_TRUE(bst.updateSeverity(101, 6.0));
	Patient* p = bst.searchPatient(101);
	ASSERT_NE(p, nullptr);
	EXPECT_FLOAT_EQ(p->SeverityScore, 6.0);

	EXPECT_FALSE(bst.updateSeverity(999, 5.0));
}

TEST(PatientBSTTest, DeleteLeafNode) {
	PatientBST bst;
	bst.insertPatient(50, "A", "Cold", 2);
	bst.insertPatient(30, "B", "Fever", 6);
	bst.insertPatient(70, "C", "Infection", 8);
	EXPECT_TRUE(bst.deletePatient(30));
	EXPECT_EQ(bst.searchPatient(30), nullptr);
}

TEST(PatientBSTTest, DeleteNodeWithOneChild) {
	PatientBST bst;
	bst.insertPatient(100, "X", "Asthma", 6);
	bst.insertPatient(120, "Y", "Allergy", 5);
	EXPECT_TRUE(bst.deletePatient(100));
	EXPECT_EQ(bst.searchPatient(100), nullptr);
	Patient* p = bst.searchPatient(120);
	ASSERT_NE(p, nullptr);
	EXPECT_EQ(p->PatientName, "Y");
}

TEST(PatientBSTTest, DeleteNodeWithTwoChildren) {
	PatientBST bst;
	bst.insertPatient(50, "A", "Cold", 2);
	bst.insertPatient(30, "B", "Fever", 6);
	bst.insertPatient(70, "C", "Infection", 8);
	bst.insertPatient(60, "D", "Asthma", 5);
	bst.insertPatient(80, "E", "Allergy", 4);
	EXPECT_TRUE(bst.deletePatient(50)); // root with two children
	EXPECT_EQ(bst.searchPatient(50), nullptr);

}

TEST(PatientBSTTest, InorderTraversalSorted) {
	PatientBST bst;
	bst.insertPatient(50, "A", "Cold", 2);
	bst.insertPatient(30, "B", "Fever", 6);
	bst.insertPatient(70, "C", "Infection", 8);
	bst.displayInorder();
}

TEST(PatientBSTTest, PreorderTraversal) {
	PatientBST bst;
	bst.insertPatient(50, "A", "Cold", 2);
	bst.insertPatient(30, "B", "Fever", 6);
	bst.insertPatient(70, "C", "Infection", 8);
	bst.displayPreorder();
}
TEST(PatientBSTTest, PostorderTraversal) {
	PatientBST bst;
	bst.insertPatient(50, "A", "Cold", 2);
	bst.insertPatient(30, "B", "Fever", 6);
	bst.insertPatient(70, "C", "Infection", 8);
	bst.displayPostorder();
}

TEST(PatientBSTTest, FindMinAndMax) {
	PatientBST bst;
	bst.insertPatient(40, "A", "Cold", 2);
	bst.insertPatient(20, "B", "Fever", 6);
	bst.insertPatient(70, "C", "Infection", 8);
	EXPECT_EQ(bst.findMin().PatientID, 20);
	EXPECT_EQ(bst.findMax().PatientID, 70);
}

TEST(PatientBSTTest, TreeHeight) {
	PatientBST bst;
	bst.insertPatient(50, "A", "Cold", 2);
	bst.insertPatient(30, "B", "Fever", 6);
	bst.insertPatient(70, "C", "Infection", 8);

	bst.insertPatient(20, "D", "Asthma", 5);
	EXPECT_EQ(bst.getHeight(), 2);
}

TEST(PatientBSTTest, CountCriticalPatients) {
	PatientBST bst;
	bst.insertPatient(50, "A", "Cold", 2);
	bst.insertPatient(30, "B", "Fever", 6);
	bst.insertPatient(70, "C", "Infection", 8);
	bst.insertPatient(20, "D", "Asthma", 5);
	int count = bst.countCriticalPatients(5.0);
	EXPECT_EQ(count, 3); // 6, 8, 5
}

TEST(PatientBSTTest, EmptyTreeCases) {
	PatientBST bst;
	EXPECT_EQ(bst.searchPatient(100), nullptr);
	EXPECT_FALSE(bst.deletePatient(100));
	EXPECT_FALSE(bst.updateSeverity(100, 5.0));
	EXPECT_EQ(bst.getHeight(), 0);
}