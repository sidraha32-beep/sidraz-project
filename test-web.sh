#!/usr/bin/env bash
set -e
python -m py_compile server.py
python - <<'PY'
from server import calculate
r = calculate({"courses":[
    {"name":"Microeconomics","grade":85,"credits":7.5},
    {"name":"International Business","grade":92,"credits":7.5}
]})
assert r["weighted_average"] == 88.5, r
assert r["estimated_gpa"] == 3.5, r
print("Web calculation test passed.")
PY
