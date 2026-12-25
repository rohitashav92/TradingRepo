#pragma once
#include "quote.h"
#include <string>

class IQuoteProvider
{
public:
    virtual ~IQuoteProvider() = default;
    virtual Quote get_quote(const std::string& symbol) = 0;
};
