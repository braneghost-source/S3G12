/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTableView *tableView;
    QHBoxLayout *horizontalLayout;
    QPushButton *addButton;
    QPushButton *deleteButton;
    QPushButton *viewAllButton;
    QPushButton *viewSortedButton;
    QPushButton *query1Button;
    QPushButton *query2Button;
    QPushButton *clearButton;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        tableView = new QTableView(centralwidget);
        tableView->setObjectName(QString::fromUtf8("tableView"));

        verticalLayout->addWidget(tableView);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        addButton = new QPushButton(centralwidget);
        addButton->setObjectName(QString::fromUtf8("addButton"));

        horizontalLayout->addWidget(addButton);

        deleteButton = new QPushButton(centralwidget);
        deleteButton->setObjectName(QString::fromUtf8("deleteButton"));

        horizontalLayout->addWidget(deleteButton);

        viewAllButton = new QPushButton(centralwidget);
        viewAllButton->setObjectName(QString::fromUtf8("viewAllButton"));

        horizontalLayout->addWidget(viewAllButton);

        viewSortedButton = new QPushButton(centralwidget);
        viewSortedButton->setObjectName(QString::fromUtf8("viewSortedButton"));

        horizontalLayout->addWidget(viewSortedButton);

        query1Button = new QPushButton(centralwidget);
        query1Button->setObjectName(QString::fromUtf8("query1Button"));

        horizontalLayout->addWidget(query1Button);

        query2Button = new QPushButton(centralwidget);
        query2Button->setObjectName(QString::fromUtf8("query2Button"));

        horizontalLayout->addWidget(query2Button);

        clearButton = new QPushButton(centralwidget);
        clearButton->setObjectName(QString::fromUtf8("clearButton"));

        horizontalLayout->addWidget(clearButton);


        verticalLayout->addLayout(horizontalLayout);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Employee Database", nullptr));
        addButton->setText(QCoreApplication::translate("MainWindow", "Add Record", nullptr));
        deleteButton->setText(QCoreApplication::translate("MainWindow", "Delete Record", nullptr));
        viewAllButton->setText(QCoreApplication::translate("MainWindow", "View All", nullptr));
        viewSortedButton->setText(QCoreApplication::translate("MainWindow", "View Sorted", nullptr));
        query1Button->setText(QCoreApplication::translate("MainWindow", "Query 1", nullptr));
        query2Button->setText(QCoreApplication::translate("MainWindow", "Query 2", nullptr));
        clearButton->setText(QCoreApplication::translate("MainWindow", "Clear", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
