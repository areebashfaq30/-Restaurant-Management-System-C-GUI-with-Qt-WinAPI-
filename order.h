#ifndef ORDER_H
#define ORDER_H

#include "menuitem.h"
#include <QVector>

class OrderItem {
public:
    MenuItem item;
    int quantity;
    double getTotal() { return item.price * quantity; }
};

class Order {
public:
    QVector<OrderItem> items;

    void addOrderItem(MenuItem menuItem, int quantity) {
        items.append({menuItem, quantity});
    }

    double getSubtotal() {
        double total = 0;
        for(auto &i : items) total += i.getTotal();
        return total;
    }
};

#endif // ORDER_H
