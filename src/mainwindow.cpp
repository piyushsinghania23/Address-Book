#include "mainwindow.h"

#include "contactdialog.h"
#include "contactmodel.h"

#include <QDialog>
#include <QDir>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QItemSelectionModel>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStandardPaths>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>

namespace {
QString databasePath()
{
    QString dataDirectory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (dataDirectory.isEmpty()) {
        dataDirectory = QDir::homePath() + QStringLiteral("/.local/share/addressbook-management");
    }

    QDir().mkpath(dataDirectory);
    return dataDirectory + QStringLiteral("/contacts.sqlite");
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_repository(databasePath(), QStringLiteral("addressbook-main"))
    , m_model(new ContactModel(this))
    , m_tableView(new QTableView(this))
    , m_editButton(new QPushButton(QStringLiteral("Edit"), this))
    , m_deleteButton(new QPushButton(QStringLiteral("Delete"), this))
    , m_statusLabel(new QLabel(this))
{
    setWindowTitle(QStringLiteral("Address Book Management"));
    resize(820, 480);

    QString errorMessage;
    if (!m_repository.open(&errorMessage)) {
        showError(errorMessage.isEmpty() ? QStringLiteral("Could not open the contact database.") : errorMessage);
    }

    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(centralWidget);
    auto *buttonLayout = new QHBoxLayout;
    auto *addButton = new QPushButton(QStringLiteral("Add"), this);

    m_tableView->setModel(m_model);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_tableView->verticalHeader()->setVisible(false);

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    m_statusLabel->setText(QStringLiteral("Loading contacts..."));

    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(m_tableView);
    mainLayout->addWidget(m_statusLabel);

    setCentralWidget(centralWidget);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addContact);
    connect(m_editButton, &QPushButton::clicked, this, &MainWindow::editSelectedContact);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelectedContact);
    connect(m_tableView->selectionModel(), &QItemSelectionModel::selectionChanged, this, &MainWindow::updateSelectionState);
    connect(m_tableView, &QTableView::doubleClicked, this, [this]() {
        editSelectedContact();
    });

    loadContacts();
    updateSelectionState();
}

void MainWindow::addContact()
{
    ContactDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Add Contact"));

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Contact contact = dialog.contact();
    QString errorMessage;
    if (!m_repository.addContact(&contact, &errorMessage)) {
        showError(errorMessage);
        return;
    }

    loadContacts();
}

void MainWindow::editSelectedContact()
{
    const QModelIndex currentIndex = m_tableView->currentIndex();
    if (!currentIndex.isValid()) {
        return;
    }

    ContactDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Edit Contact"));
    dialog.setContact(m_model->contactAt(currentIndex.row()));

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    QString errorMessage;
    if (!m_repository.updateContact(dialog.contact(), &errorMessage)) {
        showError(errorMessage.isEmpty() ? QStringLiteral("Could not update the selected contact.") : errorMessage);
        return;
    }

    loadContacts();
}

void MainWindow::deleteSelectedContact()
{
    const QModelIndex currentIndex = m_tableView->currentIndex();
    if (!currentIndex.isValid()) {
        return;
    }

    const Contact contact = m_model->contactAt(currentIndex.row());
    const QMessageBox::StandardButton confirmation = QMessageBox::question(
        this,
        QStringLiteral("Delete Contact"),
        QStringLiteral("Delete \"%1\" from the address book?").arg(contact.name));

    if (confirmation != QMessageBox::Yes) {
        return;
    }

    QString errorMessage;
    if (!m_repository.deleteContact(contact.id, &errorMessage)) {
        showError(errorMessage.isEmpty() ? QStringLiteral("Could not delete the selected contact.") : errorMessage);
        return;
    }

    loadContacts();
}

void MainWindow::updateSelectionState()
{
    const bool hasSelection = m_tableView->selectionModel() && m_tableView->selectionModel()->hasSelection();
    m_editButton->setEnabled(hasSelection);
    m_deleteButton->setEnabled(hasSelection);
}

bool MainWindow::loadContacts()
{
    QString errorMessage;
    const QList<Contact> contacts = m_repository.fetchAll(&errorMessage);
    if (!errorMessage.isEmpty()) {
        showError(errorMessage);
        return false;
    }

    m_model->setContacts(contacts);
    m_statusLabel->setText(QStringLiteral("%1 contact(s) stored").arg(contacts.size()));

    if (!contacts.isEmpty()) {
        m_tableView->selectRow(0);
    }

    return true;
}

void MainWindow::showError(const QString &message)
{
    QMessageBox::critical(this, QStringLiteral("Address Book Error"), message);
}
