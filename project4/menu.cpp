/*
 * menu.cpp
 * COMP 205 - Project 4: Student Records and Grading System
 *
 * Input reading with validation and the menu options. The work on the
 * records themselves is done by the functions in student.cpp.
 */
#include <cstdio>
#include <cstring>
#include <climits>
#include <cmath>
#include "menu.h"

/* ======================================================================
 * Input
 * ====================================================================== */

/*
 * read_int - prints a prompt and reads one int with scanf; the return value
 *            of scanf is checked and bad input is asked again.
 * Parameters: prompt - text shown before reading
 *             out    - where the value is stored (only on success)
 * Returns   : 1 if a valid int was read, 0 on end of input
 */
int read_int(const char *prompt, int *out)
{
    long long value;
    int rc, c, extra;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        rc = scanf("%lld", &value);
        if (rc == EOF) {
            printf("\n");
            return 0;
        }
        extra = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != ' ' && c != '\t' && c != '\r')
                extra = 1;
        }
        if (rc != 1 || extra)
            printf("  Invalid input! Please enter an integer.\n");
        else if (value < INT_MIN || value > INT_MAX)
            printf("  Out of range! An int must be between %d and %d.\n", INT_MIN, INT_MAX);
        else {
            *out = (int)value;
            return 1;
        }
        if (c == EOF)
            return 0;
    }
}

/*
 * read_int_in_range - like read_int, but repeats until min <= value <= max.
 * Parameters: prompt   - text shown before reading
 *             min, max - accepted range
 *             out      - where the value is stored (only on success)
 * Returns   : 1 on success, 0 on end of input
 */
int read_int_in_range(const char *prompt, int min, int max, int *out)
{
    int value;

    for (;;) {
        if (!read_int(prompt, &value))
            return 0;
        if (value >= min && value <= max) {
            *out = value;
            return 1;
        }
        printf("  Please enter a value between %d and %d.\n", min, max);
    }
}

/*
 * read_float_in_range - reads a float with scanf (return value checked)
 *                       and repeats until min <= value <= max.
 * Parameters: prompt   - text shown before reading
 *             min, max - accepted range
 *             out      - where the value is stored (only on success)
 * Returns   : 1 on success, 0 on end of input
 */
int read_float_in_range(const char *prompt, float min, float max, float *out)
{
    float value;
    int rc, c, extra;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        rc = scanf("%f", &value);
        if (rc == EOF) {
            printf("\n");
            return 0;
        }
        extra = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != ' ' && c != '\t' && c != '\r')
                extra = 1;
        }
        /* the comparison is false for NaN, so NaN is rejected too */
        if (rc == 1 && !extra && value >= min && value <= max) {
            *out = value;
            return 1;
        }
        printf("  Please enter a number between %g and %g.\n", (double)min, (double)max);
        if (c == EOF)
            return 0;
    }
}

/*
 * trimSpaces - removes spaces and tabs from both ends of a string, in place.
 * Parameters: s - the string to modify
 * Returns   : nothing
 */
void trimSpaces(char *s)
{
    int start = 0;
    int len = (int)strlen(s);

    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\r'))
        s[--len] = '\0';
    while (s[start] == ' ' || s[start] == '\t')
        start++;
    if (start > 0)
        memmove(s, s + start, (size_t)(len - start + 1));   /* +1 moves the '\0' too */
}

/*
 * read_text - reads a name with fgets (bounded by size) and checks it: it
 *             must not be empty, not longer than size - 1 characters and
 *             must not contain ';' (the field separator of the data file).
 *             Invalid text is asked again.
 * Parameters: prompt - text shown before reading
 *             buf    - destination array
 *             size   - size of buf in bytes
 * Returns   : 1 on success, 0 on end of input
 */
