# Smart Student Grade Calculator

A beginner-friendly grade calculator with a C command-line program and a small Python/HTML web demo.

## Requirements
- Python 3.9+
- GCC (only needed to compile `grade.c`)
- Docker is optional

## Run the website on Windows
Open PowerShell in this project folder and run:

```powershell
python server.py
```

Then open http://localhost:8000 in your browser. Stop the server with Ctrl+C.

## Compile and run the C program
```powershell
gcc -std=c11 -Wall -Wextra grade.c -o grade.exe -lm
.\grade.exe
```

Run these commands from the folder that contains `grade.c`.

## Grading assumptions
The demo uses a 60% pass mark and a simple example GPA mapping:
90+=4.0, 80–89.99=3.0, 70–79.99=2.0, 60–69.99=1.0, below 60=0.0.
These are placeholders. Replace them with the relevant institution's official rules.

## Project files
- `grade.c`: interactive C calculator.
- `server.py`: Python HTTP server and calculation API.
- `static/`: website interface.
- `test.sh`, `test-web.sh`: simple checks.
- `docker-compose.yml`, `Dockerfile`: optional container setup.
- `.github/workflows/`: GitHub Actions checks.
- `Job.yaml`, `CronJob.yaml`: optional Kubernetes examples.
