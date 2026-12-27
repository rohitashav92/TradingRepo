#pragma once
#include<functional>
#include<quote.h>
#include <vector>
#include <algorithm>
#include <map>

template<int startidvalue =0>
class MarketDataPublisher
{
    private:
        int subscriber_id= startidvalue;
        std::map<int, std::function<void(const Quote&)>>subscribers;
        void unsubscribe(const int subscriber_id)
        {
            if(subscribers.erase(subscriber_id))
            {
                std::cout<<"key erased"<<std::endl;
            }
            else
            {
                throw std::invalid_argument("key not found");
            }
            
        }

    public:
        //subscribe()  → Store a function
        class Subscription
            {
                private:
                    MarketDataPublisher& publisher;
                    int subscriber_id;
                    bool active = true;

                public:

                    Subscription(MarketDataPublisher& md,  int id  )
                    :publisher(md), subscriber_id(id){};

                    //Disable copy constructor
                    Subscription(const Subscription&) = delete;

                    //Disable copy assignment
                    Subscription& operator=(const Subscription&) = delete;

                    void unsubscribe()
                    {
                        if(active)
                        {
                            publisher.unsubscribe(subscriber_id);
                            active = false;
                        }
                    }
                    ~Subscription()
                    {
                        unsubscribe();
                    };
                
            };
        Subscription subscribe(std::function<void(const Quote&)> newfunc)
        {
            if(!newfunc)
            {
                throw std::invalid_argument("Callback cannot be empty");
            }

            if(subscriber_id==std::numeric_limits<int>::max())
            {
                throw std::invalid_argument("maximum subscriber limit reached");
            }
            subscriber_id = subscriber_id+1;
    
            subscribers.insert({subscriber_id, newfunc});
            return Subscription(*this, subscriber_id);
        }
       
        //publish()    → Execute all stored functions
        void publish(const Quote& quote)
        {
            if (!quote.isValid())
            {
                throw std::invalid_argument("invalid quote");
            }
            auto snapshot = subscribers;
            for(const auto& item:snapshot) // this should be const auto&
            {
                item.second(quote);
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

