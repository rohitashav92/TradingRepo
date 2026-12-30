#include<order.hpp>
#include<vector>
#include <unordered_map>
#include <utility>



class OrderRepository
{
    private:
        std::vector<Order> orderbook;
        std::unordered_map<uint64_t, std::size_t> order_index;

    public:
        bool insert(const Order& order)
        {
            if((order.isValid())&&(!order_index.contains(order.order_id)))
            {
                orderbook.push_back(order);
                order_index.insert({order.order_id, orderbook.size()-1});
                return true;
            }
            throw std::invalid_argument("order is invalid");
        }

        const Order* find(uint64_t order_id) const
        {
            auto it = order_index.find(order_id);
            if(it!= order_index.end())
            {
                return &orderbook[it->second];
            }
            else
            {
                std::cout<<"order doesnt exist"<<std::endl;
                return nullptr;
            }
        }

        void erase(uint64_t order_id)
        {
            auto it = order_index.find(order_id);
            if(it!=order_index.end())
            {
                const auto index = it->second;
                if (index != orderbook.size() - 1)
                {
                    std::swap(orderbook[index], orderbook.back());
                    order_index.at(orderbook[index].order_id) = index;
                }
                orderbook.pop_back();
                order_index.erase(it);
                std::cout<<"order erased"<<std::endl;
            }
            else
            {
                std::cout<<"order not avaialble to erase"<<std::endl;
            }
        }

        void all() const
        {
            for (const auto& val : orderbook)
            {
                val.print();
            }
        }

};
