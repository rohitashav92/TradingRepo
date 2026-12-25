#pragma once
#include <iostream>
#include <string>
#include<vector>
#include "coinbase/live_quotes.hpp"

using namespace std;

class QuoteCollector
{   
    private:
        vector<Quote>quote_container;
        std::string spreadsymbol;
        int tickcount;

    void collect_quotes()
    {
        Quote lastq = getQuote(spreadsymbol);
        quote_container.push_back(lastq);

        while (quote_container.size()<tickcount)
        {   
            Quote q = getQuote(spreadsymbol);
            if (lastq != q)
            {
                quote_container.push_back(q);
            }
            lastq = q;

        }
    }

    public:
        QuoteCollector(std::string symbol, int count)
        : spreadsymbol(symbol), tickcount(count)
        {
            collect_quotes();

        }
        vector<Quote>get_quotes()
        {
            return quote_container;

        }

};
