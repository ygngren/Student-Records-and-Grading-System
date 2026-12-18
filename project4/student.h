
#ifndef STUDENT_H
#define STUDENT_H

const int MAX_STUDENTS = 100;
const int NAME_SIZE    = 40;       /* 39 characters + '\0' */
const int CODE_SIZE    = 10;
const int GRADE_COUNT  = 5;        /* 2 midterms, 2 homeworks, 1 final */
const int LETTER_SIZE  = 3;        /* "AA" + '\0' */
const int LETTER_COUNT = 9;

/* weights of MT1, MT2, HW1, HW2, Final: 20% + 20% + 10% + 10% + 40% */
const float WEIGHTS[GRADE_COUNT] = {0.20f, 0.20f, 0.10f, 0.10f, 0.40f};
const char GRADE_NAMES[GRADE_COUNT][6] = {"MT1", "MT2", "HW1", "HW2", "Final"};

/* lowest average needed for each letter grade */
const float LETTER_MIN[LETTER_COUNT] = {90.0f, 85.0f, 80.0f, 75.0f, 70.0f, 65.0f, 60.0f, 50.0f, 0.0f};
const char LETTER_NAMES[LETTER_COUNT][LETTER_SIZE] = {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"};
const char NOT_GRADED[LETTER_SIZE] = "--";   /* letter of a student without grades */

const char DATA_FILE[] = "students.txt";


const int ADD_OK        = 0;
const int ADD_FULL      = 1;
const int ADD_DUPLICATE = 2;
const int SORT_BY_SURNAME = 1;
const int SORT_BY_AVERAGE = 2;
const int FILE_NOT_FOUND  = -1;

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    int id;
    char name[NAME_SIZE];
    char surname[NAME_SIZE];
    Date birth;                     
    float grades[GRADE_COUNT];      
    float average;
    char letter[LETTER_SIZE];      
} Student;

typedef struct {
    char code[CODE_SIZE];           
    Student list[MAX_STUDENTS];
    int count;
} Course;


int isLeapYear(int year);
int isValidDate(Date d);
int compareDates(Date a, Date b);


int  isGraded(Student s);
void computeAverage(Student *s);
void updateGrades(Student *s, const float grades[]);
void printTableHeader(void);
void printStudent(Student s);
int  studentsEqual(Student a, Student b);
void swapStudents(Student *a, Student *b);


void initCourse(Course *c, const char *code);
int  findStudent(const Course *c, int id);
int  addStudent(Course *c, Student s);
int  deleteStudent(Course *c, int id);
void preloadStudents(Course *c);


char toLowerAscii(char ch);
int  compareText(const char *a, const char *b);
int  comesBefore(const Student *a, const Student *b, int key);
void sortStudents(Student arr[], int n, int key);


int saveCourse(const Course *c, const char *filename);
int loadCourse(Course *c, const char *filename);


void structCopyTest(void);

#endif /* STUDENT_H */
