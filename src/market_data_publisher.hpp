#pragma once //prevent multiple compilation
#include "quote.h"
#include <iostream>

bool checkQuote(Quote q)
    {
        try
        {
            return q.isValid();
        }
        catch(const std::exception& e)
        {
            std::cout << e.what() << '\n';
            return false;
        }
    };

class MarketDataPublisher
{
    const Quote q{1, 5, 1, "AAPL"}; // Fixed example quote

    public:
        const Quote* publish()
        {
            return &q;
        };
        
};
