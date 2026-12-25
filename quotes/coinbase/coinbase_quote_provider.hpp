#pragma once
#include "quote_provider.hpp"
#include "live_quotes.hpp"

class CoinBaseQuoteProvider : public IQuoteProvider
{
public:
    Quote getQuote(const std::string& symbol) override
    {
        return fetchCoinbaseQuote(symbol);
    }
};
