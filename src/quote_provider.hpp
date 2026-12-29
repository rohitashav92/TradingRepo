#pragma once
#include "quote.h"
#include <string>

class IQuoteProvider
{
    public:
        virtual ~IQuoteProvider() = default;
        virtual Quote getQuote(const std::string& symbol) = 0;
};
