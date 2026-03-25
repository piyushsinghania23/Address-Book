#include "contactrepository.h"
#include "contactvalidator.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

ContactRepository::ContactRepository(const QString &databasePath, const QString &connectionName)
    : m_databasePath(databasePath)
    , m_connectionName(connectionName)
{
}

ContactRepository::~ContactRepository()
{
    if (m_database.isValid()) {
        m_database.close();
    }

    if (QSqlDatabase::contains(m_connectionName)) {
        m_database = QSqlDatabase();
        QSqlDatabase::removeDatabase(m_connectionName);
    }
}

bool ContactRepository::open(QString *errorMessage)
{
    if (QSqlDatabase::contains(m_connectionName)) {
        m_database = QSqlDatabase::database(m_connectionName);
    } else {
        m_database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
        m_database.setDatabaseName(m_databasePath);
    }

    if (!m_database.open()) {
        return setError(errorMessage, m_database.lastError().text());
    }

    return initializeSchema(errorMessage);
}

QList<Contact> ContactRepository::fetchAll(QString *errorMessage) const
{
    QList<Contact> contacts;
    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "SELECT id, name, mobile, email, birthday "
        "FROM contacts "
        "ORDER BY LOWER(name), LOWER(email), id"));

    if (!query.exec()) {
        setError(errorMessage, query.lastError().text());
        return contacts;
    }

    while (query.next()) {
        Contact contact;
        contact.id = query.value(0).toInt();
        contact.name = query.value(1).toString();
        contact.mobile = query.value(2).toString();
        contact.email = query.value(3).toString();
        contact.birthday = QDate::fromString(query.value(4).toString(), Qt::ISODate);
        contacts.append(contact);
    }

    return contacts;
}

bool ContactRepository::addContact(Contact *contact, QString *errorMessage)
{
    const QString validationMessage = ContactValidator::validationError(*contact);
    if (!validationMessage.isEmpty()) {
        return setError(errorMessage, validationMessage);
    }

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "INSERT INTO contacts (name, mobile, email, birthday) "
        "VALUES (:name, :mobile, :email, :birthday)"));
    query.bindValue(QStringLiteral(":name"), contact->name.trimmed());
    query.bindValue(QStringLiteral(":mobile"), contact->mobile.trimmed());
    query.bindValue(QStringLiteral(":email"), contact->email.trimmed());
    query.bindValue(QStringLiteral(":birthday"), contact->birthday.toString(Qt::ISODate));

    if (!query.exec()) {
        return setError(errorMessage, query.lastError().text());
    }

    contact->id = query.lastInsertId().toInt();
    return true;
}

bool ContactRepository::updateContact(const Contact &contact, QString *errorMessage)
{
    const QString validationMessage = ContactValidator::validationError(contact);
    if (!validationMessage.isEmpty()) {
        return setError(errorMessage, validationMessage);
    }

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "UPDATE contacts "
        "SET name = :name, mobile = :mobile, email = :email, birthday = :birthday "
        "WHERE id = :id"));
    query.bindValue(QStringLiteral(":id"), contact.id);
    query.bindValue(QStringLiteral(":name"), contact.name.trimmed());
    query.bindValue(QStringLiteral(":mobile"), contact.mobile.trimmed());
    query.bindValue(QStringLiteral(":email"), contact.email.trimmed());
    query.bindValue(QStringLiteral(":birthday"), contact.birthday.toString(Qt::ISODate));

    if (!query.exec()) {
        return setError(errorMessage, query.lastError().text());
    }

    return query.numRowsAffected() == 1;
}

bool ContactRepository::deleteContact(int contactId, QString *errorMessage)
{
    QSqlQuery query(m_database);
    query.prepare(QStringLiteral("DELETE FROM contacts WHERE id = :id"));
    query.bindValue(QStringLiteral(":id"), contactId);

    if (!query.exec()) {
        return setError(errorMessage, query.lastError().text());
    }

    return query.numRowsAffected() == 1;
}

bool ContactRepository::initializeSchema(QString *errorMessage)
{
    QSqlQuery query(m_database);
    const QString createStatement =
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS contacts ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "name TEXT NOT NULL, "
            "mobile TEXT NOT NULL, "
            "email TEXT NOT NULL, "
            "birthday TEXT NOT NULL"
            ")");

    if (!query.exec(createStatement)) {
        return setError(errorMessage, query.lastError().text());
    }

    return true;
}

bool ContactRepository::setError(QString *errorMessage, const QString &message) const
{
    if (errorMessage) {
        *errorMessage = message;
    }

    return false;
}
