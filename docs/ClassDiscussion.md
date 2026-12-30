# Things to discuss in class

1. [Last vector test, line 197](https://github.com/rohitashav92/TradingRepo/blob/1f5a91091b1a5077b8a3e76c4e9335253f9a16c1/Tests/order_test.cpp#L197)

   The test passes now, but I still don’t understand it. I already found order 1 before adding more orders. Why can’t I use the same pointer? Why do I need to call `find(1)` again?

2. [Publishing one order to multiple functions, line 117](https://github.com/rohitashav92/TradingRepo/blob/1f5a91091b1a5077b8a3e76c4e9335253f9a16c1/src/market_data_publisher.hpp#L117)

   Right now my publisher sends a quote to one function at a time. How can I publish an order once and have two functions work on it at the same time? For example, one checks the risk and the other saves the order.
