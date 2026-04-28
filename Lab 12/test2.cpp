#include "pch.h"
#include"D:\Semester 4\Data Structures\Lab 13\i240696_A_Lab13\i240696_A_Lab13\Task2.h"

TEST(LeaderboardAVLTest, AddAndFindPlayer) {
	LeaderboardAVL avl;
	EXPECT_TRUE(avl.addPlayer(101, "Alice", 250));
	EXPECT_TRUE(avl.addPlayer(102, "Bob", 400));
	Player* p = avl.findPlayer(102);
	ASSERT_TRUE(p != nullptr);
	EXPECT_STREQ(p->name, "Bob");
	EXPECT_EQ(p->score, 400);
}
TEST(LeaderboardAVLTest, RejectDuplicateIDs) {

	LeaderboardAVL avl;
	EXPECT_TRUE(avl.addPlayer(1, "Player1", 100));
	EXPECT_FALSE(avl.addPlayer(1, "Player2", 200));
	EXPECT_EQ(avl.getTotalPlayers(), 1);
}
TEST(LeaderboardAVLTest, BalancingAfterInserts) {
	LeaderboardAVL avl;
	avl.addPlayer(1, "A", 300);
	avl.addPlayer(2, "B", 500);
	avl.addPlayer(3, "C", 400);
	EXPECT_TRUE(avl.isBalanced());
}
TEST(LeaderboardAVLTest, UpdateScoreAffectsRank) {
	LeaderboardAVL avl;
	avl.addPlayer(1, "A", 100);
	avl.addPlayer(2, "B", 300);
	avl.addPlayer(3, "C", 200);
	int rankBefore = avl.getRank(1);
	avl.updateScore(1, 350);
	int rankAfter = avl.getRank(1);
	EXPECT_GT(rankBefore, rankAfter);
	EXPECT_TRUE(avl.isBalanced());
}

TEST(LeaderboardAVLTest, DeleteAndRebalance) {
	LeaderboardAVL avl;
	avl.addPlayer(1, "X", 100);
	avl.addPlayer(2, "Y", 200);
	avl.addPlayer(3, "Z", 300);
	EXPECT_TRUE(avl.removePlayer(2));
	EXPECT_TRUE(avl.isBalanced());
	EXPECT_EQ(avl.getTotalPlayers(), 2);
}
TEST(LeaderboardAVLTest, TopAndLowestPlayers) {
	LeaderboardAVL avl;
	avl.addPlayer(1, "A", 100);
	avl.addPlayer(2, "B", 500);
	avl.addPlayer(3, "C", 300);

	Player top = avl.getTopPlayer();
	Player low = avl.getLowestPlayer();
	EXPECT_STREQ(top.name, "B");
	EXPECT_STREQ(low.name, "A");
}
TEST(LeaderboardAVLTest, GetTopKPlayers) {
	LeaderboardAVL avl;
	avl.addPlayer(1, "A", 100);
	avl.addPlayer(2, "B", 500);
	avl.addPlayer(3, "C", 300);
	avl.addPlayer(4, "D", 400);
	int count = 0;
	Player* top = avl.getTopKPlayers(3, count);
	EXPECT_EQ(count, 3);
	EXPECT_STREQ(top[0].name, "B");
	EXPECT_STREQ(top[1].name, "D");
	EXPECT_STREQ(top[2].name, "C");
	delete[] top;
}

TEST(LeaderboardAVLTest, RankCalculation) {
	LeaderboardAVL avl;
	avl.addPlayer(1, "A", 100);
	avl.addPlayer(2, "B", 400);
	avl.addPlayer(3, "C", 300);
	EXPECT_EQ(avl.getRank(2), 1);
	EXPECT_EQ(avl.getRank(3), 2);
	EXPECT_EQ(avl.getRank(1), 3);
}

TEST(LeaderboardAVLTest, DeleteNonExisting) {
	LeaderboardAVL avl;
	avl.addPlayer(1, "A", 100);
	EXPECT_FALSE(avl.removePlayer(999));
	EXPECT_EQ(avl.getTotalPlayers(), 1);
}
TEST(LeaderboardAVLTest, LargeInsertDeleteSequence) {

	LeaderboardAVL avl;
	const int N = 50;
	for (int i = 1; i <= N; ++i)
		avl.addPlayer(i, "P", i * 10);
	for (int i = 1; i <= N; i += 3)
		avl.removePlayer(i);
	EXPECT_TRUE(avl.isBalanced());
}