#pragma once
#include <cstdint>
#include <string>
#include <iostream>

enum class Side
{
    Buy,
    Sell
};

struct Order
{
        uint64_t order_id;
        std::string symbol;
        Side side;
        int64_t price;
        int64_t quantity;

        bool isValid() const
        {
            if (order_id ==0|| symbol.empty() || price<=0 || quantity<=0)
            {
                return false;
            }

            return true;
        }
        void print() const
        {
            std::cout<<order_id<<" "<<symbol<<" "<<price<<" "<<quantity<<std::endl;
        }

        bool operator==(const Order& other) const
        {
        return order_id == other.order_id && 
               symbol == other.symbol &&
               side == other.side &&
               quantity ==other.quantity &&
               price == other.price;
        }

};