int read_text(const char *prompt, char *buf, int size)
{
    int len, c, too_long;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(buf, size, stdin) == NULL) {
            printf("\n");
            return 0;
        }
        len = (int)strlen(buf);
        too_long = 0;
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
        } else if (len == size - 1) {
            c = getchar();                        /* exactly size - 1 chars is still fine */
            if (c != '\n' && c != EOF) {
                too_long = 1;
                while ((c = getchar()) != '\n' && c != EOF)
                    ;
            }
        }
        trimSpaces(buf);

        if (too_long)
            printf("  Too long! At most %d characters.\n", size - 1);
        else if (buf[0] == '\0')
            printf("  This field cannot be empty.\n");
        else if (strchr(buf, ';') != NULL)
            printf("  The character ';' is not allowed.\n");
        else
            return 1;
    }
}

/*
 * read_date - reads day, month and year and repeats until they form a
 *             valid date (checked with isValidDate).
 * Parameters: d - address of the date to fill
 * Returns   : 1 on success, 0 on end of input
 */
int read_date(Date *d)
{
    for (;;) {
        if (!read_int_in_range("  Day   (1-31)     : ", 1, 31, &d->day))
            return 0;
        if (!read_int_in_range("  Month (1-12)     : ", 1, 12, &d->month))
            return 0;
        if (!read_int_in_range("  Year  (1900-2026): ", 1900, 2026, &d->year))
            return 0;
        if (isValidDate(*d))
            return 1;
        printf("  %02d.%02d.%04d does not exist, please enter the date again.\n",
               d->day, d->month, d->year);
    }
}

/* ======================================================================
 * Menu options
 * ====================================================================== */

/*
 * print_menu - prints the main menu with the course code and size.
 * Parameters: c - the course (read only)
 * Returns   : nothing
 */
void print_menu(const Course *c)
{
    printf("\n========== %s STUDENT RECORDS (%d/%d) ==========\n", c->code, c->count, MAX_STUDENTS);
    printf(" 1. Add a student\n");
    printf(" 2. Update or delete a student\n");
    printf(" 3. Enter grades\n");
    printf(" 4. List students (sorted)\n");
    printf(" 5. Statistics\n");
    printf(" 6. Youngest and oldest student\n");
    printf(" 7. Save / load file\n");
    printf(" 8. Structure copy test (= vs memcpy, sizeof)\n");
    printf(" 0. Save and exit\n");
    printf("------------------------------------------------------\n");
}

/*
 * menuAdd - option 1: reads a new student. The id must be unique and a
 *           warning is printed when the course is full. The new student has
 *           no grades yet (letter "--").
 * Parameters: c - address of the course
 * Returns   : nothing
 */
void menuAdd(Course *c)
{
    Student s = {0, "", "", {1, 1, 2000}, {0, 0, 0, 0, 0}, 0.0f, "--"};
    int id;

    if (c->count >= MAX_STUDENTS) {
        printf("Warning: the course is full (%d students). Delete a student first.\n", MAX_STUDENTS);
        return;
    }

    for (;;) {
        if (!read_int_in_range("Student id (1-999999, 0 = cancel): ", 0, MAX_ID, &id))
            return;
        if (id == 0)
            return;
        if (findStudent(c, id) < 0)
            break;
        printf("  A student with id %d already exists.\n", id);
    }
    s.id = id;

    if (!read_text("Name   : ", s.name, NAME_SIZE))
        return;
    if (!read_text("Surname: ", s.surname, NAME_SIZE))
        return;
    printf("Birth date:\n");
    if (!read_date(&s.birth))
        return;

    if (addStudent(c, s) == ADD_OK)
        printf("Student %d %s %s added (grades not entered yet).\n", s.id, s.name, s.surname);
}

/*
 * menuUpdateDelete - option 2: finds a student by id, then updates the name,
 *                    surname or birth date, or deletes the student.
 * Parameters: c - address of the course
 * Returns   : nothing
 */
