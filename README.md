# Address Book Management

Address Book Management is a small contact manager with two interfaces backed by SQLite:

- A Qt Widgets desktop app built with C++
- A lightweight Flask web app for browser-based access

Both experiences support creating, updating, listing, and deleting contacts while enforcing the same core validation rules.

## Highlights

- Store contacts with name, mobile number, email address, and birthday
- Persist data locally with SQLite
- Manage contacts from either a desktop UI or a simple web interface
- Validate input before saving invalid records
- Run automated tests for repository and validation behavior
- Use the included GitHub Actions workflow for Ubuntu-based CI

## Stack

- C++ with Qt Widgets and Qt SQL
- SQLite
- `qmake`
- Qt Test
- Python with Flask

## Repository Layout

```text
.
|-- .github/workflows/ci.yml
|-- addressbook-management.pro
|-- requirements.txt
|-- src/
|   |-- main.cpp
|   |-- mainwindow.*
|   |-- contactdialog.*
|   |-- contactmodel.*
|   |-- contactrepository.*
|   |-- contactvalidator.*
|   `-- contact.h
|-- tests/
|   |-- tests.pro
|   `-- tst_contactrepository.cpp
`-- webapp/
    |-- app.py
    `-- templates/
```

## Desktop App Setup

### Install dependencies on Debian or Ubuntu

```bash
sudo apt update
sudo apt install -y build-essential qtbase5-dev qtbase5-dev-tools libqt5sql5-sqlite
```

### Build

```bash
qmake addressbook-management.pro
make -j"$(nproc)"
```

### Run

```bash
./src/addressbook-management
```

### Run tests

```bash
./tests/addressbook-tests
```

## Web App Setup

Install Python dependencies:

```bash
python3 -m pip install -r requirements.txt
```

Start the Flask app:

```bash
python3 webapp/app.py --host 127.0.0.1 --port 5001
```

Open `http://127.0.0.1:5001` in your browser.

Use a different port or database file if needed:

```bash
python3 webapp/app.py --port 8080 --db ./webapp/contacts.sqlite
```

## Validation Rules

- Name is required
- Mobile numbers may contain digits, spaces, dashes, and an optional leading `+`
- Email addresses must match a standard format
- Birthdays must be valid dates and cannot be in the future

## Data Storage

The Qt desktop application stores its SQLite database in the Qt application data directory. On Debian-based systems, that is typically:

```text
~/.local/share/Assignment/AddressBookManagement/contacts.sqlite
```

The Flask app uses `webapp/contacts.sqlite` by default unless `--db` is provided.

## Continuous Integration

GitHub Actions builds the Qt project and runs the test suite on Ubuntu for pushes to `main` and for pull requests.

## GitHub-Friendly Notes

- Generated Python cache files and the local Flask SQLite database are ignored by Git
- The desktop binary and test binary are also excluded from version control
