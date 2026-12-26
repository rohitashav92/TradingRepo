#pragma once
#include<functional>
#include<quote.h>
#include <vector>
#include <algorithm>
#include <map>
#include<gtest/gtest.h>

template<int startidvalue =0>
class MarketDataPublisher
{
    private:
        int subscriber_id= startidvalue;
        std::map<int, std::function<void(const Quote&)>>subscribers;

    public:
        //subscribe()  → Store a function
        int subscribe(std::function<void(const Quote&)> newfunc)
        {
            if(subscriber_id==std::numeric_limits<int>::max())
            {
                throw std::invalid_argument("maximum subscriber limit reached");
            }
            subscriber_id = subscriber_id+1;
            subscribers.insert({subscriber_id, newfunc});
            return subscriber_id;
        }
       
        //publish()    → Execute all stored functions
        void publish(const Quote& quote)
        {
            if (!quote.isValid())
            {
                throw std::invalid_argument("invalid quote");
            }
            for(auto item:subscribers)
            {
                item.second(quote);
            }
        }

        void unsubscribe(const int subscriber_id)
        {
            if (!subscribers.contains(subscriber_id))
            {
                throw std::invalid_argument("subscriber not found");
            }
            subscribers.erase(subscriber_id);
        }
};
/*
1) passing the id in subscribe function
2) create a setter function set the start value of subscriber_id
3) setting the start value in the constructor(Safe because its only set once)
4) use template at the start of the class with subscriber_id start point as type
*/

/*

risk system 
    quotecollection() suppose to recieve quotes


post trade system
    quotecolection() 


vector

*/

