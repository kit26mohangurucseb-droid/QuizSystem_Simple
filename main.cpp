// ======================================================
//   ONLINE QUIZ MANAGEMENT SYSTEM  (C++ OOP Mini Project)
//   Admin login  ->  username: admin   password: admin123
// ======================================================
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <random>
#include <ctime>
#include <iomanip>
#include <cstdlib>
using namespace std;

// ---------------- helper functions ----------------
string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nBye!\n"; exit(0); }
    return s;
}

int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        string s = readLine(prompt);
        int v = atoi(s.c_str());
        if (!s.empty() && v >= lo && v <= hi) return v;
        cout << "  Enter a number between " << lo << " and " << hi << ".\n";
    }
}

string clean(string s) {                  // '|' is used as separator in files
    for (size_t i = 0; i < s.size(); i++) if (s[i] == '|') s[i] = '/';
    return s;
}

vector<string> split(const string& s, char d) {
    vector<string> parts;
    string item;
    stringstream ss(s);
    while (getline(ss, item, d)) parts.push_back(item);
    return parts;
}

void line() { cout << "------------------------------------------------\n"; }

void title(const string& t) {
    cout << "\n================================================\n"
         << "  " << t << "\n"
         << "================================================\n";
}

// ---------------- Question class ----------------
class Question {
private:
    string text;
    string opt[4];
    int correct;                          // 1 to 4
public:
    Question() : correct(1) {}
    Question(string t, string a, string b, string c, string d, int ans) {
        text = clean(t);
        opt[0] = clean(a); opt[1] = clean(b); opt[2] = clean(c); opt[3] = clean(d);
        correct = ans;
    }
    int getCorrect() const { return correct; }
    bool check(int ans) const { return ans == correct; }

    void display(int no) const {
        cout << "\nQ" << no << ". " << text << "\n";
        for (int i = 0; i < 4; i++) cout << "   " << (i + 1) << ") " << opt[i] << "\n";
    }
    string toFile() const {
        stringstream ss;
        ss << text << "|" << opt[0] << "|" << opt[1] << "|" << opt[2] << "|" << opt[3] << "|" << correct;
        return ss.str();
    }
    static bool fromFile(const string& l, Question& q) {
        vector<string> p = split(l, '|');
        if (p.size() != 6) return false;
        q = Question(p[0], p[1], p[2], p[3], p[4], atoi(p[5].c_str()));
        return true;
    }
    friend ostream& operator<<(ostream& os, const Question& q) {   // operator overloading
        os << q.text << "  (Ans: " << q.correct << ")";
        return os;
    }
};

// ---------------- Result class ----------------
class Result {
public:
    string username;
    int score, total;
    Result() : score(0), total(0) {}
    Result(string u, int s, int t) : username(u), score(s), total(t) {}
    double percent() const { return total == 0 ? 0 : score * 100.0 / total; }
    string toFile() const {
        stringstream ss;
        ss << username << "|" << score << "|" << total;
        return ss.str();
    }
};

// ---------------- User classes (inheritance) ----------------
class QuizSystem;

class User {                                   // abstract base class
protected:
    string username, password;
public:
    User(string u, string p) : username(u), password(p) {}
    virtual ~User() {}
    virtual void menu(QuizSystem& qs) = 0;     // pure virtual
    virtual string role() const = 0;
    string getUsername() const { return username; }
    bool checkPassword(const string& p) const { return password == p; }
    string toFile() const { return role() + "|" + username + "|" + password; }
};

class Admin : public User {
public:
    Admin(string u, string p) : User(u, p) {}
    void menu(QuizSystem& qs);
    string role() const { return "ADMIN"; }
};

class Student : public User {
public:
    Student(string u, string p) : User(u, p) {}
    void menu(QuizSystem& qs);
    string role() const { return "STUDENT"; }
};

// ---------------- QuizSystem class (stores everything) ----------------
class QuizSystem {
private:
    vector<User*> users;
    vector<Question> questions;
    vector<Result> results;
    friend class Admin;                        // Admin and Student can use private data
    friend class Student;

