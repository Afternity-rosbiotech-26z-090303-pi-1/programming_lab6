#pragma once
#include <string>
#include <vector>
#include "Student.h"
#include "Book.h"

using namespace std;

class Tasks
{
public:
    void Task1();

private:
    bool readSubjects(int subjectCount, vector<string>& subjects);

    bool readGrades(int studentCount, int subjectCount, vector<string>& students, vector<vector<int>>& grades);

    void printGradeJournal(const vector<string>& subjects, const vector<string>& students, const vector<vector<int>>& grades);

    void printSubjectStatistics(const vector<string>& subjects, const vector<vector<int>>& grades);

public:

    void Task2();

private:
    bool decodeText(const string& text, vector<int>& symbols, vector<int>& offsets);

    void encryptText(const string& text, const vector<int>& symbols, const vector<int>& offsets, int shift, string& encrypted);

    int findTextPalindromes(const string& text, const vector<int>& symbols, const vector<int>& offsets, vector<string>& palindromes);

    void printTextStatistics(const string& text, const vector<int>& symbols, const vector<int>& offsets);

public:

    void Task3();

private:
    void printStudents(const vector<Student>& students);

    bool readStudent(Student& student);

    void showStudentRanking(const vector<Student>& students);

    void exportStudents(const vector<Student>& students);

public:

    void Task4();

private:
    bool readCatalogBook(Book& book);

    void searchCatalog(const vector<Book>& books, int action);

    void printCatalog(const vector<Book>& books);

    void printCatalogBook(const Book& book, int i);

    void changeBookAvailability(vector<Book>& books, int action);
};
