#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 08\i240696_A_Lab08\Task1.h"


TEST(TaskQueueTest, AddSingleTask) {
	TaskQueue<int> queue(5);
	EXPECT_TRUE(queue.addTask("TaskA", 1, 10));
	EXPECT_EQ(queue.getCurrentTask(), "TaskA");
}

TEST(TaskQueueTest, AddMultipleTasksFIFO) {
	TaskQueue<int> queue(5);
	queue.addTask("TaskA", 1, 10);
	queue.addTask("TaskB", 2, 20);
	queue.addTask("TaskC", 3, 30);
	EXPECT_EQ(queue.getCurrentTask(), "TaskA");
}
TEST(TaskQueueTest, TerminateTask) {
	TaskQueue<int> queue(5);
	queue.addTask("TaskA", 1, 10);
	queue.addTask("TaskB", 2, 20);
	EXPECT_EQ(queue.getCurrentTask(), "TaskA");
	EXPECT_TRUE(queue.terminateTask());
	EXPECT_EQ(queue.getCurrentTask(), "TaskB");
}
TEST(TaskQueueTest, TerminateFromEmptyQueue) {
	TaskQueue<int> queue(5);
	EXPECT_FALSE(queue.terminateTask());
}
TEST(TaskQueueTest, QueueOverflow) {
	TaskQueue<int> queue(2);
	EXPECT_TRUE(queue.addTask("TaskA", 1, 10));
	EXPECT_TRUE(queue.addTask("TaskB", 2, 20));
	EXPECT_FALSE(queue.addTask("TaskC", 3, 30));
}
TEST(TaskQueueTest, GetCurrentTaskEmptyQueue) {
	TaskQueue<int> queue(5);
	EXPECT_EQ(queue.getCurrentTask(), "");
}
TEST(TaskQueueTest, MultipleTaskTermination) {

	TaskQueue<int> queue(5);
	queue.addTask("TaskA", 1, 10);
	queue.addTask("TaskB", 2, 20);
	queue.addTask("TaskC", 3, 30);
	EXPECT_TRUE(queue.terminateTask());
	EXPECT_EQ(queue.getCurrentTask(), "TaskB");
	EXPECT_TRUE(queue.terminateTask());
	EXPECT_EQ(queue.getCurrentTask(), "TaskC");
}
TEST(TaskQueueTest, TerminateUntilEmpty) {
	TaskQueue<int> queue(3);
	queue.addTask("TaskA", 1, 10);
	queue.addTask("TaskB", 2, 20);
	EXPECT_TRUE(queue.terminateTask());
	EXPECT_TRUE(queue.terminateTask());
	EXPECT_FALSE(queue.terminateTask());
}
TEST(TaskQueueTest, QueueRecoveryAfterTermination) {
	TaskQueue<int> queue(2);
	queue.addTask("TaskA", 1, 10);
	queue.addTask("TaskB", 2, 20);
	EXPECT_FALSE(queue.addTask("TaskC", 3, 30));
	EXPECT_TRUE(queue.terminateTask());
	EXPECT_TRUE(queue.addTask("TaskC", 3, 30));
	EXPECT_EQ(queue.getCurrentTask(), "TaskB");
}
TEST(TaskQueueTest, MaintainFIFOOrder) {
	TaskQueue<int> queue(5);
	queue.addTask("TaskA", 1, 10);
	queue.addTask("TaskB", 2, 20);

	queue.addTask("TaskC", 3, 30);
	EXPECT_EQ(queue.getCurrentTask(), "TaskA");
	queue.terminateTask();
	EXPECT_EQ(queue.getCurrentTask(), "TaskB");
	queue.terminateTask();
	EXPECT_EQ(queue.getCurrentTask(), "TaskC");
}
