#include <gtest/gtest.h>
#include "coinbase/live_quotes.hpp"
#include "coinbase/coinbase_quote_provider.hpp"
#include<iostream>
#include <limits>
#include "spread_monitor.hpp"
#include "movement_monitor.hpp"
#include <vector>
#include "market_data_publisher.hpp"
#include "random_quote_provider.hpp"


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

static void publishFiveQuotes(IQuoteProvider& provider, MarketDataPublisher<>& md)
{
    Quote last = provider.getQuote("BTC-USD");
    md.publish(last);
    for (int delivered = 1; delivered < 5; )
    {
        Quote q = provider.getQuote("BTC-USD");
        if (q != last)
        {
            md.publish(q);
            last = q;
            ++delivered;
        }
    }
}

TEST(SpreadMontiorTest, MaxSpreadTest)
{
    CoinBaseQuoteProvider coinbase;
    MarketDataPublisher md;
    SpreadMonitor sm;
    auto sub = md.subscribe([&sm](const Quote& q) { sm.onQuote(q); });
    publishFiveQuotes(coinbase, md);
    std::cout<<sm.get_max_ask()<<" "
        <<sm.get_max_bid()<<" "
        <<sm.get_max_spread()<<" "
        <<sm.get_min_spread()<<std::endl;
    EXPECT_GE(sm.get_max_spread()-sm.get_min_spread(), 0);
}

TEST(SpreadMontiorTest, SpreadRelationTest)
{
    CoinBaseQuoteProvider coinbase;
    MarketDataPublisher md;
    SpreadMonitor sm;
    auto sub = md.subscribe([&sm](const Quote& q) { sm.onQuote(q); });
    publishFiveQuotes(coinbase, md);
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
    MarketDataPublisher md;
    std::vector<Quote> quotes;
    auto sub = md.subscribe([&quotes](const Quote& q) { quotes.push_back(q); });
    publishFiveQuotes(coinbase, md);
    MovementMonitor mm(quotes);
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
    MarketDataPublisher md;
    SpreadMonitor sm;
    auto sub = md.subscribe([&sm](const Quote& q) { sm.onQuote(q); });
    for (const auto& q : get_fixed_quotes())
        md.publish(q);

    EXPECT_EQ(sm.get_max_bid(), 105);
    EXPECT_EQ(sm.get_max_ask(), 110);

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
    auto callbacksub1 = md.subscribe(callback1);
    auto callbacksub2 = md.subscribe(callback2);
    Quote q{1,1,1,"AAPL"};
    md.publish(q);
    EXPECT_EQ(callback1_called,1);
    EXPECT_EQ(callback2_called,1);
    
    callbacksub2.unsubscribe();
    md.publish(q);
    EXPECT_EQ(callback1_called, 2);
    EXPECT_EQ(callback2_called,1);

    EXPECT_NO_THROW(callbacksub2.unsubscribe());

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

TEST(PublisherTest, RandomQuoteIntegration)
{
    RandomQuoteProvider provider;
    MarketDataPublisher md;
    SpreadMonitor sm;
    auto sub = md.subscribe([&sm](const Quote& q) { sm.onQuote(q); });

    int64_t total = 0;
    for (int i = 1; i <= 10; ++i)
    {
        Quote q = provider.getQuote("AAPL");
        md.publish(q);
        total += q.ask - q.bid;
        EXPECT_DOUBLE_EQ(sm.get_avg_spread(), static_cast<double>(total) / i);
    }
}

TEST(SubscriberTest, SelfUnbscribeDuringPublish)
{
    MarketDataPublisher md;
    int countA=0;
    int countB=0;
    MarketDataPublisher<>::Subscription subidA = md.subscribe([&](const Quote&){
        countA++;
        subidA.unsubscribe();
    });
    auto subB = md.subscribe([&](const Quote&)
    {
        countB++;
    });
    Quote q{100, 102, 1, "AAPL"};

    md.publish(q);

    EXPECT_EQ(countA, 1);
    EXPECT_EQ(countB, 1);

    md.publish(q);

    EXPECT_EQ(countA, 1);
    EXPECT_EQ(countB, 2);

    md.publish(q);

    EXPECT_EQ(countA, 1);
    EXPECT_EQ(countB, 3);
}


TEST(SubscriberTest, EmptyCallbackTest)
{
    MarketDataPublisher md;
    EXPECT_THROW(md.subscribe(nullptr), std::invalid_argument);

}

TEST(SubscriberTest, CallbackOrderTest)
{
    MarketDataPublisher md;
    std::vector<int> executionOrder;
    auto suba = md.subscribe([&](const Quote&){
        executionOrder.push_back(1);
    });
    auto subb = md.subscribe([&](const Quote&){
        executionOrder.push_back(2);
    });
    auto subc = md.subscribe([&](const Quote&){
        executionOrder.push_back(3);
    });
    Quote q{100, 102, 1, "AAPL"};
    md.publish(q);
    EXPECT_EQ(executionOrder, (std::vector<int>{1,2,3}));
    subb.unsubscribe();
    executionOrder.clear();
    md.publish(q);
    EXPECT_EQ(executionOrder, (std::vector<int>{1,3}));

}

TEST(SubscriberTest, CallbackLifetimeTest)
{
    MarketDataPublisher md;
    int count = 0;
    Quote q{100, 102, 1, "AAPL"};
    {
        auto sub = md.subscribe([&count](const Quote&) {
            count++;
        });

        md.publish(q);
        EXPECT_EQ(count, 1);
    }

        md.publish(q);
        EXPECT_EQ(count, 1);
}