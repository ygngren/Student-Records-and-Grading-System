/*
 * student.cpp
 * COMP 205 - Project 4: Student Records and Grading System
 *
 * Definitions of the record functions declared in student.h.
 *
 * Passing rule used in this file:
 *   - small structures that are only read (Date, Student) are passed BY VALUE
 *     (e.g. printStudent(Student s)): the function gets its own copy;
 *   - functions that modify a structure get its ADDRESS (Student *, Course *);
 *   - Course (about 12 KB) is never copied: read-only functions get a
 *     const Course *, which costs only the size of a pointer.
 */
#include <cstdio>
#include <cstring>
#include "student.h"


/*
 * isLeapYear - Gregorian leap-year rule: divisible by 4, except century
 *              years, which must be divisible by 400
 */
int isLeapYear(int year)
{
    return ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) ? 1 : 0;
}

/*
 * isValidDate - checks a birth date: year 1900..2026, month 1..12 and a day
 *               that exists in that month (29 February only in leap years).
 */
int isValidDate(Date d)
{
    const int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int max_day;

    if (d.year < 1900 || d.year > 2026 || d.month < 1 || d.month > 12)
        return 0;
    max_day = days_in_month[d.month - 1];
    if (d.month == 2 && isLeapYear(d.year))
        max_day = 29;
    return (d.day >= 1 && d.day <= max_day) ? 1 : 0;
}

/*
 * compareDates - compares two dates: first by year, then month, then day.
 */
int compareDates(Date a, Date b)
{
    if (a.year != b.year)
        return a.year - b.year;
    if (a.month != b.month)
        return a.month - b.month;
    return a.day - b.day;
}

/*
 * isGraded - tells whether grades have been entered for a student.
 */
int isGraded(Student s)
{
    return (strcmp(s.letter, NOT_GRADED) != 0) ? 1 : 0;
}

/*
 * computeAverage - computes the weighted average of the five grades with
 *                  the WEIGHTS array (rounded to 2 decimals) and finds the
 *                  matching letter grade.
 */
void computeAverage(Student *s)
{
    float sum = 0.0f;
    int i;

    for (i = 0; i < GRADE_COUNT; i++)
        sum += s->grades[i] * WEIGHTS[i];

    /* round to 2 decimals: 0.2f, 0.1f, 0.4f are not exact in binary, so a
       true 85 could otherwise come out as 84.99999 and get BA instead of AA */
    s->average = (float)(long)(sum * 100.0f + 0.5f) / 100.0f;

    for (i = 0; i < LETTER_COUNT; i++) {
        if (s->average >= LETTER_MIN[i]) {
            strcpy(s->letter, LETTER_NAMES[i]);
            break;
        }
    }
}

/*
 * updateGrades - stores the five grades of a student and recomputes the
 *                average and letter grade. The student is changed, so it is
 *                passed by address.
 */
void updateGrades(Student *s, const float grades[])
{
    int i;

    for (i = 0; i < GRADE_COUNT; i++)
        s->grades[i] = grades[i];
    computeAverage(s);
}

/*
 * printTableHeader - prints the column titles of the student table.
 * Parameters: none
 * Returns   : nothing
 */
void printTableHeader(void)
{
    int i;

    printf("%-6s %-14s %-14s %-10s ", "ID", "Name", "Surname", "Birth");
    for (i = 0; i < GRADE_COUNT; i++)
        printf("%6s", GRADE_NAMES[i]);
    printf("%8s %6s\n", "Avg", "Grade");
    for (i = 0; i < 98; i++)
        putchar('-');
    putchar('\n');
}

/*
 * printStudent - prints one row of the student table. The function only
 *                reads the student, so it receives a copy (pass by value).
 */
void printStudent(Student s)
{
    int i;

    printf("%-6d %-14s %-14s %02d.%02d.%04d ",
           s.id, s.name, s.surname, s.birth.day, s.birth.month, s.birth.year);
    if (isGraded(s)) {
        for (i = 0; i < GRADE_COUNT; i++)
            printf("%6.1f", s.grades[i]);
        printf("%8.2f %6s\n", s.average, s.letter);
    } else {
        for (i = 0; i < GRADE_COUNT; i++)
            printf("%6s", "-");
        printf("%8s %6s\n", "-", s.letter);
    }
}

/*
 * studentsEqual - compares two students field by field (strings with
 *                 strcmp, the grade array element by element).
 * Parameters: a, b - the students to compare
 * Returns   : 1 if every field is equal, 0 otherwise
 */
int studentsEqual(Student a, Student b)
{
    int i;

    if (a.id != b.id || strcmp(a.name, b.name) != 0 || strcmp(a.surname, b.surname) != 0)
        return 0;
    if (compareDates(a.birth, b.birth) != 0)
        return 0;
    for (i = 0; i < GRADE_COUNT; i++) {
        if (a.grades[i] != b.grades[i])
            return 0;
    }
    return (a.average == b.average && strcmp(a.letter, b.letter) == 0) ? 1 : 0;
}

/*
 * swapStudents - exchanges two whole structures using assignment (=):
 *                every field, including the arrays inside, is copied.
 */
