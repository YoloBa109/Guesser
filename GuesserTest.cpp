/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Guesser.h"

class GuesserTest : public ::testing::Test
{
	protected:
		GuesserTest(){} //constructor runs before each test
		virtual ~GuesserTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

// Example "smoke test" (can be deleted)
TEST(GuesserTest, EqualDistance)
{
  Guesser object("Secret");
  EXPECT_EQ(object.distance("Secret"), 0);
}

TEST(GuesserTest, LongerSecret){
  Guesser object("hi");
  EXPECT_EQ(object.distance("h"), 1u);
}

TEST(GuesserTest, GuessLonger){
  Guesser object("secret");
  EXPECT_EQ(object.distance("secrets"), 1u);
}

TEST(GuesserTest, LengthDiffGreaterThanSecretLength){
  Guesser object("Secret");
  EXPECT_EQ(object.distance("Multiples"), 6u);
}

TEST(GuesserTest, SecretLengthLongerThanThirtyTwo){
  string secret = "TheRainInSpainFallsMainlyInThePlainSoDontYouComplainYouPlainJane";
  ASSERT_GT(secret.length(), 32u);
  Guesser object(secret);
  ASSERT_TRUE(object.match(secret.substr(0,32)));
}

TEST(GuesserTest, ObjectIsLocked){
  Guesser object("secret");
  object.match("secretsss");
  EXPECT_FALSE(object.match("secret"));
}

TEST(GuesserTest, CorrectGuessResetsRemaining){
  Guesser object("secret");
  EXPECT_FALSE(object.match("secrets"));
  EXPECT_FALSE(object.match("secrets"));
  EXPECT_TRUE(object.match("secret"));
  EXPECT_FALSE(object.match("secrets"));
  EXPECT_FALSE(object.match("secret"));
  EXPECT_FALSE(object.match("secret"));
}

TEST(GuesserTest, ThreeWrongGuessesLockSecret) {
    Guesser object("secret");
    EXPECT_FALSE(object.match("secrets"));
    EXPECT_FALSE(object.match("secrets"));
    EXPECT_FALSE(object.match("secrets"));
    EXPECT_FALSE(object.match("secret"));
}
