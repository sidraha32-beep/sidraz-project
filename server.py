"""Small standard-library web server for the Smart Student Grade Calculator."""
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
from urllib.parse import urlparse
import json

ROOT = Path(__file__).parent
STATIC = ROOT / "static"

def calculate(data):
    courses = data.get("courses", [])
    if not courses:
        raise ValueError("Add at least one course.")
    total_credits = sum(float(c["credits"]) for c in courses)
    if total_credits <= 0:
        raise ValueError("Total credits must be greater than zero.")
    weighted = sum(float(c["grade"]) * float(c["credits"]) for c in courses)
    average = weighted / total_credits
    def gpa(grade):
        return 4.0 if grade >= 90 else 3.0 if grade >= 80 else 2.0 if grade >= 70 else 1.0 if grade >= 60 else 0.0
    weighted_gpa = sum(gpa(float(c["grade"])) * float(c["credits"]) for c in courses) / total_credits
    results = []
    for c in courses:
        grade = float(c["grade"])
        results.append({
            "name": str(c["name"]),
            "grade": grade,
            "credits": float(c["credits"]),
            "letter": "A" if grade >= 90 else "B" if grade >= 80 else "C" if grade >= 70 else "D" if grade >= 60 else "F",
            "status": "PASS" if grade >= 60 else "FAIL"
        })
    return {"courses": results, "weighted_average": round(average, 2),
            "estimated_gpa": round(weighted_gpa, 2),
            "overall_status": "PASS" if average >= 60 else "BELOW PASS MARK"}

class Handler(BaseHTTPRequestHandler):
    def send_bytes(self, status, content, content_type):
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(content)))
        self.end_headers()
        self.wfile.write(content)

    def do_GET(self):
        path = urlparse(self.path).path
        if path == "/":
            file_path, content_type = STATIC / "index.html", "text/html; charset=utf-8"
        elif path == "/style.css":
            file_path, content_type = STATIC / "style.css", "text/css; charset=utf-8"
        elif path == "/app.js":
            file_path, content_type = STATIC / "app.js", "text/javascript; charset=utf-8"
        else:
            self.send_bytes(404, b"Not found", "text/plain")
            return
        self.send_bytes(200, file_path.read_bytes(), content_type)

    def do_POST(self):
        if urlparse(self.path).path != "/calculate":
            self.send_bytes(404, b'{"error":"Not found"}', "application/json")
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
            data = json.loads(self.rfile.read(length))
            result = calculate(data)
            body = json.dumps(result).encode()
            self.send_bytes(200, body, "application/json")
        except (ValueError, KeyError, TypeError, json.JSONDecodeError) as exc:
            body = json.dumps({"error": str(exc)}).encode()
            self.send_bytes(400, body, "application/json")

if __name__ == "__main__":
    print("Smart Student Grade Calculator running at http://localhost:8000")
    HTTPServer(("127.0.0.1", 8000), Handler).serve_forever()
