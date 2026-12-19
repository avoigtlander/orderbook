#include <iostream>
#include <string>
#include <vector>
#include <algorithm> 
#include <iomanip>
#include "orderbook.h"

using Order = Orderbook::Order;

int main() {

    Orderbook book;
    std::string command;
    std::cout << std::fixed << std::setprecision(2); // print fixed at 2 decimal place

    while (std::cin >> command) {

        //quit if told to do so
        if (command == "quit") {
            break;
        }
        // checking the liquidity of the orderbook before placing a buy/sell order
        if (command == "orderbook" || command == "book") {
            book.printBook();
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
                book.buy_order(incoming);
                continue;
            }
            //sell order
            else if (command == "sell") {
                book.sell_order(incoming);
                continue;
            }

        }
        if (command == "save" || command ==  "Save") {
            book.saveBook();
            continue;
        }
        if (command == "load" || command ==  "Load") {
            book.loadBook("orderbook.txt");
            continue;
        }

        else {
            std::cout << "Invalid command\n";
            break;
        }

        
        
       
    }

}