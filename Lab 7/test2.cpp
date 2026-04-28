#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 07\i240696_A_Lab07\T2.h"

TEST(SchedulerTest, InitiallyEmpty) {
	Scheduler<int> sched;
	EXPECT_TRUE(sched.isEmpty());
	EXPECT_EQ(sched.gethead(), nullptr);
}
TEST(SchedulerTest, InsertAtHeadSingleNode) {
	Scheduler<int> sched;
	sched.insertAtHead(10);
	EXPECT_FALSE(sched.isEmpty());
	EXPECT_EQ(sched.getAtIndex(0), 10);
	EXPECT_EQ(sched.gethead()->next, sched.gethead());
}
TEST(SchedulerTest, InsertAtTailMultiple) {
	Scheduler<int> sched;
	sched.insertAtTail(1);
	sched.insertAtTail(2);
	sched.insertAtTail(3);
	EXPECT_EQ(sched.getAtIndex(0), 1);

	EXPECT_EQ(sched.getAtIndex(1), 2);
	EXPECT_EQ(sched.getAtIndex(2), 3);
	Node<int>* head = sched.gethead();
	Node<int>* temp = head;
	while (temp->next != head)
		temp = temp->next;
	EXPECT_EQ(temp->next, head);
}
TEST(SchedulerTest, InsertAtSpecificPosition) {
	Scheduler<int> sched;
	sched.insertAtTail(1);
	sched.insertAtTail(3);
	sched.insertAt(2, 1);
	EXPECT_EQ(sched.getAtIndex(0), 1);
	EXPECT_EQ(sched.getAtIndex(1), 2);
	EXPECT_EQ(sched.getAtIndex(2), 3);
}
TEST(SchedulerTest, RemoveSpecificProcess) {
	Scheduler<int> sched;
	sched.insertAtTail(1);
	sched.insertAtTail(2);
	sched.insertAtTail(3);
	sched.remove(2);
	EXPECT_EQ(sched.getAtIndex(0), 1);
	EXPECT_EQ(sched.getAtIndex(1), 3);
	// Circular check
	Node<int>* head = sched.gethead();
	Node<int>* temp = head;
	while (temp->next != head)
		temp = temp->next;
	EXPECT_EQ(temp->next, head);
}
TEST(SchedulerTest, RemoveFromFirst) {
	Scheduler<int> sched;

	sched.insertAtTail(10);
	sched.insertAtTail(20);
	sched.removeFromFirst();
	EXPECT_EQ(sched.getAtIndex(0), 20);
	EXPECT_EQ(sched.gethead()->next, sched.gethead());
}
TEST(SchedulerTest, DeleteFromEnd) {
	Scheduler<int> sched;
	sched.insertAtTail(5);
	sched.insertAtTail(10);
	sched.insertAtTail(15);
	sched.removeFromEnd();
	EXPECT_EQ(sched.getAtIndex(0), 5);
	EXPECT_EQ(sched.getAtIndex(1), 10);
	Node<int>* head = sched.gethead();
	Node<int>* temp = head;
	while (temp->next != head)
		temp = temp->next;
	EXPECT_EQ(temp->data, 10);
	EXPECT_EQ(temp->next, head);
}
TEST(SchedulerTest, RemoveOnlyNode) {
	Scheduler<int> sched;
	sched.insertAtHead(99);
	sched.remove(99);
	EXPECT_TRUE(sched.isEmpty());
	EXPECT_EQ(sched.gethead(), nullptr);
}
TEST(SchedulerTest, WorksWithStringType) {
	Scheduler<std::string> sched;
	sched.insertAtTail("P1");
	sched.insertAtTail("P2");

	EXPECT_EQ(sched.getAtIndex(0), "P1");
	EXPECT_EQ(sched.getAtIndex(1), "P2");
	sched.remove("P1");
	EXPECT_EQ(sched.getAtIndex(0), "P2");
}