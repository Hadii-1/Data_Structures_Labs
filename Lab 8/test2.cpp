#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 08\i240696_A_Lab08\Task2.h"


TEST(CallStackTest, CallSingleFunction) {
	CallStack<int> stack(5);
	EXPECT_TRUE(stack.callFunction("main", 1, 0));
	EXPECT_EQ(stack.getCurrentFunction(), "main");
}
TEST(CallStackTest, CallMultipleFunctions) {
	CallStack<int> stack(5);
	stack.callFunction("main", 1, 0);
	stack.callFunction("funcA", 5, 2);
	stack.callFunction("funcB", 10, 1);
	stack.displayCallStack();
	EXPECT_EQ(stack.getCurrentFunction(), "funcB");
}

TEST(CallStackTest, ReturnFromFunction) {
	CallStack<int> stack(5);
	stack.callFunction("main", 1, 0);
	stack.callFunction("funcA", 2, 1);
	EXPECT_EQ(stack.getCurrentFunction(), "funcA");
	EXPECT_TRUE(stack.returnFromFunction());
	EXPECT_EQ(stack.getCurrentFunction(), "main");
}
TEST(CallStackTest, ReturnFromEmptyStack) {
	CallStack<int> stack(5);
	EXPECT_FALSE(stack.returnFromFunction());
}
TEST(CallStackTest, StackOverflow) {
	CallStack<int> stack(2);
	EXPECT_TRUE(stack.callFunction("main", 1, 0));
	EXPECT_TRUE(stack.callFunction("funcA", 2, 1));
	EXPECT_FALSE(stack.callFunction("funcB", 3, 2));
}
TEST(CallStackTest, GetCurrentFunctionEmpty) {
	CallStack<int> stack(5);
	EXPECT_EQ(stack.getCurrentFunction(), "");
}
TEST(CallStackTest, NestedFunctionCallsAndReturns) {
	CallStack<int> stack(5);
	stack.callFunction("main", 1, 0);
	stack.callFunction("funcA", 2, 2);
	stack.callFunction("funcB", 5, 1);
	EXPECT_EQ(stack.getCurrentFunction(), "funcB");
	stack.returnFromFunction();

	EXPECT_EQ(stack.getCurrentFunction(), "funcA");
	stack.callFunction("funcC", 7, 3);
	EXPECT_EQ(stack.getCurrentFunction(), "funcC");
	stack.returnFromFunction();
	EXPECT_EQ(stack.getCurrentFunction(), "funcA");
	stack.returnFromFunction();
	EXPECT_EQ(stack.getCurrentFunction(), "main");
}
TEST(CallStackTest, PushExactLimit) {
	CallStack<int> stack(3);
	EXPECT_TRUE(stack.callFunction("main", 1, 0));
	EXPECT_TRUE(stack.callFunction("A", 2, 1));
	EXPECT_TRUE(stack.callFunction("B", 3, 2));
	EXPECT_EQ(stack.getCurrentFunction(), "B");
}
TEST(CallStackTest, PopUntilEmpty) {
	CallStack<int> stack(3);
	stack.callFunction("main", 1, 0);
	stack.callFunction("funcA", 2, 1);
	EXPECT_TRUE(stack.returnFromFunction());
	EXPECT_TRUE(stack.returnFromFunction());
	EXPECT_FALSE(stack.returnFromFunction());
}
TEST(CallStackTest, CurrentFunctionAfterClearingStack) {
	CallStack<int> stack(3);
	stack.callFunction("main", 1, 0);
	stack.returnFromFunction();
	EXPECT_EQ(stack.getCurrentFunction(), "");
}
TEST(CallStackTest, OverflowRecoveryAfterPop) {
	CallStack<int> stack(2);

	stack.callFunction("main", 1, 0);
	stack.callFunction("funcA", 2, 1);
	EXPECT_FALSE(stack.callFunction("funcB", 3, 2));
	EXPECT_TRUE(stack.returnFromFunction());
	EXPECT_TRUE(stack.callFunction("funcB", 3, 2));
	EXPECT_EQ(stack.getCurrentFunction(), "funcB");
}

