#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <fstream>
#include <vector>


class Orderbook {

    private:

        std::ofstream orderbook;

    public:

        struct Order {
            int ID; // id ends up being the tie breaker if the order is at the same price, first buyer/seller gets the fill
            int shares;
            double price;
            };

        //sort the books by price to get the proper bids and asks
        void sort_orders(std::vector<Order>& orders);
        void buy_order(Order incoming, std::vector<Order>& buy_orders, std::vector<Order>& sell_orders);
        void sell_order(Order incoming, std::vector<Order>& buy_orders, std::vector<Order>& sell_orders);
        void printBook(std::vector<Order>& buy_orders, std::vector<Order>& sell_orders);

};

#endif