#include <gtest/gtest.h>
#include<iostream>
#include "order.hpp"


TEST(OrderTest,ValidBuyOrder )
{
    Order od{1, "AAPL", Side::Buy, 1, 1};
    EXPECT_TRUE(od.isValid());
}
TEST(OrderTest,ValidSellOrder )
{
    Order od{1, "AAPL", Side::Sell, 1, 1};
    EXPECT_TRUE(od.isValid());
}

TEST(OrderTest, ZeroOrderId)
{
    Order od{0, "AAPL", Side::Buy, 1, 1};
    EXPECT_FALSE(od.isValid());
}

TEST(OrderTest, EmptySymbol)
{
    Order od{1, "", Side::Buy, 1, 1};
    EXPECT_FALSE(od.isValid());
}

TEST(OrderTest, ZeroPrice)
{
    Order od{1, "AAPL", Side::Buy, 0, 1};
    EXPECT_FALSE(od.isValid());
}

TEST(OrderTest, NegativePrice)
{
    Order od{1, "AAPL", Side::Buy, -1, 1};
    EXPECT_FALSE(od.isValid());
}

TEST(OrderTest, ZeroQuantity)
{
    Order od{1, "AAPL", Side::Buy, 1, 0};
    EXPECT_FALSE(od.isValid());
}

TEST(OrderTest, NegativeQuantity)
{
    Order od{1, "AAPL", Side::Buy, 1, -1};
    EXPECT_FALSE(od.isValid());
}
