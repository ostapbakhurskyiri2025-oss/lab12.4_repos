#ifndef STUDENT_H
#define STUDENT_H

#include <fstream>


struct Student {
    char surname[50];  
    char initials[10];  
    int marks[5];       
};

void AppendToFile(const char* filename);

void PrintAllStudents(const char* filename);

void PrintExcellentStudents(const char* filename);

void PrintStudentsWithThrees(const char* filename);

void PrintStudentsWithTwos(const char* filename);

void RemoveBadStudents(const char* filename);

#endif