    void addSampleQuestions() {
        questions.push_back(Question("Which operator is used to access members through a pointer?", ".", "->", "::", "&", 2));
        questions.push_back(Question("Which symbol is used for inheritance in C++?", ":", "->", "::", "=>", 1));
        questions.push_back(Question("Which of these is NOT an OOP concept?", "Encapsulation", "Polymorphism", "Compilation", "Inheritance", 3));
        questions.push_back(Question("Default access specifier of a class is?", "public", "private", "protected", "friend", 2));
        questions.push_back(Question("Which feature gives runtime polymorphism?", "Inline function", "Virtual function", "Macro", "Template", 2));
        questions.push_back(Question("Which header file is needed for cout?", "<stdio.h>", "<iostream>", "<string>", "<conio.h>", 2));
        questions.push_back(Question("A constructor has which return type?", "int", "void", "No return type", "bool", 3));
        questions.push_back(Question("Binding data and functions together is called?", "Inheritance", "Abstraction", "Encapsulation", "Polymorphism", 3));
        questions.push_back(Question("Which block handles an exception?", "try", "catch", "throw", "finally", 2));
        questions.push_back(Question("A class with a pure virtual function is called?", "Final class", "Static class", "Abstract class", "Friend class", 3));
    }

public:
    QuizSystem() {
        ifstream u("users.txt");
        string l;
        while (getline(u, l)) {
            vector<string> p = split(l, '|');
            if (p.size() != 3) continue;
            if (p[0] == "ADMIN") users.push_back(new Admin(p[1], p[2]));
            else users.push_back(new Student(p[1], p[2]));
        }
        if (users.empty()) users.push_back(new Admin("admin", "admin123"));

        ifstream q("questions.txt");
        if (!q) addSampleQuestions();
        while (getline(q, l)) {
            Question qu;
            if (Question::fromFile(l, qu)) questions.push_back(qu);
        }

        ifstream r("results.txt");
        while (getline(r, l)) {
            vector<string> p = split(l, '|');
            if (p.size() == 3) results.push_back(Result(p[0], atoi(p[1].c_str()), atoi(p[2].c_str())));
        }
        save();
    }
    ~QuizSystem() { for (size_t i = 0; i < users.size(); i++) delete users[i]; }

    void save() const {                        // file handling
        ofstream u("users.txt");
        for (size_t i = 0; i < users.size(); i++) u << users[i]->toFile() << "\n";
        ofstream q("questions.txt");
        for (size_t i = 0; i < questions.size(); i++) q << questions[i].toFile() << "\n";
        ofstream r("results.txt");
        for (size_t i = 0; i < results.size(); i++) r << results[i].toFile() << "\n";
    }

    bool exists(const string& name) const {
        for (size_t i = 0; i < users.size(); i++)
            if (users[i]->getUsername() == name) return true;
        return false;
    }

    User* login(const string& name, const string& pass) {
        for (size_t i = 0; i < users.size(); i++)
            if (users[i]->getUsername() == name && users[i]->checkPassword(pass)) return users[i];
        return 0;
    }

    void registerStudent() {
        title("STUDENT REGISTRATION");
        string name = readLine("Username: ");
        if (name.size() < 3 || name.find(' ') != string::npos || name.find('|') != string::npos) {
            cout << "  Username must be 3+ characters, no spaces.\n";
            return;
        }
        if (exists(name)) { cout << "  Username already taken.\n"; return; }
        string pass = readLine("Password: ");
        if (pass.size() < 4 || pass.find('|') != string::npos) {
            cout << "  Password must be 4+ characters.\n";
            return;
        }
        users.push_back(new Student(name, pass));
        save();
        cout << "  Registered successfully! Now login.\n";
    }
};

