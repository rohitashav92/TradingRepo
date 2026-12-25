#pragma once
#include <cstdint>
#include <string>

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

        bool isValid()
        {
            if (order_id ==0|| symbol.empty() || price<=0 || quantity<=0)
            {
                return false;
            }

            return true;
        }

};