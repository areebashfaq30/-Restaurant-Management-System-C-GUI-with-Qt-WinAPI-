#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Load menu
    menu.loadMenu("menu.csv");
    loadMenuTable();
    loadMenuOrderTable();
}

MainWindow::~MainWindow() { delete ui; }

// ------------------ Menu Management ------------------
void MainWindow::loadMenuTable() {
    ui->tableMenu->setRowCount(menu.items.size());
    for(int i=0; i<menu.items.size(); i++) {
        ui->tableMenu->setItem(i, 0, new QTableWidgetItem(QString::number(menu.items[i].id)));
        ui->tableMenu->setItem(i, 1, new QTableWidgetItem(menu.items[i].name));
        ui->tableMenu->setItem(i, 2, new QTableWidgetItem(QString::number(menu.items[i].price)));
    }
}

void MainWindow::on_btnAdd_clicked() {
    int id = ui->spinID->value();
    QString name = ui->lineName->text();
    double price = ui->spinPrice->value();
    menu.addItem(MenuItem(id, name, price));
    menu.saveMenu("menu.csv");
    loadMenuTable();
    loadMenuOrderTable();
}

void MainWindow::on_btnUpdate_clicked() {
    int row = ui->tableMenu->currentRow();
    if(row >= 0) {
        int id = ui->spinID->value();
        QString name = ui->lineName->text();
        double price = ui->spinPrice->value();
        menu.updateItem(row, MenuItem(id, name, price));
        menu.saveMenu("menu.csv");
        loadMenuTable();
        loadMenuOrderTable();
    }
}

void MainWindow::on_btnDelete_clicked() {
    int row = ui->tableMenu->currentRow();
    if(row >= 0) {
        menu.deleteItem(row);
        menu.saveMenu("menu.csv");
        loadMenuTable();
        loadMenuOrderTable();
    }
}

// ------------------ Take Orders ------------------
void MainWindow::loadMenuOrderTable() {
    ui->tableMenuOrder->setRowCount(menu.items.size());
    for(int i=0; i<menu.items.size(); i++) {
        ui->tableMenuOrder->setItem(i, 0, new QTableWidgetItem(QString::number(menu.items[i].id)));
        ui->tableMenuOrder->setItem(i, 1, new QTableWidgetItem(menu.items[i].name));
        ui->tableMenuOrder->setItem(i, 2, new QTableWidgetItem(QString::number(menu.items[i].price)));
        QSpinBox *spinQty = new QSpinBox();
        spinQty->setRange(0, 100);
        ui->tableMenuOrder->setCellWidget(i, 3, spinQty);
    }
}

void MainWindow::on_btnAddToOrder_clicked() {
    currentOrder.items.clear();
    int rows = ui->tableMenuOrder->rowCount();
    for(int i=0; i<rows; i++) {
        QSpinBox *spin = qobject_cast<QSpinBox*>(ui->tableMenuOrder->cellWidget(i, 3));
        int qty = spin->value();
        if(qty > 0) {
            MenuItem item(menu.items[i].id, menu.items[i].name, menu.items[i].price);
            currentOrder.addOrderItem(item, qty);
        }
    }

    ui->tableCurrentOrder->setRowCount(currentOrder.items.size());
    for(int i=0; i<currentOrder.items.size(); i++) {
        ui->tableCurrentOrder->setItem(i, 0, new QTableWidgetItem(currentOrder.items[i].item.name));
        ui->tableCurrentOrder->setItem(i, 1, new QTableWidgetItem(QString::number(currentOrder.items[i].quantity)));
        ui->tableCurrentOrder->setItem(i, 2, new QTableWidgetItem(QString::number(currentOrder.items[i].getTotal())));
    }

    ui->lblSubtotal->setText("Subtotal: " + QString::number(currentOrder.getSubtotal()));
}

// ------------------ Billing ------------------
void MainWindow::on_btnGenerateBill_clicked() {
    double taxRate = 0.08;
    double discount = 0.05;
    double subtotal = currentOrder.getSubtotal();
    double totalWithTax = subtotal + subtotal*taxRate;
    double finalAmount = totalWithTax - totalWithTax*discount;

    QString bill = "----- BILL -----\n";
    for(auto &i : currentOrder.items)
        bill += i.item.name + " x" + QString::number(i.quantity) + " = " + QString::number(i.getTotal()) + "\n";
    bill += "Subtotal: " + QString::number(subtotal) + "\n";
    bill += "Tax: " + QString::number(subtotal*taxRate) + "\n";
    bill += "Discount: " + QString::number(totalWithTax*discount) + "\n";
    bill += "Total: " + QString::number(finalAmount) + "\n";

    QMessageBox::information(this, "Bill", bill);

    QFile file("bills.txt");
    if(file.open(QIODevice::Append)) {
        QTextStream out(&file);
        out << bill << "-----------------\n";
        file.close();
    }
}

// ------------------ Customer Records ------------------
void MainWindow::on_btnSaveCustomer_clicked() {
    Customer c;
    c.name = ui->lineCustomerName->text();
    c.phone = ui->lineCustomerPhone->text();
    c.orders = currentOrder.items;

    customers.saveCustomer(c);
    QMessageBox::information(this, "Saved", "Customer and order saved!");
}