void menuUpdateDelete(Course *c)
{
    char text[NAME_SIZE];
    Student *s;
    Date d;
    int id, index, choice, sure;

    if (!read_int("Student id: ", &id))
        return;
    index = findStudent(c, id);
    if (index < 0) {
        printf("No student with id %d.\n", id);
        return;
    }
    s = &c->list[index];           /* changes are made through this pointer */

    printTableHeader();
    printStudent(*s);
    printf("\n 1. Update name\n 2. Update surname\n 3. Update birth date\n 4. Delete student\n 0. Back\n");
    if (!read_int_in_range("Choice: ", 0, 4, &choice))
        return;

    switch (choice) {
    case 1:
        if (read_text("New name: ", text, NAME_SIZE)) {
            strcpy(s->name, text);           /* safe: both arrays have NAME_SIZE */
            printf("Name updated.\n");
        }
        break;
    case 2:
        if (read_text("New surname: ", text, NAME_SIZE)) {
            strcpy(s->surname, text);
            printf("Surname updated.\n");
        }
        break;
    case 3:
        printf("New birth date:\n");
        if (read_date(&d)) {
            s->birth = d;                     /* nested structure assigned with = */
            printf("Birth date updated.\n");
        }
        break;
    case 4:
        if (!read_int_in_range("Delete this student? (1 = yes, 0 = no): ", 0, 1, &sure))
            return;
        if (sure && deleteStudent(c, id))
            printf("Student %d deleted.\n", id);
        else
            printf("Nothing was deleted.\n");
        break;
    default:
        break;
    }
}

/*
 * menuGrades - option 3: reads the five grades of a student (0-100) and
 *              updates the average and letter grade with updateGrades,
 *              which receives the student's address.
 * Parameters: c - address of the course
 * Returns   : nothing
 */
void menuGrades(Course *c)
{
    float grades[GRADE_COUNT];
    char prompt[40];
    int id, index, i;

    if (!read_int("Student id: ", &id))
        return;
    index = findStudent(c, id);
    if (index < 0) {
        printf("No student with id %d.\n", id);
        return;
    }
    printf("Grades of %s %s (weights: MT1 20%%, MT2 20%%, HW1 10%%, HW2 10%%, Final 40%%)\n",
           c->list[index].name, c->list[index].surname);

    for (i = 0; i < GRADE_COUNT; i++) {
        snprintf(prompt, sizeof prompt, "  %-5s (0-100): ", GRADE_NAMES[i]);
        if (!read_float_in_range(prompt, 0.0f, 100.0f, &grades[i]))
            return;
    }

    updateGrades(&c->list[index], grades);
    printf("\nWeighted average: %.2f -> letter grade %s\n",
           c->list[index].average, c->list[index].letter);
    printTableHeader();
    printStudent(c->list[index]);
}

/*
 * menuList - option 4: prints all students sorted by surname or by average.
 *            The students are copied (with =) into a local array and that
 *            copy is sorted, so the order in the course does not change.
 * Parameters: c - the course (read only)
 * Returns   : nothing
 */
void menuList(const Course *c)
{
    Student sorted[MAX_STUDENTS];
    int key, i;

    if (c->count == 0) {
        printf("There are no students.\n");
        return;
    }
    if (!read_int_in_range("Sort by 1 = surname, 2 = average: ", 1, 2, &key))
        return;

    for (i = 0; i < c->count; i++)
        sorted[i] = c->list[i];
    sortStudents(sorted, c->count, key == 1 ? SORT_BY_SURNAME : SORT_BY_AVERAGE);

    printf("\n%s - %d student(s), sorted by %s\n", c->code, c->count,
           key == 1 ? "surname" : "average");
    printTableHeader();
    for (i = 0; i < c->count; i++)
        printStudent(sorted[i]);
}

/*
 * menuStatistics - option 5: class average, highest and lowest average,
 *                  standard deviation and letter grade distribution of the
 *                  students who have grades.
 * Parameters: c - the course (read only)
 * Returns   : nothing
 */
