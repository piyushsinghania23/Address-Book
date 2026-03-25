#include "contactmodel.h"

#include <QLocale>

ContactModel::ContactModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int ContactModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }

    return m_contacts.size();
}

int ContactModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }

    return ColumnCount;
}

QVariant ContactModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_contacts.size()) {
        return QVariant();
    }

    const Contact &contact = m_contacts.at(index.row());
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case NameColumn:
            return contact.name;
        case MobileColumn:
            return contact.mobile;
        case EmailColumn:
            return contact.email;
        case BirthdayColumn:
            return QLocale().toString(contact.birthday, QLocale::ShortFormat);
        default:
            return QVariant();
        }
    }

    return QVariant();
}

QVariant ContactModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) {
        return QAbstractTableModel::headerData(section, orientation, role);
    }

    switch (section) {
    case NameColumn:
        return QStringLiteral("Name");
    case MobileColumn:
        return QStringLiteral("Mobile");
    case EmailColumn:
        return QStringLiteral("Email address");
    case BirthdayColumn:
        return QStringLiteral("Birthday");
    default:
        return QVariant();
    }
}

void ContactModel::setContacts(const QList<Contact> &contacts)
{
    beginResetModel();
    m_contacts = contacts;
    endResetModel();
}

Contact ContactModel::contactAt(int row) const
{
    if (row < 0 || row >= m_contacts.size()) {
        return Contact();
    }

    return m_contacts.at(row);
}
