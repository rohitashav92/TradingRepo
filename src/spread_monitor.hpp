#pragma once
#include <iostream>
#include <string>
#include<vector>
#include "quote.h"

using namespace std;

class SpreadMonitor
{   
    private:

        int64_t max_spread, min_spread, sumspread;
        int64_t max_ask, max_bid;
        vector<Quote>quote_container;


    void spread_stats()
    {
        if (quote_container.size()>0)
        {
            sumspread =0;
            for (vector<Quote>:: iterator it= quote_container.begin(); it!= quote_container.end(); it++)
            {
                Quote q =*it;
                int64_t ask = q.ask;
                int64_t bid = q.bid;
                if ((ask-bid)> max_spread)
                {
                    max_spread = ask- bid;
                }
                if ((ask-bid) <min_spread)
                {
                    min_spread = ask- bid;
                }
                if ((ask)> max_ask)
                {
                    max_ask = ask;
                }
                if ((bid)> max_bid)
                {
                    max_bid= bid;
                }
                sumspread = sumspread+(ask-bid);

            }
        }

    }

    public:
  
        SpreadMonitor(vector<Quote>livequotes)
        :quote_container(livequotes), max_spread(0), min_spread(99999), max_ask(0), max_bid(0)
        {
            spread_stats();
        }



    int64_t get_max_spread()
    {
        return max_spread;
    }
    int64_t get_min_spread()
    {
        return min_spread;
    }
    int64_t get_max_bid()
    {
        return max_bid;
    }
    int64_t get_max_ask()
    {
        return max_ask;
    }
    double get_avg_spread()
    {
        return static_cast<double>(sumspread)/quote_container.size();
    }


};
