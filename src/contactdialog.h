#ifndef CONTACTDIALOG_H
#define CONTACTDIALOG_H

#include "contact.h"

#include <QDialog>

class QDateEdit;
class QDialogButtonBox;
class QLabel;
class QLineEdit;

class ContactDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ContactDialog(QWidget *parent = nullptr);

    void setContact(const Contact &contact);
    Contact contact() const;

protected:
    void accept() override;

private:
    QLineEdit *m_nameEdit;
    QLineEdit *m_mobileEdit;
    QLineEdit *m_emailEdit;
    QDateEdit *m_birthdayEdit;
    QLabel *m_errorLabel;
    int m_contactId;
};

#endif // CONTACTDIALOG_H
