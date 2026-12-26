Market Data Publisher
Module: 01-market-data

Objective: Implement a deterministic quote publisher with subscribers and lambda callbacks.

Relevant concepts: std::function, lambda captures, std::map, vector snapshot, callback lifetime.

Implementation phases
Phase 1 — Domain model
Create Quote {symbol, bid, ask, sequence}. Document bid <= ask and positive prices. Publish a supplied quote; no randomness yet.

Phase 2 — Subscriptions
Implement subscribe(std::function<void(const Quote&)>) returning an unique subscriber ID and publish(Quote). Support multiple lambda subscribers.

Phase 3 — Lifecycle
Implement unsubscribe(id), duplicate subscribers, invalid empty callbacks. Decide behavior when callbacks unsubscribe during publish.

Phase 4 — Tests and integration
Write GoogleTest coverage for order of delivery, unsubscribe, and callback captures. Verify callbacks do not outlive captured objects