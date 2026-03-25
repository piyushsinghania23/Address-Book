#include "contactdialog.h"
#include "contactvalidator.h"

#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>

ContactDialog::ContactDialog(QWidget *parent)
    : QDialog(parent)
    , m_nameEdit(new QLineEdit(this))
    , m_mobileEdit(new QLineEdit(this))
    , m_emailEdit(new QLineEdit(this))
    , m_birthdayEdit(new QDateEdit(this))
    , m_errorLabel(new QLabel(this))
    , m_contactId(-1)
{
    setWindowTitle(QStringLiteral("Contact"));
    resize(360, 0);

    m_nameEdit->setPlaceholderText(QStringLiteral("Jane Doe"));
    m_mobileEdit->setPlaceholderText(QStringLiteral("+91 9876543210"));
    m_emailEdit->setPlaceholderText(QStringLiteral("jane@example.com"));

    m_birthdayEdit->setCalendarPopup(true);
    m_birthdayEdit->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    m_birthdayEdit->setDate(QDate::currentDate());
    m_birthdayEdit->setMaximumDate(QDate::currentDate());

    m_errorLabel->setWordWrap(true);
    m_errorLabel->setStyleSheet(QStringLiteral("color: #b00020;"));

    auto *formLayout = new QFormLayout;
    formLayout->addRow(QStringLiteral("Name"), m_nameEdit);
    formLayout->addRow(QStringLiteral("Mobile"), m_mobileEdit);
    formLayout->addRow(QStringLiteral("Email address"), m_emailEdit);
    formLayout->addRow(QStringLiteral("Birthday"), m_birthdayEdit);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &ContactDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &ContactDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(formLayout);
    layout->addWidget(m_errorLabel);
    layout->addWidget(buttonBox);
}

void ContactDialog::setContact(const Contact &contact)
{
    m_contactId = contact.id;
    m_nameEdit->setText(contact.name);
    m_mobileEdit->setText(contact.mobile);
    m_emailEdit->setText(contact.email);
    m_birthdayEdit->setDate(contact.birthday.isValid() ? contact.birthday : QDate::currentDate());
    m_errorLabel->clear();
}

Contact ContactDialog::contact() const
{
    Contact contact;
    contact.id = m_contactId;
    contact.name = m_nameEdit->text();
    contact.mobile = m_mobileEdit->text();
    contact.email = m_emailEdit->text();
    contact.birthday = m_birthdayEdit->date();
    return contact;
}

void ContactDialog::accept()
{
    const Contact enteredContact = contact();
    const QString errorMessage = ContactValidator::validationError(enteredContact);

    if (!errorMessage.isEmpty()) {
        m_errorLabel->setText(errorMessage);
        return;
    }

    QDialog::accept();
}
