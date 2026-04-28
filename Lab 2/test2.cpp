#include "pch.h"
#include "D:\Semester 4\Data Structures\Lab 02\Lab_02\Task2.h"


// INT TESTS

TEST(IntWallet, Create) {
    InventoryWallet<int> w(100, 5);
    EXPECT_EQ(w.getQuantity(), 100);
}

TEST(IntWallet, AddWithinLimit) {
    InventoryWallet<int> w(100, 3);
    w.AddItems(10);
    w.AddItems(20);
    EXPECT_EQ(w.getQuantity(), 130);
    EXPECT_TRUE(w.isAdditionAllowed());
}

TEST(IntWallet, AdditionLimitOut) {
    InventoryWallet<int> w(50, 2);
    w.AddItems(10);
    w.AddItems(5);
    w.AddItems(5);   // should exceed limit
    EXPECT_FALSE(w.isAdditionAllowed());
}

TEST(IntWallet, ValidRemovals) {
    InventoryWallet<int> w(100, 3);
    w.RemoveItems(20);
    w.RemoveItems(30);
    EXPECT_EQ(w.getQuantity(), 50);
    EXPECT_TRUE(w.isRemovalAllowed());
}

TEST(IntWallet, InvalidRemoval) {
    InventoryWallet<int> w(40, 3);
    w.RemoveItems(50);   
    EXPECT_EQ(w.getQuantity(), 40);   
}

TEST(IntWallet, ExceedRemoval) {
    InventoryWallet<int> w(100, 2);
    w.RemoveItems(10);
    w.RemoveItems(20);
    w.RemoveItems(5);   
    EXPECT_FALSE(w.isRemovalAllowed());
}

TEST(IntWallet, ExactQuantityRemoval) {
    InventoryWallet<int> w(60, 3);
    w.RemoveItems(60);
    EXPECT_EQ(w.getQuantity(), 0);
}


// FLOAT TESTS


TEST(FloatWallet, ValidAdditions) {
    InventoryWallet<float> w(10.5f, 3);
    w.AddItems(2.5f);
    w.AddItems(1.5f);
    EXPECT_NEAR(w.getQuantity(), 14.5f, 0.001);
}

TEST(FloatWallet, ValidRemovals) {
    InventoryWallet<float> w(20.5f, 3);
    w.RemoveItems(5.25f);
    EXPECT_NEAR(w.getQuantity(), 15.25f, 0.001);
}

TEST(FloatWallet, InvalidRemoval) {
    InventoryWallet<float> w(10.0f, 3);
    w.RemoveItems(20.0f);
    EXPECT_NEAR(w.getQuantity(), 10.0f, 0.001);
}

TEST(FloatWallet, Mixed) {
    InventoryWallet<float> w(10.0f, 5);
    w.AddItems(5.0f);
    w.RemoveItems(3.0f);
    w.AddItems(2.0f);
    EXPECT_NEAR(w.getQuantity(), 14.0f, 0.001);
}


// DOUBLE TESTS


TEST(DoubleWallet, CreateAndAdd) {
    InventoryWallet<double> w(100.25, 3);
    w.AddItems(20.75);
    EXPECT_NEAR(w.getQuantity(), 121.0, 0.001);
}

TEST(DoubleWallet, RemoveExact) {
    InventoryWallet<double> w(50.5, 3);
    w.RemoveItems(50.5);
    EXPECT_NEAR(w.getQuantity(), 0.0, 0.001);
}

TEST(DoubleWallet, ExceedDouble) {
    InventoryWallet<double> w(100.0, 2);
    w.AddItems(10.0);
    w.AddItems(10.0);
    w.AddItems(10.0);
    EXPECT_FALSE(w.isAdditionAllowed());
}

TEST(DoubleWallet, MixedOperations) {
    InventoryWallet<double> w(100.0, 5);
    w.RemoveItems(20.0);
    w.AddItems(10.5);
    w.RemoveItems(30.5);
    EXPECT_NEAR(w.getQuantity(), 60.0, 0.001);
}
