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

## Issues

### Mutable callbacks lose state between publications

`publish()` copies the subscriber map so callbacks can safely unsubscribe during delivery. Each call runs a fresh copy of each callback. Changes to a lambda’s internal counter disappear when the snapshot is destroyed.

For example, a mutable lambda that captures `count = 0` by value and prints `++count` produces `1, 1, 1` across three publications. Preserving that state would produce `1, 2, 3`.

Deferred beyond the current scope. Any future fix should preserve safe self-unsubscription.
