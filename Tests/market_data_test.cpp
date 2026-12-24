#include <gtest/gtest.h>
#include "live_quotes.hpp"
#include<iostream>
#include "quote_collector.hpp"
#include "spread_monitor.hpp"
#include "movement_monitor.hpp"


TEST(LiveQuotesTest, ReceivesBitcoinQuote)
{


    for(int i =0; i<10; i++)
    {
            Quote q = getQuote("BTC-USD");
            std::cout << q.symbol << " "
                        << q.bid << " "
                        << q.ask << " "
                        << q.sequence << std::endl;
            EXPECT_GT(q.bid, 0);
            EXPECT_GT(q.ask, 0);
            EXPECT_LE(q.bid, q.ask);
}
            
    }


TEST(LiveQuotesTest, ReceivesNewBitcoinQuote)
{

    int count=0;
    Quote lastq = getQuote("BTC-USD");
    while(count<10)
    {
            Quote q = getQuote("BTC-USD");
            if (q!=lastq)           
            {
                std::cout << q.bid << " " << q.ask << std::endl;
                lastq = q;
                count++;
            }
}
            
}

TEST(SpreadMontiorTest, MaxSpreadTest)
{
    QuoteCollector collector("BTC-USD", 5);
    SpreadMonitor sm(collector.get_quotes());
    std::cout<<sm.get_max_ask()<<" "
        <<sm.get_max_bid()<<" "
        <<sm.get_max_spread()<<" "
        <<sm.get_min_spread()<<std::endl;
    EXPECT_GE(sm.get_max_spread()-sm.get_min_spread(), 0);
}

TEST(SpreadMontiorTest, SpreadRelationTest)
{
    QuoteCollector collector("BTC-USD", 5);
    SpreadMonitor sm(collector.get_quotes());
    std::cout<<sm.get_max_ask()<<" "
        <<sm.get_max_bid()<<" "
        <<sm.get_max_spread()<<" "
        <<sm.get_min_spread()<<" "
        <<sm.get_avg_spread()<<std::endl;
    EXPECT_GE(sm.get_avg_spread()-sm.get_min_spread(), 0);
    EXPECT_GE(sm.get_max_spread()-sm.get_avg_spread(), 0);

}

TEST(BidMovementTest, FiveQuotesGiveFourBidComparisons)
{
    QuoteCollector collector("BTC-USD", 5);
    MovementMonitor mm(collector.get_quotes());
    int total = mm.get_bid_increases() + mm.get_bid_decreases() + mm.get_bid_unchanged();

    EXPECT_EQ(total, 4);
}
