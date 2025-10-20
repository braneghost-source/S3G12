#include "mainwindow.h"
#include <QApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QSqlQuery>

bool initDatabase()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("employees.db");
    
    if (!db.open()) {
        QMessageBox::critical(nullptr, "Error", "Cannot open database: " + db.lastError().text());
        return false;
    }
    
    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS employees ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "first_name TEXT NOT NULL, "
               "last_name TEXT NOT NULL, "
               "position TEXT NOT NULL, "
               "salary REAL NOT NULL, "
               "experience INTEGER NOT NULL)");
    
    return true;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    if (!initDatabase()) {
        return -1;
    }
    
    MainWindow w;
    w.show();
    
    return a.exec();
}