#include <gtest/gtest.h>
#include "coinbase/live_quotes.hpp"
#include "coinbase/coinbase_quote_provider.hpp"
#include<iostream>
#include "quote_collector.hpp"
#include "spread_monitor.hpp"
#include "movement_monitor.hpp"
#include <vector>
#include "market_data_publisher.hpp"


TEST(LiveQuotesTest, ReceivesBitcoinQuote)
{
    CoinBaseQuoteProvider coinbase;

    for(int i =0; i<10; i++)
    {
            Quote q = coinbase.getQuote("BTC-USD");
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
    CoinBaseQuoteProvider coinbase;
    int count=0;
    Quote lastq = coinbase.getQuote("BTC-USD");
    while(count<10)
    {
            Quote q = coinbase.getQuote("BTC-USD");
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
    CoinBaseQuoteProvider coinbase;
    QuoteCollector collector("BTC-USD", 5, &coinbase);
    SpreadMonitor sm(collector.get_quotes());
    std::cout<<sm.get_max_ask()<<" "
        <<sm.get_max_bid()<<" "
        <<sm.get_max_spread()<<" "
        <<sm.get_min_spread()<<std::endl;
    EXPECT_GE(sm.get_max_spread()-sm.get_min_spread(), 0);
}

TEST(SpreadMontiorTest, SpreadRelationTest)
{
    CoinBaseQuoteProvider coinbase;
    QuoteCollector collector("BTC-USD", 5, &coinbase);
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
    CoinBaseQuoteProvider coinbase;
    QuoteCollector collector("BTC-USD", 5, &coinbase);
    MovementMonitor mm(collector.get_quotes());
    int total = mm.get_bid_increases() + mm.get_bid_decreases() + mm.get_bid_unchanged();

    EXPECT_EQ(total, 4);
}

std::vector<Quote> get_fixed_quotes()
{
    std::vector<Quote> quotes;
    quotes.reserve(4);

    quotes.push_back(Quote{100, 102, 1, "AAPL"});
    quotes.push_back(Quote{105, 108, 2, "AAPL"});
    quotes.push_back(Quote{103, 108, 3, "AAPL"});
    quotes.push_back(Quote{103, 110, 4, "AAPL"});
    return quotes;
}

TEST(SpreadMonitorTest, FixedQuotes)
{
    SpreadMonitor sm(get_fixed_quotes());

    EXPECT_EQ(sm.get_min_spread(), 2);
    EXPECT_EQ(sm.get_max_spread(), 7);
    EXPECT_DOUBLE_EQ(sm.get_avg_spread(), 4.25);
}

TEST(MovementMonitorTest, FixedQuotes)
{
    MovementMonitor mm(get_fixed_quotes());

    EXPECT_EQ(mm.get_bid_increases(), 1);
    EXPECT_EQ(mm.get_bid_decreases(), 1);
    EXPECT_EQ(mm.get_bid_unchanged(), 1);

    EXPECT_EQ(mm.get_ask_increases(), 2);
    EXPECT_EQ(mm.get_ask_decreases(), 0);
    EXPECT_EQ(mm.get_ask_unchanged(), 1);
}

TEST(PriceTest, ConvertsExactPrices)
{
    EXPECT_EQ(parseCoinbasePrice("123.45"), 12345000);
    EXPECT_EQ(parseCoinbasePrice("0.00001"), 1);
    EXPECT_EQ(parseCoinbasePrice("5.12000000"), 512000);
    EXPECT_EQ(parseCoinbasePrice("92233720368547.75807"), INT64_MAX);
}

TEST(PriceTest, RejectsInvalidPrices)
{
    EXPECT_THROW(parseCoinbasePrice("-1"), std::runtime_error);
    EXPECT_THROW(parseCoinbasePrice("1e2"), std::runtime_error);
    EXPECT_THROW(parseCoinbasePrice("1.2.3"), std::runtime_error);
    EXPECT_THROW(parseCoinbasePrice("1.000001"), std::runtime_error);
    EXPECT_THROW(parseCoinbasePrice("92233720368547.75808"), std::out_of_range);
}


TEST(SubscriberTest, IDTest)
{
    MarketDataPublisher md;
    int callback1_called=0;
    int callback2_called = 0;

    std::function<void(const Quote&)>callback1 = [&callback1_called](const Quote&){callback1_called++;};
    std::function<void(const Quote&)>callback2 =[&callback2_called](const Quote&){callback2_called++;};
    int callback1_id = md.subscribe(callback1);
    int callback2_id = md.subscribe(callback2);
    Quote q{1,1,1,"AAPL"};
    md.publish(q);
    EXPECT_EQ(callback1_called,1);
    EXPECT_EQ(callback2_called,1);
    
    md.unsubscribe(callback2_id);
    md.publish(q);
    EXPECT_EQ(callback1_called, 2);
    EXPECT_EQ(callback2_called,1);

    EXPECT_THROW(md.unsubscribe(-1), std::invalid_argument);


    // you cannot save a lambda function in a vector but
    // not search that lambda in vector because there is no name
    // md.subscribe([](const Quote&){}); // lambda function need an id to unsubscribe
}

TEST(SubscriberTest, ManySubscribersTest )
{
    MarketDataPublisher <std::numeric_limits<int>::max()-1>md;

    std::function< void(const Quote&)>callback = [](const Quote&){};
    // for(int i=std::numeric_limits<int>::max(); i<std::numeric_limits<int>::max();i++)
    // {
    //     md.subscribe(callback);
    // }
    md.subscribe(callback);
    EXPECT_THROW(md.subscribe(callback),std::invalid_argument);

}