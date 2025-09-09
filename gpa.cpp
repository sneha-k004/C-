#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

const int MAX_COURSES = 10;


class Course {
private:
    string courseName;
    int totalMarks;
    int obtainedMarks;
    double gradePoint;
    int credits;

public:
  
   Course() {
    totalMarks = 100;
    obtainedMarks = 0;
    gradePoint = 0.0;
    credits = 3;
}
    
    void setCourseName(const string& name) { courseName = name; }
    void setObtainedMarks(int marks) { obtainedMarks = (marks >= 0 && marks <= 100) ? marks : 0; }
    void setCredits(int cr) { credits = (cr > 0) ? cr : 3; }

   
    string getCourseName() const { return courseName; }
    int getTotalMarks() const { return totalMarks; }
    int getObtainedMarks() const { return obtainedMarks; }
    double getGradePoint() const { return gradePoint; }
    int getCredits() const { return credits; }

   
    void computeGradePoint() { gradePoint = (obtainedMarks * 1.0 / totalMarks) * 4.0; }

    
    void showCourseInfo() const {
        cout << left << setw(20) << courseName
             << setw(15) << totalMarks
             << setw(15) << obtainedMarks
             << setw(15) << credits
             << setw(15) << fixed << setprecision(2) << gradePoint << endl;
    }
};


class Student {
private:
    vector<Course> courses;
    double previousSGPA;

public:
    Student(double sgpa) { previousSGPA = (sgpa >= 0.0 && sgpa <= 4.0) ? sgpa : 0.0; }

    void addCourse(const Course& c) {
        if (courses.size() < MAX_COURSES)
            courses.push_back(c);
        else
            cout << "Maximum " << MAX_COURSES << " courses allowed. Cannot add more." << endl;
    }

    double computeCurrentGPA() const {
        double totalGradePoints = 0.0;
        int totalCredits = 0;
        for (const auto& course : courses) {
            totalGradePoints += course.getGradePoint() * course.getCredits();
            totalCredits += course.getCredits();
        }
        return totalCredits > 0 ? totalGradePoints / totalCredits : 0.0;
    }

    double computeFinalGPA() const { return (previousSGPA + computeCurrentGPA()) / 2.0; }

    void displayAllCourses() const {
        cout << "\n------------------------------------------------------------------\n";
        cout << left << setw(20) << "Course Name"
             << setw(15) << "Total Marks"
             << setw(15) << "Obtained"
             << setw(15) << "Credits"
             << setw(15) << "Grade Point" << endl;
        cout << "------------------------------------------------------------------\n";

        for (const auto& course : courses)
            course.showCourseInfo();
    }

    double getPreviousSGPA() const { return previousSGPA; }
    double getCurrentGPA() const { return computeCurrentGPA(); }
};

void inputCourseDetails(Course& c) {
    string name;
    int marks, credits;

    cout << "\nEnter course name: ";
    cin.ignore();
    getline(cin, name);
    c.setCourseName(name);

    cout << "Enter obtained marks (0-100): ";
    cin >> marks;
    c.setObtainedMarks(marks);

    cout << "Enter course credits: ";
    cin >> credits;
    c.setCredits(credits);

    c.computeGradePoint();
}

int main() {
    double prev;
    cout << "Enter previous SGPA (0.0 - 4.0): ";
    cin >> prev;
    Student s(prev);

    int n;
    cout << "Enter number of courses (<= " << MAX_COURSES << "): ";
    cin >> n;

    for (int i = 0; i < ((n <= MAX_COURSES) ? n : MAX_COURSES); ++i) {
        Course c;
        inputCourseDetails(c);
        s.addCourse(c);
    }

    s.displayAllCourses();

    cout << "\n------------------------------------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << "Previous SGPA: " << s.getPreviousSGPA() << endl;
    cout << "Current GPA: " << s.getCurrentGPA() << endl;
    cout << "Overall GPA (Average): " << s.computeFinalGPA() << endl;
    cout << "------------------------------------------------------------------\n";

    return 0;
}
