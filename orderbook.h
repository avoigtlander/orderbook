#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <fstream>
#include <vector>


class Orderbook {
    public:

        struct Order {
            int ID; // id ends up being the tie breaker if the order is at the same price, first buyer/seller gets the fill
            int shares;
            double price;
            };

        //sort the books by price to get the proper bids and asks
        void sort_orders(std::vector<Order>& orders);
        void buy_order(Order incoming);
        void sell_order(Order incoming);
        void printBook();
        void loadBook(const std::string& filename);
        void saveBook();

    private:
        std::vector<Order> buy_orders;
        std::vector<Order> sell_orders;
        int next_orderID = 1;

    

};

#endif