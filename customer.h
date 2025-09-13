#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "order.h"
#include <QString>
#include <QVector>
#include <QFile>
#include <QTextStream>

struct Customer {
    QString name;
    QString phone;
    QVector<OrderItem> orders;
};

class CustomerRecords {
public:
    QVector<Customer> customers;

    void saveCustomer(Customer c) {
        QFile file("customers.csv");
        if(file.open(QIODevice::Append)) {
            QTextStream out(&file);
            out << c.name << "," << c.phone << ",";
            for(auto &i : c.orders)
                out << i.item.name << ":" << i.quantity << ";";
            out << "\n";
            file.close();
        }
    }
};

#endif // CUSTOMER_H
