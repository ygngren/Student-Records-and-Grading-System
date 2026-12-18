/*
 * menu.h
 * COMP 205 - Project 4: Student Records and Grading System
 *
 * Input reading and one function per menu option. Definitions are in
 * menu.cpp. Functions that change the course receive Course *, functions
 * that only read it receive const Course * (the 12 KB structure is never
 * copied).
 */
#ifndef MENU_H
#define MENU_H

#include "student.h"

const int MAX_ID = 999999;

/* ---------- input ---------- */
int  read_int(const char *prompt, int *out);
int  read_int_in_range(const char *prompt, int min, int max, int *out);
int  read_float_in_range(const char *prompt, float min, float max, float *out);
void trimSpaces(char *s);
int  read_text(const char *prompt, char *buf, int size);
int  read_date(Date *d);

/* ---------- menu options ---------- */
void print_menu(const Course *c);
void menuAdd(Course *c);
void menuUpdateDelete(Course *c);
void menuGrades(Course *c);
void menuList(const Course *c);
void menuStatistics(const Course *c);
void menuAges(const Course *c);
void menuFile(Course *c);

#endif /* MENU_H */
