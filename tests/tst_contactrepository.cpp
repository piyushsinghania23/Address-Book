#include <QtTest>

#include "../src/contactrepository.h"
#include "../src/contactvalidator.h"

class ContactRepositoryTest : public QObject
{
    Q_OBJECT

private slots:
    void addAndFetchContact();
    void updateContact();
    void rejectInvalidContact();
    void deleteContact();
};

void ContactRepositoryTest::addAndFetchContact()
{
    ContactRepository repository(QStringLiteral(":memory:"), QStringLiteral("repo-add-fetch"));
    QVERIFY2(repository.open(), "Repository should open an in-memory SQLite database.");

    Contact contact;
    contact.name = QStringLiteral("Alice Doe");
    contact.mobile = QStringLiteral("+1 5551234567");
    contact.email = QStringLiteral("alice@example.com");
    contact.birthday = QDate(1995, 3, 20);

    QString errorMessage;
    QVERIFY2(repository.addContact(&contact, &errorMessage), qPrintable(errorMessage));
    QVERIFY(contact.id > 0);

    const QList<Contact> contacts = repository.fetchAll(&errorMessage);
    QVERIFY2(errorMessage.isEmpty(), qPrintable(errorMessage));
    QCOMPARE(contacts.size(), 1);
    QCOMPARE(contacts.first().name, QStringLiteral("Alice Doe"));
}

void ContactRepositoryTest::updateContact()
{
    ContactRepository repository(QStringLiteral(":memory:"), QStringLiteral("repo-update"));
    QVERIFY(repository.open());

    Contact contact;
    contact.name = QStringLiteral("Bob");
    contact.mobile = QStringLiteral("+44 7700 900123");
    contact.email = QStringLiteral("bob@example.org");
    contact.birthday = QDate(1990, 1, 1);

    QVERIFY(repository.addContact(&contact));
    contact.email = QStringLiteral("bob.updated@example.org");

    QString errorMessage;
    QVERIFY2(repository.updateContact(contact, &errorMessage), qPrintable(errorMessage));

    const QList<Contact> contacts = repository.fetchAll(&errorMessage);
    QVERIFY2(errorMessage.isEmpty(), qPrintable(errorMessage));
    QCOMPARE(contacts.first().email, QStringLiteral("bob.updated@example.org"));
}

void ContactRepositoryTest::rejectInvalidContact()
{
    ContactRepository repository(QStringLiteral(":memory:"), QStringLiteral("repo-invalid"));
    QVERIFY(repository.open());

    Contact contact;
    contact.name = QStringLiteral("Charlie");
    contact.mobile = QStringLiteral("12");
    contact.email = QStringLiteral("not-an-email");
    contact.birthday = QDate::currentDate().addDays(1);

    QString errorMessage;
    QVERIFY(!repository.addContact(&contact, &errorMessage));
    QVERIFY(!errorMessage.isEmpty());
}

void ContactRepositoryTest::deleteContact()
{
    ContactRepository repository(QStringLiteral(":memory:"), QStringLiteral("repo-delete"));
    QVERIFY(repository.open());

    Contact contact;
    contact.name = QStringLiteral("Dana");
    contact.mobile = QStringLiteral("+91 9999999999");
    contact.email = QStringLiteral("dana@example.net");
    contact.birthday = QDate(1988, 11, 5);

    QVERIFY(repository.addContact(&contact));

    QString errorMessage;
    QVERIFY2(repository.deleteContact(contact.id, &errorMessage), qPrintable(errorMessage));
    QCOMPARE(repository.fetchAll(&errorMessage).size(), 0);
    QVERIFY2(errorMessage.isEmpty(), qPrintable(errorMessage));
}

QTEST_APPLESS_MAIN(ContactRepositoryTest)

#include "tst_contactrepository.moc"
