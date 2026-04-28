#include "pch.h"
#include "D:\Semester 4\Data Structures\Lab 03\i240696_A_Lab3\Task1.h"
#include"D:\Semester 4\Data Structures\Lab 03\i240696_A_Lab3\Task2.h"

// Test case for rotate90()
TEST(WeatherMatrixTest, Rotate90) {
	WeatherMatrix<int> wm(2, 3);
	wm.setValue(0, 0, 10);
	wm.setValue(0, 1, 20);
	wm.setValue(0, 2, 30);
	wm.setValue(1, 0, 40);
	wm.setValue(1, 1, 50);
	wm.setValue(1, 2, 60);
	wm.rotate90();
	EXPECT_EQ(wm.getValue(0, 0), 40);
	EXPECT_EQ(wm.getValue(0, 1), 10);
	EXPECT_EQ(wm.getValue(1, 0), 50);
	EXPECT_EQ(wm.getValue(1, 1), 20);
	EXPECT_EQ(wm.getValue(2, 0), 60);
	EXPECT_EQ(wm.getValue(2, 1), 30);
}
TEST(WeatherMatrixTest, AddConstant) {
	WeatherMatrix<int> wm(2, 2);
	wm.setValue(0, 0, 5);
	wm.setValue(0, 1, 10);
	wm.setValue(1, 0, 15);

	wm.setValue(1, 1, 20);
	wm.addConstant(5);
	EXPECT_EQ(wm.getValue(0, 0), 10);
	EXPECT_EQ(wm.getValue(0, 1), 15);
	EXPECT_EQ(wm.getValue(1, 0), 20);
	EXPECT_EQ(wm.getValue(1, 1), 25);
}
// Test case for scale()
TEST(WeatherMatrixTest, Scale) {
	WeatherMatrix<int> wm(2, 2);
	wm.setValue(0, 0, 1);
	wm.setValue(0, 1, 2);
	wm.setValue(1, 0, 3);
	wm.setValue(1, 1, 4);
	wm.scale(10);
	EXPECT_EQ(wm.getValue(0, 0), 10);
	EXPECT_EQ(wm.getValue(0, 1), 20);
	EXPECT_EQ(wm.getValue(1, 0), 30);
	EXPECT_EQ(wm.getValue(1, 1), 40);
}
// Test case for dayMax()
TEST(WeatherMatrixTest, DayMax) {
	WeatherMatrix<int> wm(3, 2);
	wm.setValue(0, 0, 25);
	wm.setValue(1, 0, 30);
	wm.setValue(2, 0, 28);
	wm.setValue(0, 1, 22);
	wm.setValue(1, 1, 35);
	wm.setValue(2, 1, 31);
	auto result = wm.dayMax(1); // Day 1 (second column)
	EXPECT_EQ(result.first, 35); // Max temp
	EXPECT_EQ(result.second, 1); // City index
}
// Template reusability check (float matrix)
TEST(WeatherMatrixTest, TemplateFloatMatrix) {
	WeatherMatrix<float> wm(2, 2);

	wm.setValue(0, 0, 1.5f);
	wm.setValue(0, 1, 2.5f);
	wm.setValue(1, 0, 3.5f);
	wm.setValue(1, 1, 4.5f);
	wm.addConstant(0.5f);
	EXPECT_FLOAT_EQ(wm.getValue(0, 0), 2.0f);
	EXPECT_FLOAT_EQ(wm.getValue(0, 1), 3.0f);
	EXPECT_FLOAT_EQ(wm.getValue(1, 0), 4.0f);
	EXPECT_FLOAT_EQ(wm.getValue(1, 1), 5.0f);
}

// ================= task 2 ================
//// ---------- Allocation & Initialization ----------
//TEST(VitalsAnalyticsTest_Int, HandlesAllocationAndSetGet) {
//	VitalsAnalytics<int> vitals(2, 2, 2); // days=2, wards=2, patients=2
//	vitals.setReading(0, 0, 0, 75);
//	vitals.setReading(0, 0, 1, 80);
//	EXPECT_EQ(vitals.getReading(0, 0, 0), 75);
//	EXPECT_EQ(vitals.getReading(0, 0, 1), 80);
//}
//TEST(VitalsAnalyticsTest_Double, HandlesAllocationAndSetGet) {
//	VitalsAnalytics<double> vitals(1, 2, 2); // days=1, wards=2, patients=2
//	vitals.setReading(0, 1, 0, 98.6);
//	vitals.setReading(0, 1, 1, 99.1);
//	EXPECT_NEAR(vitals.getReading(0, 1, 0), 98.6, 1e-6);
//	EXPECT_NEAR(vitals.getReading(0, 1, 1), 99.1, 1e-6);
//
//}
//
//// ---------- Patient Trend ----------
//TEST(VitalsAnalyticsTest_Int, PatientTrendWorks) {
//	VitalsAnalytics<int> vitals(3, 1, 1); // days=3, wards=1, patients=1
//	vitals.setReading(0, 0, 0, 70);
//	vitals.setReading(1, 0, 0, 75);
//	vitals.setReading(2, 0, 0, 80);
//	int* trend = vitals.patientTrend(0);
//	EXPECT_EQ(trend[0], 70);
//	EXPECT_EQ(trend[1], 75);
//	EXPECT_EQ(trend[2], 80);
//	delete[] trend;
//}
//TEST(VitalsAnalyticsTest_Double, PatientTrendWorks) {
//	VitalsAnalytics<double> vitals(2, 1, 1); // days=2, wards=1, patients=1
//	vitals.setReading(0, 0, 0, 98.4);
//	vitals.setReading(1, 0, 0, 99.2);
//	double* trend = vitals.patientTrend(0);
//	EXPECT_NEAR(trend[0], 98.4, 1e-6);
//	EXPECT_NEAR(trend[1], 99.2, 1e-6);
//	delete[] trend;
//}
//
//// ---------- Ward Peak Day ----------
//TEST(VitalsAnalyticsTest_Int, WardPeakDayCorrect) {
//	VitalsAnalytics<int> vitals(2, 1, 2); // days=2, wards=1, patients=2
//	// Day 0 total = 40 + 60 = 100
//	vitals.setReading(0, 0, 0, 40);
//	vitals.setReading(0, 0, 1, 60);
//	// Day 1 total = 70 + 80 = 150
//	vitals.setReading(1, 0, 0, 70);
//
//	vitals.setReading(1, 0, 1, 80);
//	EXPECT_EQ(vitals.wardPeakDay(0), 1);
//}