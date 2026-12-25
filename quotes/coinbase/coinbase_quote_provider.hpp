#pragma once
#include "quote_provider.hpp"
#include "live_quotes.hpp"

class CoinBaseQuoteProvider : public IQuoteProvider
{
public:
    Quote get_quote(const std::string& symbol) override
    {
        return getQuote(symbol);
    }
};
