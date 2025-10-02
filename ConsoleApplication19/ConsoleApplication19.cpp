// ConsoleApplication19.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>
using namespace std;

int toInt(const string& s) {
    if (s.empty()) throw invalid_argument("Empty string");

    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (!(c >= '0' && c <= '9') && !(c == '-' && i == 0)) {
            throw invalid_argument("String is not a number: " + s);
        }
    }
    return stoi(s);
}

void process(const string& filename) {
    try {
        throw runtime_error("Test exception inside process()");
    }
    catch (const exception& e) {
        ofstream fout(filename, ios::app);
        fout << e.what() << endl;
        fout.close();
        throw;
    }
}

void checkPassword(const string& pass) {
    if (pass.size() < 8) {
        throw invalid_argument("Password must be at least 8 characters long");
    }
    bool hasDigit = false;
    for (char c : pass) {
        if (c >= '0' && c <= '9') {
            hasDigit = true;
            break;
        }
    }
    if (!hasDigit) {
        throw invalid_argument("Password must contain at least one digit");
    }
}

class AgeException : public exception {
private:
    int age;
    string msg;
public:
    AgeException(int a) : age(a) {
        msg = "AgeException: age = " + to_string(age) + " (must be >= 18)";
    }
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

void vote(const string& candidate, int age) {
    if (age < 18) {
        throw AgeException(age);
    }
    cout << "You voted for " << candidate << endl;
}


int main() {
    try {
        cout << "Task 1: toInt()\n";
        cout << "123 -> " << toInt("123") << endl;

        cout << "\nTask 2: process()\n";
        try {
            process("errors.txt");
        }
        catch (const exception& e) {
            cout << "Caught exception from process(): " << e.what() << endl;
        }

        cout << "\nTask 3: checkPassword()\n";
        checkPassword("pass1234");
        cout << "Password OK\n";

        cout << "\nTask 4: vote()\n";
        vote("Candidate A", 20);

    }
    catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }

    return 0;
}
