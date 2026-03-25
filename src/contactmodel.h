#ifndef CONTACTMODEL_H
#define CONTACTMODEL_H

#include "contact.h"

#include <QAbstractTableModel>
#include <QList>

class ContactModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Column {
        NameColumn = 0,
        MobileColumn,
        EmailColumn,
        BirthdayColumn,
        ColumnCount
    };

    explicit ContactModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setContacts(const QList<Contact> &contacts);
    Contact contactAt(int row) const;

private:
    QList<Contact> m_contacts;
};

#endif // CONTACTMODEL_H
