#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
using namespace std;


class User {
protected:
    string username;
    string password;

public:
    string uname; 
    string pass;   

    User(string u = "", string p = "") : uname(u), pass(p) {}

    virtual void display() const = 0; 
};


class UserDetails : public User {
private:
    string fname, lname, email, mobile, location;

public:
    UserDetails(string uname, string pass, string fn, string ln, string mail, string mob, string loc)
        : User(uname, pass), fname(fn), lname(ln), email(mail), mobile(mob), location(loc) {}

    void display() const override {
        cout << left << setw(15) << uname
             << setw(15) << pass
             << setw(15) << fname
             << setw(15) << lname
             << setw(25) << email
             << setw(15) << mobile
             << setw(15) << location << endl;
    }

    string toCSV() const {
        return uname + "," + pass + "," + fname + "," + lname + "," + email + "," + mobile + "," + location;
    }
};

void signup() {
    string uname, pass, fn, ln, mail, mob, loc;
    cout << "Enter Username: "; cin >> uname;
    cout << "Enter Password: "; cin >> pass;
    cout << "Enter First Name: "; cin >> fn;
    cout << "Enter Last Name: "; cin >> ln;
    cout << "Enter Email: "; cin >> mail;
    cout << "Enter Mobile: "; cin >> mob;
    cout << "Enter Location: "; cin >> loc;

    UserDetails user(uname, pass, fn, ln, mail, mob, loc);

    ofstream outfile("user.txt", ios::app);
    if (!outfile) {
        cerr << "Error opening file for writing!" << endl;
        return;
    }

    outfile << user.toCSV() << endl;
    outfile.close();
    cout << "Signup successful!" << endl;
}


bool login(const string &username, const string &password) {
    ifstream infile("user.txt");
    if (!infile) {
        cerr << "Error opening file for reading!" << endl;
        return false;
    }

    string line;
    while (getline(infile, line)) {
        stringstream ss(line);
        string uname, pass, fn, ln, mail, mob, loc;

        getline(ss, uname, ',');
        getline(ss, pass, ',');
        getline(ss, fn, ',');
        getline(ss, ln, ',');
        getline(ss, mail, ',');
        getline(ss, mob, ',');
        getline(ss, loc, ',');

        if (uname == username && pass == password) {
            infile.close();
            cout << "Login successful!" << endl;
            return true;
        }
    }

    infile.close();
    cout << "Invalid username or password!" << endl;
    return false;
}

// Display all users
void displayAllUsers() {
    ifstream infile("user.txt");
    if (!infile) {
        cerr << "Error opening file for reading!" << endl;
        return;
    }

    string line;
    cout << left << setw(15) << "Username"
         << setw(15) << "Password"
         << setw(15) << "First Name"
         << setw(15) << "Last Name"
         << setw(25) << "Email"
         << setw(15) << "Mobile"
         << setw(15) << "Location" << endl;
    cout << string(110, '-') << endl;

    while (getline(infile, line)) {
        stringstream ss(line);
        string uname, pass, fn, ln, mail, mob, loc;

        getline(ss, uname, ',');
        getline(ss, pass, ',');
        getline(ss, fn, ',');
        getline(ss, ln, ',');
        getline(ss, mail, ',');
        getline(ss, mob, ',');
        getline(ss, loc, ',');

        UserDetails user(uname, pass, fn, ln, mail, mob, loc);
        user.display();
    }

    infile.close();
}


int main() {
    int choice;
    do {
        cout << "\n--- User Management System ---\n";
        cout << "1. Signup\n";
        cout << "2. Login\n";
        cout << "3. Display All Users\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                signup();
                break;
            case 2: {
                string uname, pass;
                cout << "Enter Username: "; cin >> uname;
                cout << "Enter Password: "; cin >> pass;
                login(uname, pass);
                break;
            }
            case 3:
                displayAllUsers();
                break;
            case 4:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice! Try again." << endl;
        }
    } while (choice != 4);

    return 0;
}
