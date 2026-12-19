#include "orderbook.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>



void Orderbook::sort_orders(std::vector<Order>& orders) {
    //both books are descending order so the lowest sell and the highest bid are next to each other
    std::sort(orders.begin(), orders.end(), [](const Order& a, const Order& b) {

        if (a.price == b.price) {
            return a.ID < b.ID;
            }  
        return a.price > b.price;
    });
}

void Orderbook::buy_order(Order incoming) {
    incoming.ID = next_orderID;
    next_orderID++;
       
    while (incoming.shares > 0 && !sell_orders.empty()) {
        
        int index = static_cast<int>(sell_orders.size()) - 1;
    
        //find the oldest sell order at that specific price by going back to front
        while ((index) > 0 && sell_orders[index].price == sell_orders[index-1].price) {
            index--;
        }

        Order lowAsk = sell_orders[index];

        //if the price of the buy order is actually above or at the resting ask
        if (incoming.price >= lowAsk.price) {

            //buy order perfectly matches the lowest resting ask
            if (incoming.shares == lowAsk.shares) {
                std::cout << "Buy order filled: " << incoming.shares << " shares at $" << lowAsk.price << "\n";
                incoming.shares = 0;
                sell_orders.erase(sell_orders.begin() + index);
            }

            //buy order is more shares than the first resting ask
            else if (incoming.shares > lowAsk.shares) {
                incoming.shares -= lowAsk.shares;
                sell_orders.erase(sell_orders.begin() + index);
                std::cout << "Buy order partially filled: " << lowAsk.shares << " shares at $" << lowAsk.price << "\n";
            }

            else {
                sell_orders[index].shares -= incoming.shares;
                std::cout << "Buy order filled: " << incoming.shares << " shares at $" << lowAsk.price << "\n";
                incoming.shares = 0;
            }

        }
        else {
            //buy order is below the ask just put in the book as a limit order
            break;
        }
    }

    //if there are remaining shares in the buy order for whatever reason then push it into the book
    if (incoming.shares > 0) {
        std::cout << "Limit order placed in the book to buy: " << incoming.shares << " shares at $" << incoming.price << "\n";
        buy_orders.push_back(incoming);
        sort_orders(buy_orders);
    }
    
}

void Orderbook::sell_order(Order incoming) {
    incoming.ID = next_orderID;
    next_orderID++;

    while (incoming.shares > 0 && !buy_orders.empty()) {
                
        Order highBid = buy_orders[0];

        //if the price of the sell order is below or at the resting bid
        if (incoming.price <= highBid.price) {

            //sell order perfectly matches the high resting bid
            if (incoming.shares == highBid.shares) {
                
                std::cout << "Sell order filled: " << incoming.shares << " shares at $" << highBid.price << "\n";
                incoming.shares = 0;
                buy_orders.erase(buy_orders.begin());


            }
            //sell order is more shares than the low resting bid
            else if (incoming.shares > highBid.shares) {
                incoming.shares -= highBid.shares;
                buy_orders.erase(buy_orders.begin());
                std::cout << "Sell order partially filled: " << highBid.shares << " shares at $" << highBid.price << "\n";
            }

            else {
                buy_orders[0].shares -= incoming.shares;
                std::cout << "Sell order filled: " << incoming.shares << " shares at $" << highBid.price << "\n";
                incoming.shares = 0;

            }

        }
        else {
            //sell order is above the bid just put in the book as a limit order
            break;
        }
    }

    //if there are remaining shares in the sell order for whatever reason that may be then push it into the book
    if (incoming.shares > 0) {
        sell_orders.push_back(incoming);
        sort_orders(sell_orders);
        std::cout << "Limit order placed in the book to sell: " << incoming.shares << " shares at $" << incoming.price << "\n";
    }

}

void Orderbook::printBook() {
    
    std::cout << "Printing the current open orderbook\n";

    //sort before printing
    sort_orders(buy_orders);
    sort_orders(sell_orders);
    
    std::cout << "------ ASKS (SELL) ------\n";
    for (Order order : sell_orders) {
        std::cout << "$" << order.price << "  |  " << order.shares << " shares  (ID: " << order.ID <<")\n";
    }
    
    if (!buy_orders.empty() && !sell_orders.empty()) {
        double spread = sell_orders.back().price - buy_orders.front().price;
        std::cout << "--------------------------\n";
        std::cout << "SPREAD: " << spread << " (Current Mid Price: " << buy_orders.front().price + (spread/2) << ")\n";
        std::cout << "--------------------------\n";
    }
    
    std::cout << "------ BIDS (BUY) ------\n";
    for (Order order : buy_orders) {
        std::cout << "$" << order.price << "  |  " << order.shares << " shares (ID: " << order.ID <<")\n";
    }
    
}

void Orderbook::saveBook() {
    std::ofstream file("orderbook.txt");
    file << std::fixed << std::setprecision(2);

    if (!file.is_open()) {
        std::cerr << "Unable to open file\n";
        return;
    }
    //sort in case
    sort_orders(buy_orders);
    sort_orders(sell_orders);

    // load orders into the orderbook file

    
    for (Order order : sell_orders) {  
        file << "SELL " << order.shares << " " << order.price << "\n";
    }

    for (Order order : buy_orders) {  
        file << "BUY " << order.shares << " " << order.price << "\n";
    }

    file.close();
    std::cout << "Saved book to orderbook.txt\n";
}

void Orderbook::loadBook(const std::string& filename) {
    std::ifstream infile(filename);

    if (!infile) {
        std::cerr << "Unable to open file\n";
        return;
    }

    //clearing the current book to load fresh
    buy_orders.clear();
    sell_orders.clear();
    next_orderID = 1;

    std::string line;
    while (std::getline(infile, line)) {

        std::stringstream ss(line);
        Order order;
        std::string type;

        if (!(ss >> type >> order.shares >> order.price)) {
            continue;
        }

        if (order.shares <= 0 || order.price <= 0) {
            continue;
        }

        if (type == "BUY") {
            order.ID = next_orderID;
            next_orderID++;
            buy_orders.push_back(order);
        }

        else if (type == "SELL") {
            order.ID = next_orderID;
            next_orderID++;
            sell_orders.push_back(order);
        }

        else {
            continue;
        }

    }
    sort_orders(buy_orders);
    sort_orders(sell_orders);
    
    infile.close();
    

}