// ---------------- Admin menu ----------------
void Admin::menu(QuizSystem& qs) {
    while (true) {
        title("ADMIN MENU");
        cout << "  1. Add Question\n  2. View Questions\n  3. Delete Question\n"
             << "  4. View All Results\n  5. View Students\n  6. Logout\n";
        line();
        int ch = readInt("Enter choice: ", 1, 6);

        if (ch == 1) {
            string t = readLine("Question : ");
            string a = readLine("Option 1 : ");
            string b = readLine("Option 2 : ");
            string c = readLine("Option 3 : ");
            string d = readLine("Option 4 : ");
            int ans = readInt("Correct option (1-4): ", 1, 4);
            qs.questions.push_back(Question(t, a, b, c, d, ans));
            qs.save();
            cout << "  Question added.\n";
        } else if (ch == 2) {
            title("ALL QUESTIONS");
            for (size_t i = 0; i < qs.questions.size(); i++)
                cout << "  " << (i + 1) << ". " << qs.questions[i] << "\n";
            if (qs.questions.empty()) cout << "  No questions.\n";
        } else if (ch == 3) {
            if (qs.questions.empty()) { cout << "  No questions.\n"; continue; }
            for (size_t i = 0; i < qs.questions.size(); i++)
                cout << "  " << (i + 1) << ". " << qs.questions[i] << "\n";
            int n = readInt("Question number to delete (0 = cancel): ", 0, (int)qs.questions.size());
            if (n > 0) {
                qs.questions.erase(qs.questions.begin() + (n - 1));
                qs.save();
                cout << "  Deleted.\n";
            }
        } else if (ch == 4) {
            title("ALL RESULTS");
            for (size_t i = 0; i < qs.results.size(); i++)
                cout << "  " << qs.results[i].username << "  -  " << qs.results[i].score << "/"
                     << qs.results[i].total << "  (" << qs.results[i].percent() << "%)\n";
            if (qs.results.empty()) cout << "  No results yet.\n";
        } else if (ch == 5) {
            title("STUDENTS");
            int c = 0;
            for (size_t i = 0; i < qs.users.size(); i++)
                if (qs.users[i]->role() == "STUDENT") cout << "  " << (++c) << ". " << qs.users[i]->getUsername() << "\n";
            if (c == 0) cout << "  No students yet.\n";
        } else return;
        readLine("\nPress Enter to continue...");
    }
}

// ---------------- Student menu ----------------
void Student::menu(QuizSystem& qs) {
    while (true) {
        title("STUDENT MENU  -  " + username);
        cout << "  1. Take Quiz\n  2. My Results\n  3. Logout\n";
        line();
        int ch = readInt("Enter choice: ", 1, 3);

        if (ch == 1) {
            if (qs.questions.empty()) { cout << "  No questions available.\n"; continue; }
            vector<Question> pool = qs.questions;
            int total = (int)pool.size();
            int n = readInt("How many questions? (1-" + to_string(total) + "): ", 1, total);
            mt19937 rng((unsigned)time(0));
            shuffle(pool.begin(), pool.end(), rng);

            int score = 0;
            for (int i = 0; i < n; i++) {
                pool[i].display(i + 1);
                int ans = readInt("Your answer (1-4): ", 1, 4);
                if (pool[i].check(ans)) { score++; cout << "  Correct!\n"; }
                else cout << "  Wrong! Correct answer: option " << pool[i].getCorrect() << "\n";
            }
            Result r(username, score, n);
            qs.results.push_back(r);
            qs.save();
            title("QUIZ COMPLETED");
            cout << "  Score      : " << score << " / " << n << "\n"
                 << "  Percentage : " << r.percent() << "%\n"
                 << "  Result     : " << (r.percent() >= 40 ? "PASS" : "FAIL") << "\n";
        } else if (ch == 2) {
            title("MY RESULTS");
            int c = 0;
            for (size_t i = 0; i < qs.results.size(); i++)
                if (qs.results[i].username == username) {
                    cout << "  " << (++c) << ". " << qs.results[i].score << "/" << qs.results[i].total
                         << "  (" << qs.results[i].percent() << "%)\n";
                }
            if (c == 0) cout << "  You have not taken any quiz yet.\n";
        } else return;
        readLine("\nPress Enter to continue...");
    }
}

// ---------------- main ----------------
int main() {
    cout << fixed << setprecision(1);   // show percentages with 1 decimal
    QuizSystem qs;
    while (true) {
        title("ONLINE QUIZ MANAGEMENT SYSTEM");
        cout << "  1. Login\n  2. Register (Student)\n  3. Exit\n";
        line();
        int ch = readInt("Enter choice: ", 1, 3);

        if (ch == 1) {
            string u = readLine("Username: ");
            string p = readLine("Password: ");
            User* user = qs.login(u, p);
            if (user) user->menu(qs);          // polymorphism: Admin or Student menu
            else cout << "  Invalid username or password.\n";
        } else if (ch == 2) {
            qs.registerStudent();
        } else {
            cout << "\n  Thank you! Goodbye.\n";
            return 0;
        }
    }
}
