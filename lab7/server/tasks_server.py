#!/usr/bin/env python3
# Сервер списка задач для лабораторной работы №7.
# Запуск: python3 tasks_server.py [порт]

import json
import sqlite3
import sys
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlparse

DB_PATH = Path(__file__).with_name("tasks.db")


def connect_db():
    connection = sqlite3.connect(DB_PATH)
    connection.row_factory = sqlite3.Row
    return connection


def init_db():
    with connect_db() as db:
        db.execute(
            "CREATE TABLE IF NOT EXISTS tasks ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "text TEXT NOT NULL,"
            "done INTEGER NOT NULL DEFAULT 0)"
        )


def read_tasks():
    with connect_db() as db:
        rows = db.execute("SELECT id, text, done FROM tasks ORDER BY id").fetchall()
    return [{"id": row["id"], "text": row["text"], "done": bool(row["done"])}
            for row in rows]


class TaskHandler(BaseHTTPRequestHandler):
    def send_json(self, status, payload):
        body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def send_empty(self, status):
        self.send_response(status)
        self.send_header("Content-Length", "0")
        self.end_headers()

    def read_json(self):
        length = int(self.headers.get("Content-Length", "0"))
        if length == 0:
            return {}
        try:
            return json.loads(self.rfile.read(length).decode("utf-8"))
        except (UnicodeDecodeError, json.JSONDecodeError):
            return None

    def task_id(self, path):
        try:
            return int(path.rsplit("/", 1)[-1])
        except ValueError:
            return None

    def do_GET(self):
        path = urlparse(self.path).path
        if path == "/tasks":
            self.send_json(200, read_tasks())
        else:
            self.send_error(404)

    def do_POST(self):
        path = urlparse(self.path).path
        if path != "/tasks":
            self.send_error(404)
            return

        data = self.read_json()
        if data is None:
            self.send_json(400, {"error": "invalid json"})
            return

        text = str(data.get("text", "")).strip()
        if not text:
            self.send_json(400, {"error": "text is required"})
            return

        with connect_db() as db:
            cursor = db.execute(
                "INSERT INTO tasks (text, done) VALUES (?, 0)", (text,))
            task_id = cursor.lastrowid

        self.send_json(201, {"id": task_id, "text": text, "done": False})

    def do_PATCH(self):
        path = urlparse(self.path).path
        task_id = self.task_id(path)
        if not path.startswith("/tasks/") or task_id is None:
            self.send_error(404)
            return

        data = self.read_json()
        if data is None:
            self.send_json(400, {"error": "invalid json"})
            return

        with connect_db() as db:
            row = db.execute(
                "SELECT id, text, done FROM tasks WHERE id = ?",
                (task_id,)).fetchone()
            if row is None:
                self.send_error(404)
                return

            text = row["text"]
            if "text" in data:
                text = str(data["text"]).strip()
                if not text:
                    self.send_json(400, {"error": "text is required"})
                    return

            done = bool(data.get("done", row["done"]))
            db.execute("UPDATE tasks SET text = ?, done = ? WHERE id = ?",
                       (text, int(done), task_id))

        self.send_json(200, {"id": task_id, "text": text, "done": done})

    def do_DELETE(self):
        path = urlparse(self.path).path
        if path == "/tasks/done":
            with connect_db() as db:
                db.execute("DELETE FROM tasks WHERE done = 1")
            self.send_empty(204)
            return

        task_id = self.task_id(path)
        if not path.startswith("/tasks/") or task_id is None:
            self.send_error(404)
            return

        with connect_db() as db:
            cursor = db.execute("DELETE FROM tasks WHERE id = ?", (task_id,))
            deleted = cursor.rowcount

        if deleted == 0:
            self.send_error(404)
        else:
            self.send_empty(204)

    def log_message(self, format, *args):
        sys.stderr.write("%s - %s\n" % (self.address_string(), format % args))


def main():
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 8080
    init_db()
    server = ThreadingHTTPServer(("0.0.0.0", port), TaskHandler)
    print("Сервер задач: http://0.0.0.0:%d" % port)
    print("База данных: %s" % DB_PATH)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        server.server_close()


if __name__ == "__main__":
    main()
