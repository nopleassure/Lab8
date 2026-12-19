#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("TestDB");
    query = new QSqlQuery(m_db);
    if(!m_db.open())
        throw "can't open database";
    if(!m_db.tables().contains("Proviant"))
    {
        query->clear();
        query->exec("CREATE TABLE Proviant(ID INTEGER PRIMARY KEY, Name VARCHAR, Category VARCHAR, Quantity INTEGER, Price REAL);");
        query->clear();
        query->exec("INSERT INTO Proviant (ID,Name,Category,Quantity,Price) VALUES (1,'Пирожок','Хлебобулочные',40,55.5);");
        query->clear();
        query->exec("INSERT INTO Proviant (ID,Name,Category,Quantity,Price) VALUES (2,'Сыр','Молочное',15,320.0);");
        query->clear();
        query->exec("INSERT INTO Proviant (ID,Name,Category,Quantity,Price) VALUES (3,'Липтон зеленый','Напитки',60,89.9);");
    }
    model = new QSqlTableModel(this, m_db);
    model->setTable("Proviant");
    model->select();
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    ui->tableView->setModel(model);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete query;
    delete model;
}


void MainWindow::on_allDataViewButton_clicked()
{
    model->setTable("Proviant");
    model->setFilter("");
    model->select();
    ui->tableView->setModel(model);
    QMessageBox::information(0, tr("Action"), tr("All data"));
}


void MainWindow::on_filterDataButton_clicked()
{
    model->setFilter("Price>100");
    model->select();
    ui->tableView->setModel(model);
    QMessageBox::information(0, "Action", "Filter 1: Price > 100");
}


void MainWindow::on_filterData2Button_clicked()
{
    model->setFilter("Quantity<50");
    model->select();
    ui->tableView->setModel(model);
}


void MainWindow::on_sortDataButton_clicked()
{
    model->setFilter("");
    model->setSort(4, Qt::AscendingOrder);
    model->select();
    ui->tableView->setModel(model);
}


void MainWindow::on_pushButtonAdd_clicked()
{
    if(ui->lineEditID->text().isEmpty() || ui->lineEditName->text().isEmpty() ||
        ui->lineEditCategory->text().isEmpty() || ui->lineEditQuantity->text().isEmpty() ||
        ui->lineEditPrice->text().isEmpty())
        return;

    QString id = ui->lineEditID->text();
    QString name = ui->lineEditName->text();
    QString category = ui->lineEditCategory->text();
    QString quantity = ui->lineEditQuantity->text();
    QString price = ui->lineEditPrice->text().replace(',', '.');

    QString buf = tr("INSERT INTO Proviant (ID,Name,Category,Quantity,Price) VALUES (")
                  + id + tr(",'") + name + tr("','") + category + tr("',")
                  + quantity + tr(",") + price + tr(");");
    query->clear();
    query->exec(buf);
    model->select();
}


void MainWindow::on_pushButtonRem_clicked()
{
    if(ui->lineEditID->text().isEmpty())
        return;

    QString id = ui->lineEditID->text();
    query->clear();
    query->exec(tr("DELETE FROM Proviant WHERE ID=") + id);
    model->select();
}
