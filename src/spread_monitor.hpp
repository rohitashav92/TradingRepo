#pragma once
#include "quote.h"
#include <algorithm>
#include <cstddef>

class SpreadMonitor
{
    int64_t max_spread = 0, min_spread = 0;
    int64_t max_ask = 0, max_bid = 0;
    long double sumspread = 0;
    std::size_t count = 0;

public:
    void onQuote(const Quote& q)
    {
        const auto spread = q.ask - q.bid;
        min_spread = count == 0 ? spread : std::min(min_spread, spread);
        max_spread = std::max(max_spread, spread);
        max_bid = std::max(max_bid, q.bid);
        max_ask = std::max(max_ask, q.ask);
        sumspread += spread;
        ++count;
    }

    int64_t get_max_spread() const { return max_spread; }
    int64_t get_min_spread() const { return min_spread; }
    int64_t get_max_bid() const { return max_bid; }
    int64_t get_max_ask() const { return max_ask; }
    double get_avg_spread() const
    {
        return count ? static_cast<double>(sumspread / count) : 0.0;
    }
};
