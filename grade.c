/*
 * Smart Student Grade Calculator
 *
 * What this program does:
 *   1. Collects course names, grades (0-100), and credit values.
 *   2. Calculates a credit-weighted average across all courses.
 *   3. Estimates a GPA on a simple 4.0 scale.
 *   4. Shows a letter grade and pass/fail status for each course.
 *   5. Optionally calculates the score needed on a remaining assessment
 *      to reach a target overall course grade.
 *
 * IMPORTANT:
 * The percentage bands and 4.0 GPA conversion below are generic examples.
 * Replace them with your university's official grading rules when known.
 */

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COURSES 50
#define NAME_LENGTH 64
#define PASS_MARK 60.0

/* One course and the information entered by the student. */
typedef struct {
    char name[NAME_LENGTH];
    double grade;
    double credits;
} Course;

/* Read a line safely and remove its trailing newline. */
static int read_line(const char *prompt, char *buffer, size_t buffer_size) {
    printf("%s", prompt);

    if (fgets(buffer, (int)buffer_size, stdin) == NULL) {
        return 0; /* End of input. */
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return 1;
}

/* Read a number and keep asking until it is within the allowed range. */
static int read_number(const char *prompt, double minimum, double maximum,
                       double *result) {
    char line[128];

    while (1) {
        char *end_pointer;
        double value;

        if (!read_line(prompt, line, sizeof(line))) {
            return 0;
        }

        errno = 0;
        value = strtod(line, &end_pointer);

        /* Skip spaces after the number. */
        while (isspace((unsigned char)*end_pointer)) {
            end_pointer++;
        }

        if (line[0] == '\0' || end_pointer == line || *end_pointer != '\0' ||
            errno == ERANGE || !isfinite(value)) {
            printf("Please enter a valid number.\n");
            continue;
        }

        if (value < minimum || value > maximum) {
            printf("Please enter a value from %.2f to %.2f.\n",
                   minimum, maximum);
            continue;
        }

        *result = value;
        return 1;
    }
}

/* Convert a percentage grade to a generic letter grade. */
static const char *get_letter_grade(double grade) {
    if (grade >= 90.0) return "A";
    if (grade >= 80.0) return "B";
    if (grade >= 70.0) return "C";
    if (grade >= 60.0) return "D";
    return "F";
}

/* Convert a percentage grade to an approximate GPA on a 4.0 scale. */
static double percentage_to_gpa(double grade) {
    if (grade >= 90.0) return 4.0;
    if (grade >= 80.0) return 3.0;
    if (grade >= 70.0) return 2.0;
    if (grade >= 60.0) return 1.0;
    return 0.0;
}

/* Calculate the average while giving higher-credit courses more weight. */
static double calculate_weighted_average(const Course courses[], int count) {
    double weighted_total = 0.0;
    double total_credits = 0.0;
    int i;

    for (i = 0; i < count; i++) {
        weighted_total += courses[i].grade * courses[i].credits;
        total_credits += courses[i].credits;
    }

    return weighted_total / total_credits;
}

/* Calculate an approximate credit-weighted GPA. */
static double calculate_weighted_gpa(const Course courses[], int count) {
    double weighted_gpa_total = 0.0;
    double total_credits = 0.0;
    int i;

    for (i = 0; i < count; i++) {
        weighted_gpa_total += percentage_to_gpa(courses[i].grade) *
                              courses[i].credits;
        total_credits += courses[i].credits;
    }

    return weighted_gpa_total / total_credits;
}

/* Display each course and the overall results. */
static void print_report(const Course courses[], int count) {
    int i;
    double total_credits = 0.0;
    double average = calculate_weighted_average(courses, count);
    double gpa = calculate_weighted_gpa(courses, count);

    printf("\n================ GRADE REPORT ================\n");
    printf("%-24s %8s %8s %8s %10s\n",
           "Course", "Grade", "Credits", "Letter", "Result");
    printf("---------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        const char *result = courses[i].grade >= PASS_MARK ? "PASS" : "FAIL";

        printf("%-24.24s %7.2f%% %8.2f %8s %10s\n",
               courses[i].name,
               courses[i].grade,
               courses[i].credits,
               get_letter_grade(courses[i].grade),
               result);

        total_credits += courses[i].credits;
    }

    printf("---------------------------------------------------------------\n");
    printf("Total credits:             %.2f\n", total_credits);
    printf("Weighted average:          %.2f%%\n", average);
    printf("Estimated weighted GPA:    %.2f / 4.00\n", gpa);
    printf("Overall status:             %s\n",
           average >= PASS_MARK ? "PASS" : "BELOW PASS MARK");
    printf("===============================================================\n");
    printf("Note: GPA and letter grades use generic example rules.\n");
}

/* Work out the score needed on the remaining part of one course. */
static void calculate_target_grade(void) {
    double current_average;
    double completed_weight;
    double remaining_weight;
    double target_average;
    double required_grade;

    printf("\n--- Target grade calculator ---\n");

    if (!read_number("Your current average in this course (0-100): ",
                     0.0, 100.0, &current_average) ||
        !read_number("Percentage of the course already completed (0-100): ",
                     0.0, 100.0, &completed_weight) ||
        !read_number("Percentage of the course still remaining (0-100): ",
                     0.0, 100.0, &remaining_weight) ||
        !read_number("Your desired final course grade (0-100): ",
                     0.0, 100.0, &target_average)) {
        printf("Input ended before the calculation was complete.\n");
        return;
    }

    if (remaining_weight == 0.0) {
        printf("There is no course weight remaining, so no new score can change the result.\n");
        printf("Your current final grade would be %.2f%%.\n", current_average);
        return;
    }

    if (fabs((completed_weight + remaining_weight) - 100.0) > 0.01) {
        printf("Warning: completed and remaining weights should normally add up to 100%%.\n");
    }

    required_grade = (target_average * (completed_weight + remaining_weight) -
                      current_average * completed_weight) / remaining_weight;

    printf("\nScore needed on the remaining assessment(s): %.2f%%\n",
           required_grade);

    if (required_grade > 100.0) {
        printf("That target is not mathematically reachable with the remaining weight.\n");
    } else if (required_grade <= 0.0) {
        printf("You have already secured at least your target grade.\n");
    } else {
        printf("Aim for at least %.2f%% on the remaining assessment(s).\n",
               required_grade);
    }
}

int main(void) {
    Course courses[MAX_COURSES];
    double course_count_value;
    int course_count;
    int i;
    char answer[16];

    printf("===============================================\n");
    printf("       SMART STUDENT GRADE CALCULATOR          \n");
    printf("===============================================\n");
    printf("Enter your courses to calculate your results.\n\n");

    if (!read_number("How many courses do you want to enter? ",
                     1.0, (double)MAX_COURSES, &course_count_value)) {
        printf("No course data was entered.\n");
        return 1;
    }

    course_count = (int)course_count_value;
    if (course_count_value != (double)course_count) {
        printf("Please enter a whole number of courses.\n");
        return 1;
    }

    for (i = 0; i < course_count; i++) {
        char prompt[128];

        printf("\nCourse %d of %d\n", i + 1, course_count);

        if (!read_line("Course name: ", courses[i].name,
                       sizeof(courses[i].name))) {
            printf("Input ended while entering course details.\n");
            return 1;
        }

        if (courses[i].name[0] == '\0') {
            snprintf(courses[i].name, sizeof(courses[i].name),
                     "Course %d", i + 1);
        }

        snprintf(prompt, sizeof(prompt), "Grade for %s (0-100): ",
                 courses[i].name);
        if (!read_number(prompt, 0.0, 100.0, &courses[i].grade)) {
            printf("Input ended while entering course details.\n");
            return 1;
        }

        snprintf(prompt, sizeof(prompt), "Credits for %s (greater than 0): ",
                 courses[i].name);
        if (!read_number(prompt, 0.01, 1000.0, &courses[i].credits)) {
            printf("Input ended while entering course details.\n");
            return 1;
        }
    }

    print_report(courses, course_count);

    if (!read_line("\nCalculate a target grade for a remaining assessment? (y/n): ",
                   answer, sizeof(answer))) {
        return 0;
    }

    if (tolower((unsigned char)answer[0]) == 'y') {
        calculate_target_grade();
    }

    printf("\nThank you for using the Smart Student Grade Calculator!\n");
    return 0;
}
