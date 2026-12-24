#pragma once
#include <vector>
#include "quote.h"

class MovementMonitor
{
private:
    std::vector<Quote> quote_container;
    int bid_increases = 0, bid_decreases = 0, bid_unchanged = 0;
    int ask_increases = 0, ask_decreases = 0, ask_unchanged = 0;

    void cal_movt_stats()
    {
        for (std::size_t i = 1; i < quote_container.size(); i++)
        {
            int64_t bid = quote_container[i].bid;
            int64_t last_bid = quote_container[i - 1].bid;
            int64_t ask = quote_container[i].ask;
            int64_t last_ask = quote_container[i - 1].ask;

            if (bid > last_bid) {
                bid_increases++;
            } else if (bid < last_bid) {
                bid_decreases++;
            } else {
                bid_unchanged++;
            }

            if (ask > last_ask) {
                ask_increases++;
            } else if (ask < last_ask) {
                ask_decreases++;
            } else {
                ask_unchanged++;
            }
        }
    }

public:
    MovementMonitor(std::vector<Quote> quotes)
        : quote_container(quotes)
    {
        cal_movt_stats();
    }

    int get_bid_increases() const
    {
        return bid_increases;
    }

    int get_bid_decreases() const
    {
        return bid_decreases;
    }

    int get_bid_unchanged() const
    {
        return bid_unchanged;
    }

    int get_ask_increases()
    {
        return ask_increases;
    }

    int get_ask_decreases() const
    {
        return ask_decreases;
    }

    int get_ask_unchanged() const
    {
        return ask_unchanged;
    }
};
