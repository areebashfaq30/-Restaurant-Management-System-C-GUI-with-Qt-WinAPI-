#ifndef MENUITEM_H
#define MENUITEM_H

#include <QString>

class MenuItem {
public:
    int id;
    QString name;
    double price;

    MenuItem() {}
    MenuItem(int i, QString n, double p) : id(i), name(n), price(p) {}
};

#endif // MENUITEM_H
