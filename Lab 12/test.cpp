#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 13\i240696_A_Lab13\i240696_A_Lab13\Task1.h"






TEST(StockAVLTest, AddAndFindStock) {
	StockAVL avl;
	EXPECT_TRUE(avl.addStock(101, "Tesla", 750.5));
	EXPECT_TRUE(avl.addStock(102, "Apple", 180.2));
	Stock* s = avl.findStock(101);
	ASSERT_TRUE(s != nullptr);
	EXPECT_STREQ(s->name, "Tesla");
	EXPECT_FLOAT_EQ(s->price, 750.5);
}
TEST(StockAVLTest, RejectDuplicateStockIDs) {
	StockAVL avl;
	EXPECT_TRUE(avl.addStock(100, "Microsoft", 320.1));
	EXPECT_FALSE(avl.addStock(100, "Meta", 240.0));
	EXPECT_EQ(avl.getTotalStocks(), 1);
}
TEST(StockAVLTest, UpdateStockPrice) {
	StockAVL avl;
	avl.addStock(1, "NVIDIA", 100.0);
	EXPECT_TRUE(avl.updatePrice(1, 120.0));
	Stock* s = avl.findStock(1);
	ASSERT_TRUE(s != nullptr);
	EXPECT_FLOAT_EQ(s->price, 120.0);
}

TEST(StockAVLTest, UpdateNonExistingStock) {
	StockAVL avl;
	avl.addStock(5, "Intel", 35.0);
	EXPECT_FALSE(avl.updatePrice(10, 90.0)); // no stock with ID 10
}

TEST(StockAVLTest, AutoBalancingAfterInsert) {
	StockAVL avl;
	avl.addStock(30, "A", 10.0);

	avl.addStock(10, "B", 20.0);
	avl.addStock(20, "C", 30.0); // triggers LR rotation
	EXPECT_TRUE(avl.isBalanced());
}
TEST(StockAVLTest, DeleteAndRebalance) {
	StockAVL avl;
	avl.addStock(50, "A", 10.0);
	avl.addStock(40, "B", 15.0);
	avl.addStock(60, "C", 20.0);
	EXPECT_TRUE(avl.removeStock(40));
	EXPECT_TRUE(avl.isBalanced());
	EXPECT_EQ(avl.getTotalStocks(), 2);
}
TEST(StockAVLTest, RemoveNonExistingStock) {
	StockAVL avl;
	avl.addStock(10, "A", 100.0);
	EXPECT_FALSE(avl.removeStock(99));
	EXPECT_EQ(avl.getTotalStocks(), 1);
}
TEST(StockAVLTest, HighestLowestStock) {
	StockAVL avl;
	avl.addStock(1, "X", 50.0);
	avl.addStock(2, "Y", 100.0);
	avl.addStock(3, "Z", 75.0);
	Stock high = avl.getHighestPricedStock();
	Stock low = avl.getLowestPricedStock();
	EXPECT_STREQ(high.name, "Y");
	EXPECT_STREQ(low.name, "X");
}
TEST(StockAVLTest, StocksInPriceRange) {
	StockAVL avl;
	avl.addStock(1, "A", 10.0);
	avl.addStock(2, "B", 50.0);
	avl.addStock(3, "C", 70.0);
	avl.addStock(4, "D", 100.0);
	int count = 0;
	Stock* results = avl.getStocksInPriceRange(40.0, 80.0, count);

	EXPECT_EQ(count, 2);
	EXPECT_TRUE(results[0].price >= 40.0 && results[0].price <= 80.0);
	EXPECT_TRUE(results[1].price >= 40.0 && results[1].price <= 80.0);
	delete[] results;
}

TEST(StockAVLTest, HeightAfterInsertions) {
	StockAVL avl;
	for (int i = 1; i <= 15; ++i)
		avl.addStock(i, "S", (float)(i * 10));
	EXPECT_TRUE(avl.isBalanced());
	EXPECT_LT(avl.getHeight(), 8);
}
TEST(StockAVLTest, SequentialDeletionsBalanced) {
	StockAVL avl;
	for (int i = 1; i <= 10; ++i)
		avl.addStock(i, "P", (float)(i * 5));
	for (int i = 2; i <= 10; i += 2)
		avl.removeStock(i);
	EXPECT_TRUE(avl.isBalanced());
}
TEST(StockAVLTest, DeleteAllStocks) {
	StockAVL avl;
	avl.addStock(10, "A", 20.0);
	avl.addStock(20, "B", 30.0);
	avl.addStock(30, "C", 40.0);
	avl.removeStock(10);
	avl.removeStock(20);
	avl.removeStock(30);
	EXPECT_EQ(avl.getTotalStocks(), 0);
	EXPECT_TRUE(avl.isBalanced());
}
TEST(StockAVLTest, EmptyTreeEdgeCase) {
	StockAVL avl;
	Stock high = avl.getHighestPricedStock();
	Stock low = avl.getLowestPricedStock();
	EXPECT_EQ(high.stockID, -1);
	EXPECT_EQ(low.stockID, -1);
}