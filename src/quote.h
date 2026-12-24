#pragma once
#include <cstdint>
#include <iostream>
#include <string>
#include <stdexcept>

struct Quote
{
    int64_t bid;
    int64_t ask;
    uint64_t sequence;
    std::string symbol;

    bool isValid()
    {
        if (bid<=0){
            std::cout <<"bid must be positive"<<std::endl;
            return false;
            // throw std::invalid_argument("bid must be positive");
        }
        if (ask<=0){
            return false;
            throw std::invalid_argument("ask must be positive");
        }
        if (bid> ask){
            throw std::invalid_argument("bid must not exceed ask");
        }

    return true;
    };

    bool operator==(const Quote& other) const
    {
        return bid == other.bid && 
               ask == other.ask &&
               sequence == other.sequence &&
               symbol == other.symbol;
    }

};

