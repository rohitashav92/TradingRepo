#pragma once
#include "quote.h"

// Fetch one Coinbase quote. Prices are stored in units of 0.00001.
Quote getQuote(const std::string& symbol);
