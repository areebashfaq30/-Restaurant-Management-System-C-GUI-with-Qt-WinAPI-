#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidgetItem>
#include <QMessageBox>
#include "menu.h"
#include "order.h"
#include "customer.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Menu Management
    void on_btnAdd_clicked();
    void on_btnUpdate_clicked();
    void on_btnDelete_clicked();

    // Orders & Billing
    void on_btnAddToOrder_clicked();
    void on_btnGenerateBill_clicked();

    // Customer Records
    void on_btnSaveCustomer_clicked();

private:
    Ui::MainWindow *ui;
    Menu menu;
    Order currentOrder;
    CustomerRecords customers;

    void loadMenuTable();
    void loadMenuOrderTable();
};

#endif // MAINWINDOW_H
