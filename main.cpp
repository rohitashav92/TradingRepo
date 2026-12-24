#include<iostream>
#include "src/market_data_publisher.hpp"


// DONT NEED TO WRITE OVER HERE, WRITE IN THE TEST CASE
int main()
{
    MarketDataPublisher dp;
    const Quote* available_quote = dp.publish();
}