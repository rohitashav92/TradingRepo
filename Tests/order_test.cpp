#include <gtest/gtest.h>
#include "order.hpp"
#include "Order_repository.hpp"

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
TEST(OrderRepositoryTest, InsertAndFind)
{
    OrderRepository repo;
    Order order{101, "AAPL", Side::Buy, 150, 10};

    // Insert order and verify success
    EXPECT_TRUE(repo.insert(order));

    // Retrieve order using find()
    const Order* oldorder = repo.find(101);

    // Verify pointer is not nullptr
    ASSERT_NE(oldorder, nullptr);


    // Verify symbol, price and quantity
    EXPECT_EQ(oldorder->symbol, order.symbol);
    EXPECT_EQ(oldorder->price, order.price);
    EXPECT_EQ(oldorder->quantity, order.quantity);
}

TEST(OrderRepositoryTest, DuplicateOrderID)
{
    OrderRepository repo;
    Order order1{101, "AAPL", Side::Buy, 150, 10};
    Order order2{101, "TSLA", Side::Sell, 200, 20};

    ASSERT_TRUE(repo.insert(order1));
    EXPECT_THROW(repo.insert(order2), std::invalid_argument);

    const Order* o = repo.find(101);
    ASSERT_NE(o, nullptr);
    EXPECT_EQ(*o, order1);
}

TEST(OrderRepositoryTest, InvalidOrder)
{
    OrderRepository repo;
    Order order1{101, "AAPL", Side::Buy, 150, 0};
    EXPECT_THROW(repo.insert(order1), std::invalid_argument);
    const Order* o = repo.find(101);

    EXPECT_EQ(o, nullptr);
}

TEST(OrderRepositoryTest, FindMissingOrder)
{
    OrderRepository repo;
    Order order1{101, "AAPL", Side::Buy, 150, 10};
    ASSERT_TRUE(repo.insert(order1));
    const Order* o = repo.find(999);

    EXPECT_EQ(o, nullptr);
    const Order* new_o = repo.find(101);
    EXPECT_EQ(*new_o, order1);
}

TEST(OrderRepositoryTest, EraseFirstOrder)
{
    OrderRepository repo;
    Order order1{101, "AAPL", Side::Buy, 150, 10};
    Order order2{205, "TSLA", Side::Sell, 200, 20};
    Order order3{310, "MSFT", Side::Buy, 300, 30};
    ASSERT_TRUE(repo.insert(order1));
    ASSERT_TRUE(repo.insert(order2));
    ASSERT_TRUE(repo.insert(order3));

    repo.erase(101);

    const Order* o = repo.find(101);
    EXPECT_EQ(o, nullptr);

    const Order* new_o = repo.find(205);
    EXPECT_EQ(*new_o, order2);

    const Order* new_o2 = repo.find(310);
    EXPECT_EQ(*new_o2, order3);

}

TEST(OrderRepositoryTest, EraseMiddleOrder)
{
    OrderRepository repo;
    Order order1{101, "AAPL", Side::Buy, 150, 10};
    Order order2{205, "TSLA", Side::Sell, 200, 20};
    Order order3{310, "MSFT", Side::Buy, 300, 30};
    ASSERT_TRUE(repo.insert(order1));
    ASSERT_TRUE(repo.insert(order2));
    ASSERT_TRUE(repo.insert(order3));

    repo.erase(205);

    const Order* o = repo.find(205);
    EXPECT_EQ(o, nullptr);

    const Order* new_o = repo.find(101);
    EXPECT_EQ(*new_o, order1);

    const Order* new_o2 = repo.find(310);
    EXPECT_EQ(*new_o2, order3);

}

TEST(OrderRepositoryTest, EraseLastOrder)
{
    OrderRepository repo;
    Order order1{101, "AAPL", Side::Buy, 150, 10};
    Order order2{205, "TSLA", Side::Sell, 200, 20};
    Order order3{310, "MSFT", Side::Buy, 300, 30};
    ASSERT_TRUE(repo.insert(order1));
    ASSERT_TRUE(repo.insert(order2));
    ASSERT_TRUE(repo.insert(order3));

    repo.erase(310);

    const Order* o = repo.find(310);
    EXPECT_EQ(o, nullptr);

    const Order* new_o = repo.find(101);
    EXPECT_EQ(*new_o, order1);

    const Order* new_o2 = repo.find(205);
    EXPECT_EQ(*new_o2, order2);

}

TEST(OrderRepositoryTest, FindAfterVectorGrowth)
{
    OrderRepository repo;

    // Insert order 101
    Order order1{1, "AAPL", Side::Buy, 150, 10};
    repo.insert(order1);

    // Retrieve and verify order 101
    const Order* o = repo.find(1);
    EXPECT_EQ(*o, order1);

    // Insert another 10,000 orders
    for(uint64_t i=2;i<100002;i++)
    {
        repo.insert(Order{i, "AAPL", Side::Buy, 150, 10});
    }

    // Retrieve order 101 again using find()
    const Order* oldo = repo.find(1);
    EXPECT_EQ(*oldo==order1, true); //discuss in class
}
