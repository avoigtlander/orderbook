#include <iostream>
#include <string>
#include <vector>
#include <algorithm> 
#include <iomanip>
#include "orderbook.h"

using Order = Orderbook::Order;

int main() {

    Orderbook book;
    std::vector<Order> buy_orders;
    std::vector<Order> sell_orders;
    std::string command;
    int next_orderID = 1;
    std::cout << std::fixed << std::setprecision(2); // print fixed at 2 decimal place

    // get the buy and sell orders from orderbook.txt




    while (std::cin >> command) {

        //quit if told to do so
        if (command == "quit") {
            break;
        }
        // checking the liquidity of the orderbook before placing a buy/sell order
        if (command == "orderbook" || command == "book") {
            book.printBook(buy_orders, sell_orders);
            continue;
        }
        if (command == "buy" || command == "sell") {
            
            Order incoming{};
            if (!(std::cin >> incoming.shares >> incoming.price)) {
                std::cout << "Expected a share count and price\n";
                continue;
            }
            if (incoming.shares <= 0 || incoming.price <= 0) {
                std::cout << "The order cannot have negative values\n";
                continue;
            }
            
            if (command == "buy") {
            incoming.ID = next_orderID;
                next_orderID++;
                book.buy_order(incoming, buy_orders, sell_orders);
                continue;
            }
            //sell order
            else if (command == "sell") {
                incoming.ID = next_orderID;
                book.sell_order(incoming, buy_orders, sell_orders);
                next_orderID++;
                continue;
            }

        }

        else {
            std::cout << "Invalid command\n";
            break;
        }

        
        
       
    }

}