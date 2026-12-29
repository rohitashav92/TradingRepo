#pragma once
#include<functional>
#include<quote.h>
#include <vector>
#include <algorithm>
#include <map>
#include "quote_provider.hpp"
#include "coinbase/coinbase_quote_provider.hpp"
#include "random_quote_provider.hpp"


template<int startidvalue =0>
class MarketDataPublisher
{
    private:
        CoinBaseQuoteProvider coinbase;
        RandomQuoteProvider random;
        int subscriber_id= startidvalue;
        std::map<std::pair<IQuoteProvider*, std::string>, std::map<int, std::function<void(const Quote&)>>> subscribers;
        void unsubscribe(IQuoteProvider* provider, const std::string& symbol, const int subscriber_id)
        {
            auto it = subscribers.find({provider, symbol});
            if (it == subscribers.end()){
                return;}

            if(it->second.erase(subscriber_id))
            {
                std::cout<<"key erased"<<std::endl;
            }
            if (it->second.empty()){
                subscribers.erase(it);
            }
        }
        IQuoteProvider& getProvider(const std::string& providername)
        {
            if(providername=="coinbase")
            {
                return coinbase;
            }
            if(providername=="random")
            {
                return random;
            }
            
            throw std::invalid_argument("Provider not available");
        }
    public:
        //subscribe()  → Store a function
        class Subscription
            {
                private:
                    MarketDataPublisher& publisher;
                    IQuoteProvider* provider;
                    std::string symbol;
                    int subscriber_id;
                    bool active = true;

                public:

                    Subscription(MarketDataPublisher& md, IQuoteProvider* p,const std::string& sym, int id)
                    : publisher(md), provider(p), symbol(sym), subscriber_id(id) {}

                    //Disable copy constructor
                    Subscription(const Subscription&) = delete;

                    //Disable copy assignment
                    Subscription& operator=(const Subscription&) = delete;

                    void unsubscribe()
                    {
                        if(active)
                        {
                            publisher.unsubscribe(provider, symbol, subscriber_id);
                            active = false;
                        }
                    }
                    ~Subscription()
                    {
                        unsubscribe();
                    };
                
            };
        Subscription subscribe(const std::string& providerName, const std::string& symbol, std::function<void(const Quote&)> newfunc)
        {
            IQuoteProvider& provider = getProvider(providerName);
            if(!newfunc)
            {
                throw std::invalid_argument("Callback cannot be empty");
            }

            if(subscriber_id==std::numeric_limits<int>::max())
            {
                throw std::invalid_argument("maximum subscriber limit reached");
            }
            subscriber_id = subscriber_id+1;
            
            auto [it, inserted] = subscribers.insert({{&provider, symbol}, {}});
            it->second.insert({subscriber_id, newfunc});

            return Subscription(*this, &provider, symbol, subscriber_id);        
        }
       
        //publish()    → Execute all stored functions
        void publish()
        {
            auto snapshot = subscribers;
            for (const auto& [key, callbacks] : snapshot)
            {
                const auto& [provider, symbol] = key;
                const Quote quote = provider->getQuote(symbol);
                if (!quote.isValid())
                {
                    throw std::invalid_argument("invalid quote");
                }
                for(const auto& [id, callback]:callbacks)
                {
                    callback(quote);

                }
            }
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
//composition over inheritance

