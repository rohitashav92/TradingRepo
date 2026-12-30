# C++ class discussion with Omid

## 1. Why do I need to call `find()` again after the vector grows?

**Discuss [line 197 of `FindAfterVectorGrowth`](https://github.com/rohitashav92/TradingRepo/blob/1f5a91091b1a5077b8a3e76c4e9335253f9a16c1/Tests/order_test.cpp#L197).** Why does the assertion pass with `*oldo` but trigger a heap-use-after-free error with `*o`? Both pointers came from `repo.find(1)`. Can we compare [the first lookup on line 186 with the second on line 196](https://github.com/rohitashav92/TradingRepo/blob/1f5a91091b1a5077b8a3e76c4e9335253f9a16c1/Tests/order_test.cpp#L186-L197)?

Here’s the part I’d like to step through, with the pointers renamed to show when I got them.

```cpp
OrderRepository repo;
Order original{1, "AAPL", Side::Buy, 150, 10};
repo.insert(original);
const Order* before = repo.find(1);

for (uint64_t i = 2; i < 100002; ++i) {
    repo.insert(Order{i, "AAPL", Side::Buy, 150, 10});
}

const Order* after = repo.find(1);
ASSERT_NE(after, nullptr);
EXPECT_EQ(*after, original);
```

**Can we draw what happens to order 1 when the vector runs out of capacity?** I’d like to trace three things in [`OrderRepository`](../src/Order_repository.hpp).

- The address stored in `before`. When does it become unsafe to dereference?
- The index stored in `order_index[1]`. Why does it stay at zero as we append orders?
- The address returned by the second `find(1)`. How does it use the index to locate the order now?

**In-class experiment** — Watch `orderbook.size()`, `orderbook.capacity()`, and `orderbook.data()` in the debugger before and after a capacity change. Can we demonstrate reallocation with just a few inserts? What does the passing test actually prove?

The current test uses ID `1` and adds 100,000 orders. Its comments still say ID `101` and 10,000 orders.

## 2. How can I publish one order to multiple functions at the same time?

**Discuss [line 117 of `MarketDataPublisher::publish()`](https://github.com/rohitashav92/TradingRepo/blob/1f5a91091b1a5077b8a3e76c4e9335253f9a16c1/src/market_data_publisher.hpp#L117).** The [callback loop](https://github.com/rohitashav92/TradingRepo/blob/1f5a91091b1a5077b8a3e76c4e9335253f9a16c1/src/market_data_publisher.hpp#L115-L119) calls `callback(quote)` one subscriber at a time. How could I publish a single **order** and let two functions process it concurrently?

Suppose I create one order and publish it once. This is the API I’d like to discuss.

```cpp
Order order{101, "AAPL", Side::Buy, 150, 10};
auto riskSub = publisher.subscribe(checkRisk);
auto logSub  = publisher.subscribe(logOrder);
publisher.publish(order);
```

- If `checkRisk` takes 100 ms, when can `logOrder` start with our current callback loop? How could we let it start sooner?
- Can two functions safely read the same `const Order&`? Who keeps the order alive if `publish()` returns before the callbacks finish?
- Can we log the order immediately while making sure it reaches the exchange only after risk approval?

**In-class experiment** — Run the callbacks sequentially, then concurrently. Print the order ID, thread ID, and start and finish times for each callback. Can we show that their execution overlaps even if they start at different times?
