#pragma once
#include "quote.h"

// Convert Coinbase price text to units of 0.00001.
int64_t parseCoinbasePrice(const std::string& price);

// Fetch one Coinbase quote. Prices are stored in units of 0.00001.
Quote fetchCoinbaseQuote(const std::string& symbol);
