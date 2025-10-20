#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QSqlTableModel;
class QSortFilterProxyModel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_deleteButton_clicked();
    void on_viewAllButton_clicked();
    void on_viewSortedButton_clicked();
    void on_query1Button_clicked();
    void on_query2Button_clicked();
    void on_clearButton_clicked();

private:
    Ui::MainWindow *ui;
    QSqlTableModel *model;
    QSortFilterProxyModel *proxyModel;
    
    void setupModel();
    void refreshView();
    void executeCustomQuery(const QString &query, const QString &title);
};
#endif // MAINWINDOW_H