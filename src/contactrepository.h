#ifndef CONTACTREPOSITORY_H
#define CONTACTREPOSITORY_H

#include "contact.h"

#include <QList>
#include <QSqlDatabase>
#include <QString>

class ContactRepository
{
public:
    ContactRepository(const QString &databasePath, const QString &connectionName);
    ~ContactRepository();

    bool open(QString *errorMessage = nullptr);
    QList<Contact> fetchAll(QString *errorMessage = nullptr) const;
    bool addContact(Contact *contact, QString *errorMessage = nullptr);
    bool updateContact(const Contact &contact, QString *errorMessage = nullptr);
    bool deleteContact(int contactId, QString *errorMessage = nullptr);

private:
    bool initializeSchema(QString *errorMessage);
    bool setError(QString *errorMessage, const QString &message) const;

    QString m_databasePath;
    QString m_connectionName;
    QSqlDatabase m_database;
};

#endif // CONTACTREPOSITORY_H
