/*
 * main.cpp
 * COMP 205 - Project 4: Student Records and Grading System
 *
 * At startup the records are loaded from students.txt. If there is no such
 * file (first run), sample students created with structure initializer lists
 * are preloaded. The records are saved to the file when the program exits.
 */
#include <cstdio>
#include "student.h"
#include "menu.h"

/*
 * main - program entry point: loads the data, runs the menu loop and saves
 *        the data on exit. The Course is a local variable of main and is
 *        passed to the other functions by address (no global variables).
 * Parameters: none
 * Returns   : 0 on normal termination, 1 if the data could not be saved
 */
int main(void)
{
    Course course;
    int choice, loaded;

    initCourse(&course, "COMP205");
    loaded = loadCourse(&course, DATA_FILE);
    if (loaded == FILE_NOT_FOUND) {
        initCourse(&course, "COMP205");
        preloadStudents(&course);
        printf("No saved data (%s) found: %d sample students were preloaded.\n",
               DATA_FILE, course.count);
    } else {
        printf("%d student(s) loaded from %s.\n", loaded, DATA_FILE);
    }

    do {
        print_menu(&course);
        if (!read_int("Choice: ", &choice))
            choice = 0;                         /* end of input: save and exit */

        switch (choice) {
        case 1: menuAdd(&course);          break;
        case 2: menuUpdateDelete(&course); break;
        case 3: menuGrades(&course);       break;
        case 4: menuList(&course);         break;
        case 5: menuStatistics(&course);   break;
        case 6: menuAges(&course);         break;
        case 7: menuFile(&course);         break;
        case 8: structCopyTest();          break;
        case 0: break;
        default:
            printf("Invalid choice (%d). Please choose a number from 0 to 8.\n", choice);
            break;
        }
    } while (choice != 0);

    if (!saveCourse(&course, DATA_FILE)) {
        printf("Error: the records could not be saved to %s!\n", DATA_FILE);
        return 1;
    }
    printf("%d student(s) saved to %s. Goodbye!\n", course.count, DATA_FILE);
    return 0;
}
