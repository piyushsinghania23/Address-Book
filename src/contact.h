#ifndef CONTACT_H
#define CONTACT_H

#include <QDate>
#include <QString>

struct Contact {
    int id = -1;
    QString name;
    QString mobile;
    QString email;
    QDate birthday;
};

#endif // CONTACT_H
