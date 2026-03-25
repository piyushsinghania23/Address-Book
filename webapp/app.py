from __future__ import annotations

import argparse
import re
import sqlite3
from datetime import date, datetime
from pathlib import Path
from typing import Dict, Optional

from flask import Flask, flash, g, redirect, render_template, request, url_for


BASE_DIR = Path(__file__).resolve().parent
DEFAULT_DB_PATH = BASE_DIR / "contacts.sqlite"
EMAIL_PATTERN = re.compile(r"^[A-Z0-9._%+-]+@[A-Z0-9.-]+\.[A-Z]{2,}$", re.IGNORECASE)
MOBILE_PATTERN = re.compile(r"^\+?[0-9][0-9\-\s]{6,19}$")


def create_app(database_path: str | Path = DEFAULT_DB_PATH) -> Flask:
    app = Flask(__name__)
    app.config["SECRET_KEY"] = "addressbook-dev-secret"
    app.config["DATABASE"] = str(database_path)

    @app.before_request
    def before_request() -> None:
        g.db = get_db(app.config["DATABASE"])
        initialize_schema(g.db)

    @app.teardown_request
    def teardown_request(exception: Optional[BaseException]) -> None:
        db = g.pop("db", None)
        if db is not None:
            db.close()

    @app.route("/")
    def index():
        contacts = fetch_contacts(g.db)
        empty_contact = {"name": "", "mobile": "", "email": "", "birthday": ""}
        return render_template("index.html", contacts=contacts, form_contact=empty_contact, form_mode="add", editing_id=None)

    @app.route("/add", methods=["POST"])
    def add_contact():
        form_contact = extract_contact_from_form(request.form)
        error = validate_contact(form_contact)
        if error:
            flash(error, "error")
            contacts = fetch_contacts(g.db)
            return render_template("index.html", contacts=contacts, form_contact=form_contact, form_mode="add", editing_id=None), 400

        g.db.execute(
            "INSERT INTO contacts (name, mobile, email, birthday) VALUES (?, ?, ?, ?)",
            (form_contact["name"], form_contact["mobile"], form_contact["email"], form_contact["birthday"]),
        )
        g.db.commit()
        flash("Contact added successfully.", "success")
        return redirect(url_for("index"))

    @app.route("/edit/<int:contact_id>", methods=["GET", "POST"])
    def edit_contact(contact_id: int):
        existing = fetch_contact(g.db, contact_id)
        if existing is None:
            flash("Selected contact was not found.", "error")
            return redirect(url_for("index"))

        if request.method == "POST":
            form_contact = extract_contact_from_form(request.form)
            error = validate_contact(form_contact)
            if error:
                flash(error, "error")
                contacts = fetch_contacts(g.db)
                return (
                    render_template(
                        "index.html",
                        contacts=contacts,
                        form_contact=form_contact,
                        form_mode="edit",
                        editing_id=contact_id,
                    ),
                    400,
                )

            g.db.execute(
                "UPDATE contacts SET name = ?, mobile = ?, email = ?, birthday = ? WHERE id = ?",
                (form_contact["name"], form_contact["mobile"], form_contact["email"], form_contact["birthday"], contact_id),
            )
            g.db.commit()
            flash("Contact updated successfully.", "success")
            return redirect(url_for("index"))

        contacts = fetch_contacts(g.db)
        form_contact = {
            "name": existing["name"],
            "mobile": existing["mobile"],
            "email": existing["email"],
            "birthday": existing["birthday"],
        }
        return render_template("index.html", contacts=contacts, form_contact=form_contact, form_mode="edit", editing_id=contact_id)

    @app.route("/delete/<int:contact_id>", methods=["POST"])
    def delete_contact(contact_id: int):
        cursor = g.db.execute("DELETE FROM contacts WHERE id = ?", (contact_id,))
        g.db.commit()
        if cursor.rowcount == 0:
            flash("Selected contact was not found.", "error")
        else:
            flash("Contact deleted successfully.", "success")
        return redirect(url_for("index"))

    return app


def get_db(database_path: str) -> sqlite3.Connection:
    db_path = Path(database_path)
    db_path.parent.mkdir(parents=True, exist_ok=True)
    connection = sqlite3.connect(db_path)
    connection.row_factory = sqlite3.Row
    return connection


def initialize_schema(connection: sqlite3.Connection) -> None:
    connection.execute(
        """
        CREATE TABLE IF NOT EXISTS contacts (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            mobile TEXT NOT NULL,
            email TEXT NOT NULL,
            birthday TEXT NOT NULL
        )
        """
    )
    connection.commit()


def fetch_contacts(connection: sqlite3.Connection) -> list[sqlite3.Row]:
    cursor = connection.execute(
        "SELECT id, name, mobile, email, birthday FROM contacts ORDER BY LOWER(name), LOWER(email), id"
    )
    return cursor.fetchall()


def fetch_contact(connection: sqlite3.Connection, contact_id: int) -> Optional[sqlite3.Row]:
    cursor = connection.execute(
        "SELECT id, name, mobile, email, birthday FROM contacts WHERE id = ?",
        (contact_id,),
    )
    return cursor.fetchone()


def extract_contact_from_form(form) -> Dict[str, str]:
    return {
        "name": form.get("name", "").strip(),
        "mobile": form.get("mobile", "").strip(),
        "email": form.get("email", "").strip(),
        "birthday": form.get("birthday", "").strip(),
    }


def validate_contact(contact: Dict[str, str]) -> Optional[str]:
    if not contact["name"]:
        return "Name is required."

    if not MOBILE_PATTERN.match(contact["mobile"]):
        return "Mobile number must contain 7 to 20 digits and may include spaces, dashes, or a leading plus sign."

    if not EMAIL_PATTERN.match(contact["email"]):
        return "Email address is not valid."

    try:
        birthday = datetime.strptime(contact["birthday"], "%Y-%m-%d").date()
    except ValueError:
        return "Birthday must be a valid date."

    if birthday > date.today():
        return "Birthday cannot be in the future."

    return None


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Run the address book Flask web app.")
    parser.add_argument("--host", default="127.0.0.1", help="Host interface to bind to.")
    parser.add_argument("--port", type=int, default=5001, help="Port to run the web server on.")
    parser.add_argument("--db", default=str(DEFAULT_DB_PATH), help="Path to the SQLite database file.")
    parser.add_argument("--debug", action="store_true", help="Run Flask in debug mode.")
    return parser.parse_args()


if __name__ == "__main__":
    args = parse_args()
    app = create_app(args.db)
    app.run(host=args.host, port=args.port, debug=args.debug)
