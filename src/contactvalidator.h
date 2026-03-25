#ifndef CONTACTVALIDATOR_H
#define CONTACTVALIDATOR_H

#include "contact.h"

#include <QString>

class ContactValidator
{
public:
    static bool isNameValid(const QString &name);
    static bool isMobileValid(const QString &mobile);
    static bool isEmailValid(const QString &email);
    static bool isBirthdayValid(const QDate &birthday);
    static QString validationError(const Contact &contact);
};

#endif // CONTACTVALIDATOR_H
