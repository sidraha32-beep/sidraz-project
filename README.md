**Smart Student Grade Calculator**

### 1. Introduction to the Project

The **Smart Student Grade Calculator** is a beginner-level app designed to assist students with determining, evaluating, and analysing their academic performance. The project is built on two languages—C and Python—to show how the same logic can be written across different programming platforms. It includes an interactive console calculator developed using C and a rudimentary website built using Python, HTML, CSS, and JavaScript.

In short, the project helps with easier and quicker academic evaluation and showcases some basic programming concepts like variables, conditionals, mathematics, functions, user inputs, etc.

Through this project, students can calculate their grades, evaluate whether they have passed or failed, and compute GPA, provided the project is configured appropriately with passing criteria.

This project also serves as a learning project and can be suitable for people interested in getting hands-on experience in programming and applications.

### 2. Major Features

#### A. Calculating Grade
- Allows students to input all of their academic scores.
- Calculates the actual grade depending on the scores that students have entered.
- Uses some mathematical computations to get the final output.
- Produces the outputs in a well-defined manner.

#### B. Evaluation Pass/Fail
- It checks if students have passed or not depending on the grade.
- Uses a default percentage of 60% to calculate the outcome.
- Shows an appropriate message as a result.
- Allows the user to change the percentage threshold.

#### C. GPA Calculator
- Translates numerical grades to the corresponding GPA.
- It uses the simple 4.0 GPA scheme for this operation.
- Makes it easy to understand the link between grade percentages and GPA value.

#### D. Command Line Interface (C)
- Contains a calculator that interacts directly with the user in the terminal.
- Shows computed results after processing user-provided data.
- Covers some basic concepts of C programming.

#### E. Web-Based Interface
- Shows a web interface in a browser.
- Uses Python to run the web server.
- Uses HTML to develop the structure.
- Uses CSS to create a better user interface and layout.
- Uses JavaScript to add interaction and dynamics to the web application.

#### F. Automation Testing
- Contains scripts that perform automation tests on the web application and the C application.
- Uses GitHub Actions for automation.

#### G. Docker Integration
- Contains Dockerfiles that help with containerization.
- Enables running the application in a containerised environment.
- Makes maintaining an application environment straightforward.

### 3. Programming Technologies Used

| Programming Technologies | Purpose |
|----|----|
| C | Used to develop the command-line interface |
| Python 3.9+ | It hosts the website server |
| HTML | It defines the layout of the website |
| CSS | Used to manage the appearance of the website |
| JavaScript | Allows interactivity in the web browser |
| GCC | It compiles the C code |
| Docker | Allows for deployment through containerisation |
| GitHub Actions | Performs automation testing of the app |

#### Justification of Used Tools

C was used to show some basic programming concepts such as using different data types, variables, if statements, and mathematical operations.

We use Python because of its simple syntax and it can easily handle server-side operations.

HTML, CSS and JavaScript work together to give us a visually appealing web interface.

Docker and GitHub Actions are used optionally to introduce students to modern software development methodologies.

## 4. System Requirements

Before you begin using this project you must make sure the following software is installed.

### Required Software

1. **Python 3.9 or higher**

We need Python to run the web server and the calculation API.

To download: https://www.python.org/downloads/

To verify the installation:
Go to the PowerShell and type the following:
```
python --version
```
2. **GCC compiler**

This is only required if you want to compile and run the C version.

To install it on Windows:
- You can install it using MinGW-w64 or MSYS2

To verify the installation:
Go to the PowerShell and type:
```
gcc --version
```
3. **A Web Browser**

A modern web browser is required (Chrome, Microsoft Edge, Firefox, Safari, etc).

### Optional Software

- Docker Desktop (used to run the application in a container)
- Git (used for version control and managing changes to a project)
- Visual Studio Code (used to view or edit the project)

## 5. Structure of the Project

Here we describe the overall organisation of the project.

```
Smart-Student-Grade-Calculator/
│
├── grade.c
├── server.py
│
├── static/
│   ├── index.html
│   ├── style.css
│   └── script.js
│
├── test.sh
├── test-web.sh
│
├── Dockerfile
├── docker-compose.yml
│
├── Job.yaml
├── CronJob.yaml
│
└── .github/
    └── workflows/
        └── automated-checks.yml
```

### Project Files Description

1. **grade.c**
   Contains C implementation of the grade calculator. The calculator will read user input, apply the required calculations to determine final marks, apply the grading rules and finally display a pass/fail status.

2. **server.py**
   The Python implementation of the web server and calculator will run on this file.

3. **static/**
   Contains the frontend files and includes the following:
   - `index.html`
   - `style.css`
   - `script.js`

4. **test.sh**
   The test shell script is used to perform basic functionality checks on the calculator, and any dependencies that may be involved with it.

5. **test-web.sh**
   The web test shell script is used to check for basic functionality of the application on the web interface.

6. **Dockerfile**
   A file which will include the build instructions for Docker.

7. **docker-compose.yml**
   This describes an optional Docker Compose configuration.

8. **Job.yaml**
   An example Kubernetes Job YAML file.

9. **CronJob.yaml**
   An example Kubernetes CronJob YAML file.

10. **.github/workflows/**
    It will hold all the GitHub Action workflow files that are used for automating checking on our application.

## 6. Marking scheme and Grading Rules

The software at this stage of development has a very simplistic form of grading.

Keep in mind the grading rules given are just samples and are not based on any official university grading guidelines.

### Grading Threshold

The default threshold is currently **60%**.

The threshold means: GPA Equivalence Scale

| Scale Score | GPA |
|---|---:|
| 90% – 100% | 4.0 |
| 80% – 89.99% | 3.0 |
| 70% – 79.99% | 2.0 |
| 60% – 69.99% | 1.0 |
| Less than 60% | 0.0 |

Example:

- 95% = 4.0 GPA
- 85% = 3.0 GPA
- 75% = 2.0 GPA
- 65% = 1.0 GPA
- 45% = 0.0 GPA

**Note:** The above GPA scale has been provided as a reference example only. In reality, many universities may vary their grading scale and methodology accordingly.

Find the folder where the project files reside.

Ensure you have server.py there