void swapStudents(Student *a, Student *b)
{
    Student tmp = *a;
    *a = *b;
    *b = tmp;
}

void initCourse(Course *c, const char *code)
{
    strncpy(c->code, code, CODE_SIZE - 1);
    c->code[CODE_SIZE - 1] = '\0';
    c->count = 0;
}

/*
 * findStudent - linear search by student number.
 */
int findStudent(const Course *c, int id)
{
    int i;

    for (i = 0; i < c->count; i++) {
        if (c->list[i].id == id)
            return i;
    }
    return -1;
}

/*
 * addStudent - appends a student to the course unless the course is full
 *              or the id is already used.
 */
int addStudent(Course *c, Student s)
{
    if (c->count >= MAX_STUDENTS)
        return ADD_FULL;
    if (findStudent(c, s.id) >= 0)
        return ADD_DUPLICATE;
    c->list[c->count] = s;
    c->count++;
    return ADD_OK;
}

/*
 * deleteStudent - removes a student and shifts the following students one
 *                 place to the left (structure assignment with =).
 */
int deleteStudent(Course *c, int id)
{
    int index = findStudent(c, id);
    int i;

    if (index < 0)
        return 0;
    for (i = index; i < c->count - 1; i++)
        c->list[i] = c->list[i + 1];
    c->count--;
    return 1;
}

/*
 * preloadStudents - adds sample students that are created with structure
 *                   initializer lists. Their averages and letter grades are
 *                   then computed.
 */
void preloadStudents(Course *c)
{
    Student s1 = {101, "Baris", "Yilmaz", {15, 3, 2004}, {70, 80, 90, 85, 75}, 0.0f, "--"};
    Student s2 = {102, "Saygin", "Fenli", {2, 11, 2005}, {95, 88, 100, 90, 92}, 0.0f, "--"};
    Student s3 = {103, "Ozlem", "Kaplan", {28, 7, 2003}, {45, 60, 70, 80, 50}, 0.0f, "--"};
    Student s4 = {104, "Adem", "Celik", {9, 1, 2005}, {82, 79, 95, 100, 85}, 0.0f, "--"};

    computeAverage(&s1);
    computeAverage(&s2);
    computeAverage(&s3);
    computeAverage(&s4);
    addStudent(c, s1);
    addStudent(c, s2);
    addStudent(c, s3);
    addStudent(c, s4);
}

/*
 * toLowerAscii - converts 'A'..'Z' to lowercase, other characters unchanged.
 */
char toLowerAscii(char ch)
{
    if (ch >= 'A' && ch <= 'Z')
        return (char)(ch - 'A' + 'a');
    return ch;
}

/*
 * compareText - case-insensitive string comparison (like strcmp, but
 *               "demir" and "Demir" are equal).
 */
int compareText(const char *a, const char *b)
{
    int i = 0;

    while (a[i] != '\0' && toLowerAscii(a[i]) == toLowerAscii(b[i]))
        i++;
    return (unsigned char)toLowerAscii(a[i]) - (unsigned char)toLowerAscii(b[i]);
}

/*
 * comesBefore - ordering rule of the sorted list.
 *               SORT_BY_SURNAME: surname, then name, then id (A to Z).
 *               SORT_BY_AVERAGE: highest average first, students without
 *               grades at the end, equal averages by surname.
 *               The students are only read, and are passed as const
 *               pointers so that no copy is made in the inner loop.
 */
int comesBefore(const Student *a, const Student *b, int key)
{
    int cmp;
    int graded_a, graded_b;

    if (key == SORT_BY_AVERAGE) {
        graded_a = isGraded(*a);
        graded_b = isGraded(*b);
        if (graded_a != graded_b)
            return graded_a;                      /* graded students first */
        if (graded_a && a->average != b->average)
            return (a->average > b->average) ? 1 : 0;
    }

    cmp = compareText(a->surname, b->surname);
    if (cmp == 0)
        cmp = compareText(a->name, b->name);
    if (cmp == 0)
        cmp = a->id - b->id;
    return (cmp < 0) ? 1 : 0;
}

/*
 * sortStudents - selection sort written by hand: for each position the
 *                student that must come first among the rest is found and
 *                the two structures are swapped with = (swapStudents).
 */
void sortStudents(Student arr[], int n, int key)
{
    int i, j, best;

    for (i = 0; i < n - 1; i++) {
        best = i;
        for (j = i + 1; j < n; j++) {
            if (comesBefore(&arr[j], &arr[best], key))
                best = j;
        }
        if (best != i)
            swapStudents(&arr[i], &arr[best]);
    }
}
/*
 * saveCourse - writes the course to a text file with fprintf. The first
 *              line holds the course code and the number of students; then
 *              one line per student with fields separated by ';' so that
 *              names may contain spaces:
 *              id;name;surname;day;month;year;mt1;mt2;hw1;hw2;final;letter
 */
