#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSqlTableModel>
#include <QSortFilterProxyModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Employee Database");
    
    setupModel();
    refreshView();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupModel()
{
    model = new QSqlTableModel(this);
    model->setTable("employees");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->select();
    
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "First Name");
    model->setHeaderData(2, Qt::Horizontal, "Last Name");
    model->setHeaderData(3, Qt::Horizontal, "Position");
    model->setHeaderData(4, Qt::Horizontal, "Salary");
    model->setHeaderData(5, Qt::Horizontal, "Experience");
    
    proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(model);
    
    ui->tableView->setModel(proxyModel);
    ui->tableView->setSortingEnabled(true);
    ui->tableView->resizeColumnsToContents();
}

void MainWindow::refreshView()
{
    model->select();
    ui->statusbar->showMessage(QString("Total records: %1").arg(model->rowCount()));
}

void MainWindow::on_addButton_clicked()
{
    QString firstName = QInputDialog::getText(this, "Add Employee", "Enter first name:");
    if (firstName.isEmpty()) return;
    
    QString lastName = QInputDialog::getText(this, "Add Employee", "Enter last name:");
    if (lastName.isEmpty()) return;
    
    QString position = QInputDialog::getText(this, "Add Employee", "Enter position:");
    if (position.isEmpty()) return;
    
    bool ok;
    double salary = QInputDialog::getDouble(this, "Add Employee", "Enter salary:", 0, 0, 1000000, 2, &ok);
    if (!ok) return;
    
    int experience = QInputDialog::getInt(this, "Add Employee", "Enter experience (years):", 0, 0, 50, 1, &ok);
    if (!ok) return;
    
    QSqlQuery query;
    query.prepare("INSERT INTO employees (first_name, last_name, position, salary, experience) VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(firstName);
    query.addBindValue(lastName);
    query.addBindValue(position);
    query.addBindValue(salary);
    query.addBindValue(experience);
    
    if (query.exec()) {
        QMessageBox::information(this, "Success", "Employee added to database!");
        refreshView();
    } else {
        QMessageBox::critical(this, "Error", "Failed to add employee: " + query.lastError().text());
    }
}

void MainWindow::on_deleteButton_clicked()
{
    bool ok;
    int id = QInputDialog::getInt(this, "Delete Employee", "Enter employee ID to delete:", 1, 1, 1000000, 1, &ok);
    if (!ok) return;
    
    QSqlQuery query;
    query.prepare("DELETE FROM employees WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec()) {
        if (query.numRowsAffected() > 0) {
            QMessageBox::information(this, "Success", "Employee deleted from database!");
            refreshView();
        } else {
            QMessageBox::warning(this, "Warning", "Employee with specified ID not found!");
        }
    } else {
        QMessageBox::critical(this, "Error", "Failed to delete employee: " + query.lastError().text());
    }
}

void MainWindow::on_viewAllButton_clicked()
{
    model->setFilter("");
    proxyModel-> setSortRole(Qt::InitialSortOrderRole);
    proxyModel->invalidate();
    model->select();
    ui->statusbar->showMessage("Viewing all records without sorting");
}

void MainWindow::on_viewSortedButton_clicked()
{
    QStringList sortOptions;
    sortOptions << "By Last Name" << "By Salary (Descending)" << "By Experience (Descending)" << "By ID";
    
    bool ok;
    QString choice = QInputDialog::getItem(this, "Sorting", "Select field for sorting:", sortOptions, 0, false, &ok);
    if (!ok) return;
    
    if (choice == "By Last Name") {
        proxyModel->sort(2, Qt::AscendingOrder);
    } else if (choice == "By Salary (Descending)") {
        proxyModel->sort(4, Qt::DescendingOrder);
    } else if (choice == "By Experience (Descending)") {
        proxyModel->sort(5, Qt::DescendingOrder);
    } else {
        proxyModel->sort(0, Qt::AscendingOrder);
    }
    
    ui->statusbar->showMessage("Viewing with sorting: " + choice);
}

void MainWindow::on_query1Button_clicked()
{
    executeCustomQuery(
        "SELECT id, first_name, last_name, position, salary, experience FROM employees WHERE salary > (SELECT AVG(salary) FROM employees) ORDER BY salary DESC",
        "Employees with above average salary"
    );
}

void MainWindow::on_query2Button_clicked()
{
    executeCustomQuery(
        "SELECT id, first_name, last_name, position, salary, experience FROM employees WHERE experience > 5 AND (position LIKE '%manager%' OR position LIKE '%director%' OR position LIKE '%lead%') ORDER BY experience DESC",
        "Managers with more than 5 years experience"
    );
}

void MainWindow::on_clearButton_clicked()
{
    refreshView();
    ui->statusbar->showMessage("View restored");
}

void MainWindow::executeCustomQuery(const QString &query, const QString &title)
{
    QSqlQuery sqlQuery;
    if (sqlQuery.exec(query)) {
        QSqlQueryModel *queryModel = new QSqlQueryModel(this);
        queryModel->setQuery(sqlQuery);
        
        queryModel->setHeaderData(0, Qt::Horizontal, "ID");
        queryModel->setHeaderData(1, Qt::Horizontal, "First Name");
        queryModel->setHeaderData(2, Qt::Horizontal, "Last Name");
        queryModel->setHeaderData(3, Qt::Horizontal, "Position");
        queryModel->setHeaderData(4, Qt::Horizontal, "Salary");
        queryModel->setHeaderData(5, Qt::Horizontal, "Experience");
        
        ui->tableView->setModel(queryModel);
        ui->tableView->resizeColumnsToContents();
        
        ui->statusbar->showMessage(title + QString(" (found: %1)").arg(queryModel->rowCount()));
    } else {
        QMessageBox::critical(this, "Query Error", "Failed to execute query: " + sqlQuery.lastError().text());
    }
}
