#pragma once
#include <iostream>
#include <string>
#include<vector>
#include "quote_provider.hpp"

using namespace std;

class QuoteCollector
{   
    private:
        vector<Quote>quote_container;
        std::string spreadsymbol;
        int tickcount;

    void collect_quotes(IQuoteProvider* iqp)
    {
        Quote lastq = iqp->getQuote(spreadsymbol);
        quote_container.push_back(lastq);

        while (quote_container.size()<tickcount)
        {   
            Quote q = iqp->getQuote(spreadsymbol);
            if (lastq != q)
            {
                quote_container.push_back(q);
            }
            lastq = q;

        }
    }

    public:
        QuoteCollector(std::string symbol, int count, IQuoteProvider* iqp)
        : spreadsymbol(symbol), tickcount(count)
        {
            collect_quotes(iqp);

        }
        vector<Quote>get_quotes()
        {
            return quote_container;

        }

};
