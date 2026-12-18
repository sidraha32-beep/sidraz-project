
"""Web server for the Smart Student Grade Calculator."""

from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
from urllib.parse import urlparse, unquote
import json
import mimetypes

ROOT = Path(__file__).resolve().parent
STATIC = ROOT / "static"


def calculate(data):
    courses = data.get("courses", [])

    if not courses:
        raise ValueError("Add at least one course.")

    total_credits = sum(float(c["credits"]) for c in courses)

    if total_credits <= 0:
        raise ValueError("Total credits must be greater than zero.")

    weighted = sum(
        float(c["grade"]) * float(c["credits"])
        for c in courses
    )

    average = weighted / total_credits

    def gpa(grade):
        if grade >= 90:
            return 4.0
        elif grade >= 80:
            return 3.0
        elif grade >= 70:
            return 2.0
        elif grade >= 60:
            return 1.0
        return 0.0

    weighted_gpa = sum(
        gpa(float(c["grade"])) * float(c["credits"])
        for c in courses
    ) / total_credits

    results = []

    for c in courses:
        grade = float(c["grade"])
        credits = float(c["credits"])

        if not 0 <= grade <= 100:
            raise ValueError("Grades must be between 0 and 100.")

        if credits <= 0:
            raise ValueError("Credits must be greater than zero.")

        results.append({
            "name": str(c["name"]),
            "grade": grade,
            "credits": credits,
            "letter": (
                "A" if grade >= 90 else
                "B" if grade >= 80 else
                "C" if grade >= 70 else
                "D" if grade >= 60 else "F"
            ),
            "status": "PASS" if grade >= 60 else "FAIL"
        })

    return {
        "courses": results,
        "weighted_average": round(average, 2),
        "estimated_gpa": round(weighted_gpa, 2),
        "overall_status": (
            "PASS" if average >= 60 else "BELOW PASS MARK"
        )
    }


class Handler(BaseHTTPRequestHandler):

    def send_bytes(self, status, content, content_type):
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(content)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(content)

    def do_GET(self):
        path = unquote(urlparse(self.path).path)

        if path == "/favicon.ico":
            self.send_bytes(204, b"", "image/x-icon")
            return

        if path == "/":
            file_path = STATIC / "index.html"

        elif path == "/style.css":
            file_path = STATIC / "style.css"

        elif path == "/app.js":
            file_path = STATIC / "app.js"

        elif path == "/script.js":
            file_path = STATIC / "script.js"

        elif path.startswith("/static/"):
            relative_path = path[len("/static/"):]

            file_path = (STATIC / relative_path).resolve()

            try:
                file_path.relative_to(STATIC.resolve())
            except ValueError:
                self.send_bytes(403, b"Forbidden", "text/plain")
                return

        else:
            self.send_bytes(404, b"Page not found", "text/plain")
            return

        if not file_path.is_file():
            self.send_bytes(404, b"File not found: " + path.encode(), "text/plain")
            return

        content_type, _ = mimetypes.guess_type(str(file_path))

        if content_type is None:
            content_type = "application/octet-stream"

        if content_type.startswith("text/") or content_type in (
            "application/javascript",
            "application/json"
        ):
            content_type += "; charset=utf-8"

        self.send_bytes(
            200,
            file_path.read_bytes(),
            content_type
        )

    def do_POST(self):
        if urlparse(self.path).path != "/calculate":
            self.send_bytes(
                404,
                b'{"error":"Not found"}',
                "application/json"
            )
            return

        try:
            length = int(self.headers.get("Content-Length", "0"))
            data = json.loads(self.rfile.read(length))

            result = calculate(data)

            body = json.dumps(result).encode("utf-8")

            self.send_bytes(
                200,
                body,
                "application/json; charset=utf-8"
            )

        except (
            ValueError,
            KeyError,
            TypeError,
            json.JSONDecodeError
        ) as exc:

            body = json.dumps({"error": str(exc)}).encode("utf-8")

            self.send_bytes(
                400,
                body,
                "application/json; charset=utf-8"
            )


if __name__ == "__main__":
    print("Smart Student Grade Calculator running at http://localhost:8000")

    server = HTTPServer(("127.0.0.1", 8000), Handler)

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nServer stopped.")
        server.server_close()
