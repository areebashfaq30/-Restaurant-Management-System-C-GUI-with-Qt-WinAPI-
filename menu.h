#ifndef MENU_H
#define MENU_H

#include "menuitem.h"
#include <QVector>
#include <QFile>
#include <QTextStream>

class Menu {
public:
    QVector<MenuItem> items;

    void loadMenu(QString filename) {
        items.clear();
        QFile file(filename);
        if(file.open(QIODevice::ReadOnly)) {
            QTextStream in(&file);
            while(!in.atEnd()) {
                QString line = in.readLine();
                QStringList parts = line.split(",");
                if(parts.size() == 3) {
                    int id = parts[0].toInt();
                    QString name = parts[1];
                    double price = parts[2].toDouble();
                    items.append(MenuItem(id, name, price));
                }
            }
            file.close();
        }
    }

    void saveMenu(QString filename) {
        QFile file(filename);
        if(file.open(QIODevice::WriteOnly)) {
            QTextStream out(&file);
            for(auto &item : items) {
                out << item.id << "," << item.name << "," << item.price << "\n";
            }
            file.close();
        }
    }

    void addItem(MenuItem item) { items.append(item); }
    void updateItem(int index, MenuItem item) {
        if(index >=0 && index < items.size())
            items[index] = item;
    }
    void deleteItem(int index) {
        if(index >=0 && index < items.size())
            items.removeAt(index);
    }
};

#endif // MENU_H
