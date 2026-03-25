# Address Book Management

Simple Qt Widgets address book application built with C++ and `qmake`. It stores contacts in SQLite, lists them on startup, and supports adding, editing, and deleting contacts.

## Features

- Contact fields: name, mobile, email address, birthday
- Persistent storage with SQLite
- Startup view shows all saved contacts
- Modal add and edit dialog with validation
- Delete confirmation to prevent accidental removal
- Unit tests for repository CRUD and validation behavior
- GitHub Actions workflow for Debian/Ubuntu builds

## Tech Stack

- Qt Widgets
- Qt SQL with SQLite
- `qmake`
- Qt Test

## Project Layout

```text
.
|-- addressbook-management.pro
|-- src/
|   |-- src.pro
|   |-- mainwindow.*
|   |-- contactdialog.*
|   |-- contactmodel.*
|   |-- contactrepository.*
|   |-- contactvalidator.*
|   `-- contact.h
|-- tests/
|   |-- tests.pro
|   `-- tst_contactrepository.cpp
`-- .github/workflows/ci.yml
```

## Build On Debian GNU/Linux

Install dependencies:

```bash
sudo apt update
sudo apt install -y build-essential qtbase5-dev qtbase5-dev-tools libqt5sql5-sqlite
```

Generate Makefiles and build:

```bash
qmake addressbook-management.pro
make -j"$(nproc)"
```

Run the desktop application:

```bash
./src/addressbook-management
```

Run the test suite:

```bash
./tests/addressbook-tests
```

## Run The Flask Web App

Install the Python dependency:

```bash
python3 -m pip install -r requirements.txt
```

Start the web app on a custom port:

```bash
python3 webapp/app.py --host 127.0.0.1 --port 5001
```

You can change `5001` to any free port such as `8080`.

Use a custom SQLite file if you want the web app to keep its own data:

```bash
python3 webapp/app.py --port 8080 --db ./webapp/contacts.sqlite
```

## Data Storage

The Qt desktop application stores data in an SQLite database named `contacts.sqlite` under the Qt application data directory. On Debian this typically resolves to:

```text
~/.local/share/Assignment/AddressBookManagement/contacts.sqlite
```

The Flask app uses `webapp/contacts.sqlite` by default unless you pass `--db`.

## Validation Rules

- Name cannot be empty
- Mobile number allows digits, spaces, dashes, and an optional leading `+`
- Email address must match a standard email structure
- Birthday cannot be in the future

## UI Notes

- The main window lists all contacts in a table immediately on launch
- `Add` opens a blank form
- `Edit` opens the selected contact in the same form
- `Delete` asks for confirmation before removal
- Double-clicking a row opens the edit dialog

## CI

The repository includes a GitHub Actions workflow that builds the app and runs tests on Ubuntu.

## GitHub Publishing

To publish from a machine with GitHub access:

```bash
git init
git add .
git commit -m "Initial Qt address book application"
git remote add origin <your-github-repo-url>
git push -u origin main
```
