#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <limits>
using namespace std;

struct Course {
    string code;
    string title;
    double credits;
    string grade;
    double gradePoint() const {
        static map<string, double> gradeMap = {
            {"A+", 10.0}, {"A", 10.0}, {"A-", 9.0},
            {"B+", 8.0}, {"B", 7.0}, {"B-", 6.0},
            {"C+", 5.0}, {"C", 4.0}, {"D", 2.0}, {"F", 0.0}
        };
        if (gradeMap.count(grade)) return gradeMap[grade];
        try { return stod(grade); } catch (...) { return 0.0; }
    }
};

struct Semester {
    string name;
    vector<Course> courses;

    double totalCredits() const {
        double total = 0;
        for (auto &c : courses) total += c.credits;
        return total;
    }

    double totalGradePoints() const {
        double total = 0;
        for (auto &c : courses) total += c.credits * c.gradePoint();
        return total;
    }

    double gpa() const {
        double tc = totalCredits();
        return tc > 0 ? totalGradePoints() / tc : 0.0;
    }
};

struct Transcript {
    vector<Semester> semesters;

    double cgpa() const {
        double totalCredits = 0, totalGradePoints = 0;
        for (auto &s : semesters) {
            totalCredits += s.totalCredits();
            totalGradePoints += s.totalGradePoints();
        }
        return totalCredits > 0 ? totalGradePoints / totalCredits : 0.0;
    }
};

void printDivider() {
    cout << string(60, '-') << "\n";
}

void displaySemester(const Semester &sem) {
    cout << "Semester: " << sem.name << "\n";
    printDivider();
    if (sem.courses.empty()) {
        cout << "No courses yet.\n";
        return;
    }
    cout << left << setw(10) << "Code" << setw(25) << "Title"
         << right << setw(8) << "Cr" << setw(8) << "Grade"
         << setw(8) << "GP" << setw(10) << "GP*Cr" << "\n";
    printDivider();
    for (const auto &c : sem.courses) {
        double gp = c.gradePoint();
        cout << left << setw(10) << c.code << setw(25) << c.title
             << right << setw(8) << fixed << setprecision(1) << c.credits
             << setw(8) << c.grade << setw(8) << setprecision(2) << gp
             << setw(10) << setprecision(2) << gp * c.credits << "\n";
    }
    printDivider();
    cout << "Total Credits: " << sem.totalCredits() << "\n";
    cout << "Semester GPA: " << fixed << setprecision(4) << sem.gpa() << "\n";
}

void addCourse(Semester &sem) {
    Course c;
    cout << "Enter course code: "; getline(cin, c.code);
    cout << "Enter course title: "; getline(cin, c.title);
    cout << "Enter credits: "; cin >> c.credits; cin.ignore();
    cout << "Enter grade (A, B+, etc): "; getline(cin, c.grade);
    sem.courses.push_back(c);
    cout << "Course added successfully!\n";
}

void semesterMenu(Semester &sem) {
    while (true) {
        cout << "\n--- Semester Menu: " << sem.name << " ---\n";
        cout << "1. View Courses\n2. Add Course\n3. Back\nChoice: ";
        int ch; cin >> ch; cin.ignore();
        if (ch == 1) displaySemester(sem);
        else if (ch == 2) addCourse(sem);
        else if (ch == 3) break;
        else cout << "Invalid choice.\n";
    }
}

void mainMenu() {
    Transcript t;
    while (true) {
        cout << "\n===== CGPA CALCULATOR =====\n";
        cout << "1. View Transcript\n2. Add Semester\n3. Edit Semester\n4. Exit\nChoice: ";
        int ch; cin >> ch; cin.ignore();
        if (ch == 1) {
            for (const auto &s : t.semesters) {
                displaySemester(s);
                cout << "\n";
            }
            cout << "Overall CGPA: " << fixed << setprecision(4) << t.cgpa() << "\n";
        } else if (ch == 2) {
            Semester s;
            cout << "Enter semester name: "; getline(cin, s.name);
            t.semesters.push_back(s);
            semesterMenu(t.semesters.back());
        } else if (ch == 3) {
            if (t.semesters.empty()) {
                cout << "No semesters to edit.\n";
                continue;
            }
            for (size_t i = 0; i < t.semesters.size(); ++i)
                cout << i + 1 << ". " << t.semesters[i].name << "\n";
            cout << "Select semester: ";
            size_t idx; cin >> idx; cin.ignore();
            if (idx >= 1 && idx <= t.semesters.size())
                semesterMenu(t.semesters[idx - 1]);
            else
                cout << "Invalid semester index.\n";
        } else if (ch == 4) {
            cout << "Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

int main() {
    mainMenu();
    return 0;
}
