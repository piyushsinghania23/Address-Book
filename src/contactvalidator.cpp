#include "contactvalidator.h"

#include <QDate>
#include <QRegularExpression>

bool ContactValidator::isNameValid(const QString &name)
{
    return !name.trimmed().isEmpty();
}

bool ContactValidator::isMobileValid(const QString &mobile)
{
    static const QRegularExpression pattern(QStringLiteral("^\\+?[0-9][0-9\\-\\s]{6,19}$"));
    return pattern.match(mobile.trimmed()).hasMatch();
}

bool ContactValidator::isEmailValid(const QString &email)
{
    static const QRegularExpression pattern(
        QStringLiteral("^[A-Z0-9._%+-]+@[A-Z0-9.-]+\\.[A-Z]{2,}$"),
        QRegularExpression::CaseInsensitiveOption);
    return pattern.match(email.trimmed()).hasMatch();
}

bool ContactValidator::isBirthdayValid(const QDate &birthday)
{
    return birthday.isValid() && birthday <= QDate::currentDate();
}

QString ContactValidator::validationError(const Contact &contact)
{
    if (!isNameValid(contact.name)) {
        return QStringLiteral("Name is required.");
    }

    if (!isMobileValid(contact.mobile)) {
        return QStringLiteral("Mobile number must contain 7 to 20 digits and may include spaces, dashes, or a leading plus sign.");
    }

    if (!isEmailValid(contact.email)) {
        return QStringLiteral("Email address is not valid.");
    }

    if (!isBirthdayValid(contact.birthday)) {
        return QStringLiteral("Birthday must be a valid date that is not in the future.");
    }

    return QString();
}
