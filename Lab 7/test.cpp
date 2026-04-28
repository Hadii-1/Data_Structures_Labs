#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 07\i240696_A_Lab07\T1.h"
TEST(DLLTest, InitiallyEmpty) {
	DoublyLinkedList<int> list;
	EXPECT_TRUE(list.isEmpty());
	EXPECT_EQ(list.gethead(), nullptr);
}
TEST(DLLTest, InsertAtHeadPrevShouldBeNull) {
	DoublyLinkedList<int> list;
	list.insertAtHead(10);
	Node<int>* head = list.gethead();
	EXPECT_EQ(head->data, 10);
	EXPECT_EQ(head->prev, nullptr); // MUST be nullptr in DLL
	EXPECT_EQ(head->next, nullptr);
}
TEST(DLLTest, InsertAtTailBidirectionalCheck) {

	DoublyLinkedList<int> list;
	list.insertAtTail(1);
	list.insertAtTail(2);
	list.insertAtTail(3);
	Node<int>* head = list.gethead();
	EXPECT_EQ(head->data, 1);
	EXPECT_EQ(head->next->data, 2);
	EXPECT_EQ(head->next->next->data, 3);
	// Backward check (proves doubly list)
	EXPECT_EQ(head->next->prev, head);
	EXPECT_EQ(head->next->next->prev->data, 2);
}
TEST(DLLTest, InsertAtMiddleCheckPrevNext) {
	DoublyLinkedList<int> list;
	list.insertAtTail(1);
	list.insertAtTail(3);
	list.insertAt(2, 1);
	Node<int>* head = list.gethead();
	EXPECT_EQ(head->next->data, 2);
	EXPECT_EQ(head->next->prev->data, 1);
	EXPECT_EQ(head->next->next->prev->data, 2);
}
TEST(DLLTest, RemoveFromEndUpdatesPrev) {
	DoublyLinkedList<int> list;
	list.insertAtTail(1);
	list.insertAtTail(2);
	list.insertAtTail(3);
	list.removeFromEnd();
	Node<int>* head = list.gethead();
	EXPECT_EQ(head->next->data, 2);
	EXPECT_EQ(head->next->next, nullptr);
}
TEST(DLLTest, RemoveFromStartHeadPrevNull) {
	DoublyLinkedList<int> list;
	list.insertAtTail(10);

	list.insertAtTail(20);
	list.removeFromStart();
	Node<int>* head = list.gethead();
	EXPECT_EQ(head->data, 20);
	EXPECT_EQ(head->prev, nullptr);
}
TEST(DLLTest, RemoveMiddleCheckLinks) {
	DoublyLinkedList<int> list;
	list.insertAtTail(1);
	list.insertAtTail(2);
	list.insertAtTail(3);
	list.remove(2);
	Node<int>* head = list.gethead();
	EXPECT_EQ(head->next->data, 3);
	EXPECT_EQ(head->next->prev, head);
}
TEST(DLLTest, BackwardTraversalWorks) {
	DoublyLinkedList<int> list;
	list.insertAtTail(1);
	list.insertAtTail(2);
	list.insertAtTail(3);
	Node<int>* head = list.gethead();
	Node<int>* tail = head;
	while (tail->next != nullptr)
		tail = tail->next;
	EXPECT_EQ(tail->data, 3);
	EXPECT_EQ(tail->prev->data, 2);
	EXPECT_EQ(tail->prev->prev->data, 1);
}
TEST(DLLTest, GetAtIndexValid) {
	DoublyLinkedList<int> list;
	list.insertAtTail(5);
	list.insertAtTail(10);
	EXPECT_EQ(list.getAtIndex(0), 5);

	EXPECT_EQ(list.getAtIndex(1), 10);
}
TEST(DLLTest, WorksWithStringType) {
	DoublyLinkedList<std::string> list;
	list.insertAtTail("A1");
	list.insertAtTail("B2");
	EXPECT_EQ(list.getAtIndex(0), "A1");
	EXPECT_EQ(list.getAtIndex(1), "B2");
	Node<std::string>* head = list.gethead();
	EXPECT_EQ(head->next->prev, head);
}