int saveCourse(const Course *c, const char *filename)
{
    FILE *fp = fopen(filename, "w");
    const Student *s;
    int i, ok;

    if (fp == NULL)
        return 0;

    fprintf(fp, "%s %d\n", c->code, c->count);
    for (i = 0; i < c->count; i++) {
        s = &c->list[i];
        fprintf(fp, "%d;%s;%s;%d;%d;%d;%.2f;%.2f;%.2f;%.2f;%.2f;%s\n",
                s->id, s->name, s->surname,
                s->birth.day, s->birth.month, s->birth.year,
                s->grades[0], s->grades[1], s->grades[2], s->grades[3], s->grades[4],
                s->letter);
    }
    ok = !ferror(fp);
    if (fclose(fp) != 0)
        ok = 0;
    return ok;
}

/*
 * loadCourse - reads a file written by saveCourse with fscanf and replaces
 *              the course with its contents. Every record is checked (valid
 *              date, grades 0..100, unique id, capacity); bad lines are
 *              skipped with a warning instead of stopping the program.
 *              Averages and letter grades are recomputed from the grades.
 */
int loadCourse(Course *c, const char *filename)
{
    FILE *fp = fopen(filename, "r");
    char code[CODE_SIZE];
    Student s;
    int declared, rc, i, ch, valid, record = 0;

    if (fp == NULL)
        return FILE_NOT_FOUND;
    if (fscanf(fp, "%9s %d", code, &declared) != 2) {
        printf("Warning: %s does not start with a valid header line.\n", filename);
        fclose(fp);
        return FILE_NOT_FOUND;
    }
    initCourse(c, code);

    for (;;) {
        /* [^;\n] stops a field at ';' and never lets it run into the next line */
        rc = fscanf(fp, " %d;%39[^;\n];%39[^;\n];%d;%d;%d;%f;%f;%f;%f;%f;%2s",
                    &s.id, s.name, s.surname,
                    &s.birth.day, &s.birth.month, &s.birth.year,
                    &s.grades[0], &s.grades[1], &s.grades[2], &s.grades[3], &s.grades[4],
                    s.letter);
        if (rc == EOF)
            break;
        record++;

        valid = (rc == 12 && s.id > 0 && isValidDate(s.birth));
        for (i = 0; valid && i < GRADE_COUNT; i++) {
            if (!(s.grades[i] >= 0.0f && s.grades[i] <= 100.0f))
                valid = 0;
        }
        if (!valid) {
            printf("Warning: record %d in %s is not valid and was skipped.\n", record, filename);
            while ((ch = fgetc(fp)) != '\n' && ch != EOF)   /* skip the rest of the line */
                ;
            continue;
        }

        if (strcmp(s.letter, NOT_GRADED) == 0)
            s.average = 0.0f;
        else
            computeAverage(&s);

        rc = addStudent(c, s);
        if (rc == ADD_DUPLICATE) {
            printf("Warning: id %d appears twice in %s; the second record was skipped.\n",
                   s.id, filename);
        } else if (rc == ADD_FULL) {
            printf("Warning: the course is full (%d students); the rest of %s was ignored.\n",
                   MAX_STUDENTS, filename);
            break;
        }
    }

    fclose(fp);
    return c->count;
}

/*
 * structCopyTest - copies a Student first with = and then with memcpy,
 *                  shows that both copies are identical to the original,
 *                  shows that the copy is independent (the arrays inside
 *                  the structure were copied too) and prints the sizes of
 *                  the structures.
 */
void structCopyTest(void)
{
    Student original = {205, "Safiye", "Senturk", {1, 9, 1983}, {88, 92, 100, 95, 90}, 0.0f, "--"};
    Student by_assign;
    Student by_memcpy;
    size_t raw;

    computeAverage(&original);
    by_assign = original;                                /* structure assignment */
    memcpy(&by_memcpy, &original, sizeof(Student));      /* byte-by-byte copy */

    printf("\n");
    printTableHeader();
    printStudent(original);
    printStudent(by_assign);
    printStudent(by_memcpy);

    printf("\noriginal == copy made with =      : %s\n", studentsEqual(original, by_assign) ? "yes" : "no");
    printf("original == copy made with memcpy : %s\n", studentsEqual(original, by_memcpy) ? "yes" : "no");

    strcpy(by_assign.name, "Changed");
    by_assign.grades[0] = 0.0f;
    printf("\nAfter by_assign.name = \"Changed\" and by_assign.grades[0] = 0:\n");
    printf("  original.name = %s, original.grades[0] = %.1f\n", original.name, original.grades[0]);
    printf("-> The copy is independent: = also copies the arrays inside the struct.\n");

    raw = sizeof(int) + 2 * NAME_SIZE + sizeof(Date) + GRADE_COUNT * sizeof(float)
          + sizeof(float) + LETTER_SIZE;
    printf("\nsizeof(Date)    = %zu bytes\n", sizeof(Date));
    printf("sizeof(Student) = %zu bytes (fields add up to %zu, %zu byte(s) of padding)\n",
           sizeof(Student), raw, sizeof(Student) - raw);
    printf("sizeof(Course)  = %zu bytes\n", sizeof(Course));
    printf("-> Passing a Course by value would copy %zu bytes; passing its address\n"
           "   copies only %zu bytes (the size of a pointer).\n", sizeof(Course), sizeof(Course *));
}
