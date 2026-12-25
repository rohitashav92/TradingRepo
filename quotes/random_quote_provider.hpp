#pragma once
#include "quote_provider.hpp"
#include <cstdlib>

class RandomQuoteProvider : public IQuoteProvider
{
    uint64_t sequence=0;
    int64_t lastbid =10000000;
    int64_t lastask =10001000;


    public:
        Quote getQuote(const std::string& symbol) override
        {
            int movement = (rand() % 2001) - 1000;
            int spread = (rand() % 4001) + 1000;

            lastbid = lastbid + movement;
            lastask = lastbid + spread;
            sequence++;
            return Quote{lastbid, lastask, sequence, symbol};
        }
};
