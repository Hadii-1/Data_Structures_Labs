#include "pch.h"
#include "D:\Semester 4\Data Structures\Lab 10\i240696_A_Lab10\Task2.h"


TEST(LibraryBSTTest, InsertAndSearchBasic) {
	LibraryBST lib;
	EXPECT_TRUE(lib.insert(205, "Data Structures", 500, "10:15"));
	EXPECT_TRUE(lib.insert(210, "Operating Systems", 650, "10:20"));
	EXPECT_TRUE(lib.insert(201, "Discrete Math", 300, "09:30"));
	// Duplicate insert  should update borrow time
	EXPECT_FALSE(lib.insert(205, "Data Structures", 500, "10:25"));
	BookNode* found = lib.search(210);
	ASSERT_NE(found, nullptr);
	EXPECT_EQ(found->bookTitle, "Operating Systems");
	EXPECT_EQ(found->pages, 650);
	EXPECT_EQ(lib.search(999), nullptr); // nonexistent
}
TEST(LibraryBSTTest, InOrderTraversalSorted) {
	LibraryBST lib;
	lib.insert(205, "Data Structures", 500, "10:15");
	lib.insert(210, "Operating Systems", 650, "10:20");
	lib.insert(201, "Discrete Math", 300, "09:30");
	lib.getInOrder();// this function just display the ids, donot return anything

}
TEST(LibraryBSTTest, DeleteOperations) {
	LibraryBST lib;
	lib.insert(205, "Data Structures", 500, "10:15");
	lib.insert(210, "Operating Systems", 650, "10:20");
	lib.insert(201, "Discrete Math", 300, "09:30");
	// Leaf deletion
	EXPECT_TRUE(lib.deleteBook(210));
	// One-child deletion
	EXPECT_TRUE(lib.deleteBook(201));
	// Root deletion

	EXPECT_TRUE(lib.deleteBook(205));
	EXPECT_EQ(lib.search(205), nullptr);
}
TEST(LibraryBSTTest, LeastRecentlyBorrowedBook) {
	LibraryBST lib;
	lib.insert(205, "Data Structures", 500, "10:15");
	lib.insert(210, "Operating Systems", 650, "10:20");
	lib.insert(201, "Discrete Math", 300, "09:05");
	BookNode* least = lib.getLeastRecentlyBorrowed();
	ASSERT_NE(least, nullptr);
	EXPECT_EQ(least->bookID, 201);
}
TEST(LibraryBSTTest, SortByBorrowTime) {
	LibraryBST lib;
	lib.insert(205, "Data Structures", 500, "10:15");
	lib.insert(210, "Operating Systems", 650, "10:20");
	lib.insert(201, "Discrete Math", 300, "09:30");
	lib.getBooksSortedByBorrowTime(); // this function just display the ids, donot return anything
}
TEST(LibraryBSTTest, HeightMeasurement) {
	LibraryBST lib;
	lib.insert(20, "A", 100, "09:00");
	lib.insert(10, "B", 200, "09:01");
	lib.insert(30, "C", 150, "09:02");
	lib.insert(5, "D", 120, "09:03");
	lib.insert(15, "E", 180, "09:04");
	EXPECT_EQ(lib.getHeight(), 3);
}
TEST(LibraryBSTTest, TotalBooksCount) {
	LibraryBST lib;
	lib.insert(1, "Book1", 100, "09:00");

	lib.insert(2, "Book2", 200, "09:10");
	lib.insert(3, "Book3", 300, "09:20");
	EXPECT_EQ(lib.getTotalBooks(), 3);
}
TEST(LibraryBSTTest, MaxPagesBook) {
	LibraryBST lib;
	lib.insert(1, "Book1", 100, "09:00");
	lib.insert(2, "Book2", 500, "09:10");
	lib.insert(3, "Book3", 300, "09:20");
	BookNode* maxBook = lib.getMaxPagesBook();
	ASSERT_NE(maxBook, nullptr);
	EXPECT_EQ(maxBook->bookID, 2);
}