void menuStatistics(const Course *c)
{
    int letter_counts[LETTER_COUNT] = {0};
    int graded = 0, best = -1, worst = -1;
    float sum = 0.0f, mean, deviation, variance = 0.0f;
    int i, k;

    for (i = 0; i < c->count; i++) {
        if (!isGraded(c->list[i]))
            continue;
        graded++;
        sum += c->list[i].average;
        if (best < 0 || c->list[i].average > c->list[best].average)
            best = i;
        if (worst < 0 || c->list[i].average < c->list[worst].average)
            worst = i;
        for (k = 0; k < LETTER_COUNT; k++) {
            if (strcmp(c->list[i].letter, LETTER_NAMES[k]) == 0)
                letter_counts[k]++;
        }
    }

    if (graded == 0) {
        printf("No student has grades yet.\n");
        return;
    }

    mean = sum / (float)graded;
    for (i = 0; i < c->count; i++) {
        if (isGraded(c->list[i])) {
            deviation = c->list[i].average - mean;
            variance += deviation * deviation;
        }
    }
    variance /= (float)graded;               /* population variance */

    printf("\nStudents with grades : %d of %d\n", graded, c->count);
    printf("Class average        : %.2f\n", (double)mean);
    printf("Highest average      : %.2f (%s %s)\n", (double)c->list[best].average,
           c->list[best].name, c->list[best].surname);
    printf("Lowest average       : %.2f (%s %s)\n", (double)c->list[worst].average,
           c->list[worst].name, c->list[worst].surname);
    printf("Standard deviation   : %.2f\n", sqrt((double)variance));

    printf("\nLetter grade distribution:\n");
    for (k = 0; k < LETTER_COUNT; k++) {
        printf("  %s | ", LETTER_NAMES[k]);
        for (i = 0; i < letter_counts[k]; i++)
            putchar('*');
        printf(" %d\n", letter_counts[k]);
    }
}

/*
 * menuAges - option 6: finds the youngest (latest birth date) and the
 *            oldest (earliest birth date) student with compareDates.
 * Parameters: c - the course (read only)
 * Returns   : nothing
 */
void menuAges(const Course *c)
{
    int youngest = 0, oldest = 0, i;

    if (c->count == 0) {
        printf("There are no students.\n");
        return;
    }
    for (i = 1; i < c->count; i++) {
        if (compareDates(c->list[i].birth, c->list[youngest].birth) > 0)
            youngest = i;
        if (compareDates(c->list[i].birth, c->list[oldest].birth) < 0)
            oldest = i;
    }

    printf("\nYoungest student:\n");
    printTableHeader();
    printStudent(c->list[youngest]);
    printf("\nOldest student:\n");
    printTableHeader();
    printStudent(c->list[oldest]);
}

/*
 * menuFile - option 7: saves the course to the data file or loads it back
 *            (loading replaces the students in memory).
 * Parameters: c - address of the course
 * Returns   : nothing
 */
void menuFile(Course *c)
{
    int choice, sure, n;

    printf(" 1. Save to %s\n 2. Load from %s (replaces the list in memory)\n 0. Back\n",
           DATA_FILE, DATA_FILE);
    if (!read_int_in_range("Choice: ", 0, 2, &choice))
        return;

    if (choice == 1) {
        if (saveCourse(c, DATA_FILE))
            printf("%d student(s) saved to %s.\n", c->count, DATA_FILE);
        else
            printf("Error: %s could not be written.\n", DATA_FILE);
    } else if (choice == 2) {
        if (!read_int_in_range("Unsaved changes will be lost. Load? (1 = yes, 0 = no): ", 0, 1, &sure))
            return;
        if (!sure)
            return;
        n = loadCourse(c, DATA_FILE);
        if (n == FILE_NOT_FOUND)
            printf("Error: %s could not be read; the list was not changed.\n", DATA_FILE);
        else
            printf("%d student(s) loaded from %s.\n", n, DATA_FILE);
    }
}
