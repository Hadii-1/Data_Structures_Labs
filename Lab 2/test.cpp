#include "pch.h"
#include "D:/Semester 4/Data Structures/Lab 02/Lab_02/Task1.h"
#include <string>
#include<iostream>
using namespace std;

TEST(StringParkingLot, Ali) {
	ParkingLot<string> stringLot(2, 2);
	stringLot.ParkSlot(0, 0, "Ali");
	EXPECT_FALSE(stringLot.isAvailable(0, 0));
}

TEST(StringParkingLot, Sara) {
	ParkingLot<string> stringLot(2, 2);
	stringLot.ParkSlot(0, 1, "Sara");
	stringLot.RemoveVehicle(0, 1);
	EXPECT_TRUE(stringLot.isAvailable(0, 1));
}

TEST(IntParkingLot, test3) {
	ParkingLot<int> intLot(2, 2);
	intLot.ParkSlot(1, 0, 101);
	EXPECT_FALSE(intLot.isAvailable(1, 0));
}

TEST(BoolParkingLot, Check) {
	ParkingLot<bool> boolLot(2, 2);
	boolLot.ParkSlot(0, 0, true);
	boolLot.ParkSlot(0, 1, false);

	EXPECT_FALSE(boolLot.isAvailable(0, 0));
	EXPECT_TRUE(boolLot.isAvailable(0, 1));
}
