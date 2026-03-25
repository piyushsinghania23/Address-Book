#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "contactrepository.h"

class ContactModel;
class QLabel;
class QPushButton;
class QTableView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void addContact();
    void editSelectedContact();
    void deleteSelectedContact();
    void updateSelectionState();

private:
    bool loadContacts();
    void showError(const QString &message);

    ContactRepository m_repository;
    ContactModel *m_model;
    QTableView *m_tableView;
    QPushButton *m_editButton;
    QPushButton *m_deleteButton;
    QLabel *m_statusLabel;
};

#endif // MAINWINDOW_H
