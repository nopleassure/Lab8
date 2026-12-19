# Группа: ИКТГ-2522
Владелец репозитория: Калганова Екатерина\
Состав коллектива: Калганова Екатерина, Пимахина Юлия\
Реализация базы данных «Провиант» на Qt (SQLite)

***

<h2>1. Структура базы данных и элементы интерфейса</h2>

Таблица `Proviant` (база данных `TestDB`, СУБД `QSQLITE`)

| Поле | Тип SQL | Описание |
| ------------- | ------------- | ------------- |
| ID | INTEGER PRIMARY KEY | Уникальный идентификатор записи |
| Name | VARCHAR | Наименование продукта |
| Category | VARCHAR | Категория товара |
| Quantity | INTEGER | Количество |
| Price | REAL | Цена |

Используемые классы Qt и слоты
```
QSqlDatabase, QSqlQuery, QSqlTableModel, QTableView
on_allDataViewButton_clicked(), on_filterDataButton_clicked(), on_filterData2Button_clicked(), on_sortDataButton_clicked(), on_pushButtonAdd_clicked(), on_pushButtonRem_clicked()
```

Элементы графической формы (`mainwindow.ui`)

| Объект (objectName) | Класс | Назначение |
| ------------- | ------------- | ------------- |
| tableView | QTableView | Отображение таблицы базы данных |
| lineEditID | QLineEdit | Поле ввода ID (для добавления и удаления) |
| lineEditName | QLineEdit | Поле ввода наименования |
| lineEditCategory | QLineEdit | Поле ввода категории |
| lineEditQuantity | QLineEdit | Поле ввода количества |
| lineEditPrice | QLineEdit | Поле ввода цены |
| pushButtonAdd | QPushButton | Добавление новой записи в БД |
| pushButtonRem | QPushButton | Удаление записи по ID |
| allDataViewButton | QPushButton | Просмотр всей таблицы без сортировки |
| filterDataButton | QPushButton | Фильтрация: Цена > 100 |
| filterData2Button | QPushButton | Фильтрация: Количество < 50 |
| sortDataButton | QPushButton | Сортировка таблицы по цене |

Динамический интерфейс реализован с помощью компоновщиков `QGridLayout`, `QVBoxLayout` и `QHBoxLayout`.

<img width="2208" height="859" alt="image" src="https://github.com/user-attachments/assets/ded7ad11-46e1-4b37-a056-4b04f42a8269" />



<h2>2. Файл CMakeLists.txt</h2>

```cmake
cmake_minimum_required(VERSION 3.19)
project(Lab8 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql)

qt_standard_project_setup()

qt_add_executable(Lab8
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(Lab8
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Sql
)

install(TARGETS Lab8
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Lab8
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

```

<h2>3. Файл mainwindow.h</h2>

```cpp
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtSql>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_allDataViewButton_clicked();
    void on_filterDataButton_clicked();
    void on_filterData2Button_clicked();
    void on_sortDataButton_clicked();
    void on_pushButtonAdd_clicked();
    void on_pushButtonRem_clicked();

private:
    Ui::MainWindow *ui;
    QSqlDatabase m_db;
    QSqlQuery* query;
    QSqlTableModel* model;
};

#endif
```

<h2>4. Файл mainwindow.cpp</h2>

```cpp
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

```

<h2>Демонстрация работы программы</h2>

https://github.com/user-attachments/assets/be5a41a9-347b-4420-abaa-e23e9bbc214f

<h2>Заключение</h2>

В ходе выполнения лабораторной работы были изучены средства взаимодействия графического приложения на базе библиотеки Qt и реляционной базы данных SQLite с использованием модуля `QtSql`. Разработано оконное приложение с динамическим интерфейсом на компоновщиках, управляющее базой данных `TestDB` (таблица `Proviant`). Для работы с СУБД и отображения таблицы использованы классы `QSqlDatabase`, `QSqlQuery`, `QSqlTableModel` и `QTableView`. Реализованы создание и открытие базы данных, добавление и удаление записей, просмотр всей таблицы, два варианта фильтрации и сортировка по цене.
