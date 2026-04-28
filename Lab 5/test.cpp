#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 05\i240696_A_Lab05\Task1.h"
// ---------- Enrollment Tests ----------
TEST(StudentListTest, EnrollAtEnd) {
	List<int> course(5);
	course.insert(101);
	course.insert(102);
	course.insert(103);

	EXPECT_EQ(course.search(101), 0);
	EXPECT_EQ(course.search(102), 1);
	EXPECT_EQ(course.search(103), 2);
	EXPECT_EQ(course.isFull(), false);
}
TEST(StudentListTest, EnrollAtSpecificPosition) {
	List<int> course(5);
	course.insert(101);
	course.insert(103);
	course.insertAt(102, 1); // insert at position 1
	EXPECT_EQ(course.search(102), 1);
	EXPECT_EQ(course.search(103), 2); // shifted right
}
TEST(StudentListTest, EnrollAfterStudent) {
	List<int> course(5);
	course.insert(101);
	course.insert(102);
	course.insert(104);
	course.insertAfter(103, 102);
	EXPECT_EQ(course.search(103), 2);
}
TEST(StudentListTest, EnrollBeforeStudent) {
	List<int> course(5);
	course.insert(101);
	course.insert(103);
	course.insert(104);
	course.insertBefore(102, 103);
	EXPECT_EQ(course.search(102), 1);
}
// ---------- Drop Tests ----------
TEST(StudentListTest, DropStudent) {
	List<int> course(5);
	course.insert(101);
	course.insert(102);
	course.insert(103);
	course.remove(102);

	EXPECT_EQ(course.search(102), -1);
	EXPECT_EQ(course.search(103), 1); // shifted left
}
TEST(StudentListTest, DropBeforeStudent) {
	List<int> course(5);
	course.insert(201);
	course.insert(202);
	course.insert(203);
	course.insert(204);
	course.removeBefore(203);
	EXPECT_EQ(course.search(202), -1);
	EXPECT_EQ(course.search(203), 1); // shifted left
}
TEST(StudentListTest, DropAfterStudent) {
	List<int> course(5);
	course.insert(301);
	course.insert(302);
	course.insert(303);
	course.insert(304);
	course.insert(305);
	course.removeAfter(303);
	EXPECT_EQ(course.search(304), -1);
	EXPECT_EQ(course.search(305), 3);
}
// ---------- Utility Tests ----------
TEST(StudentListTest, CheckEmptyAndFull) {
	List<int> course(3);
	EXPECT_TRUE(course.isEmpty());
	course.insert(401);
	course.insert(402);
	course.insert(403);
	EXPECT_TRUE(course.isFull());
}

TEST(StudentListTest, SearchStudentNotFound) {
	List<int> course(5);
	course.insert(501);
	EXPECT_EQ(course.search(999), -1);
}
TEST(StudentListTest, ReverseRegistrationOrder) {
	List<int> course(5);
	course.insert(601);
	course.insert(602);
	course.insert(603);
	course.reverse();
	EXPECT_EQ(course.search(603), 0);
	EXPECT_EQ(course.search(601), 2);
}