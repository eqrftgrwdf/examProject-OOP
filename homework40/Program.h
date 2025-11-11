#pragma once
#include <iostream>
#include <string>
using namespace std;

class Question {
    string text;
    string answers[4];
    char correct = 'a';
public:
    void create(int index) {
        cout << "\nQuestion " << index + 1 << ": ";
        getline(cin, text);
        cout << "\nOption " << 'a' << ": ";
        getline(cin, answers[0]);
        cout << "Option " << 'b' << ": ";
        getline(cin, answers[1]);
        cout << "Option " << 'c' << ": ";
        getline(cin, answers[2]);
        cout << "Option " << 'd' << ": ";
        getline(cin, answers[3]);

        while (true) {
            cout << "\nEnter correct answer (a, b, c, d): ";
            string input;
            getline(cin, input);
            if (input.length() != 1) {
                cout << "Invalid input\n";
                continue;
            }
            char c = input[0];
            if (c != 'a' && c != 'b' && c != 'c' && c != 'd') {
                cout << "Invalid input\n";
                continue;
            }
            correct = c;
            break;
        }
    }
    void show() const {
        cout << text << endl << endl;
        cout << 'a' << ") " << answers[0] << endl;
        cout << 'b' << ") " << answers[1] << endl;
        cout << 'c' << ") " << answers[2] << endl;
        cout << 'd' << ") " << answers[3] << endl;
    }
    bool check(char ans) const { return ans == correct; }
};

class Test {
    string topic;
    Question* questions = nullptr;
    int questionCount = 0;
public:
    ~Test() { delete[] questions; }

    void create() {
        system("cls");
        while (true) {
            cout << "Enter test topic: ";
            getline(cin, topic);
            if (topic.empty()) {
                cout << "\nTopic cannot be empty\n\n";
                continue;
            }
            break;
        }

        while (true) {
            cout << "Quantity of questions: ";
            cin >> questionCount;

            if (cin.fail() || questionCount < 1) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }
            cin.ignore(1000, '\n');
            break;
        }

        questions = new Question[questionCount];
        for (int i = 0; i < questionCount; i++) {
            questions[i].create(i);
        }
        cout << "\nTest (" << topic << ") created!\n";
        cout << "\n> ";
        cin.ignore();
    }
    void showTopic(int index) const {
        cout << index + 1 << ". " << topic << endl;
    }
    string getTopic() const { return topic; }
    void take() const {
        if (!questions || questionCount == 0) {
            cout << "This test has no questions\n";
            return;
        }
        int score = 0;
        for (int i = 0; i < questionCount; i++) {
            cout << "\n" << i + 1 << ". ";
            questions[i].show();
            char ans;
            while (true) {
                cout << "\n> ";
                string input;
                getline(cin, input);
                if (input.length() != 1) {
                    cout << "Invalid input\n";
                    continue;
                }
                ans = input[0];
                if (ans != 'a' && ans != 'b' && ans != 'c' && ans != 'd') {
                    cout << "Invalid input\n";
                    continue;
                }
                break;
            }
            if (questions[i].check(ans)) score++;
        }
        cout << "\nResult: " << score << "/" << questionCount << " correct answers\n";
        cout << "\n> ";
        cin.ignore(1000, '\n');
    }
};

class Program {
    Test** tests = nullptr;
    int testCount = 0;
    const string ADMIN_PASSWORD = "123";

    void createTest() {
        Test** newTests = new Test * [testCount + 1];

        for (int i = 0; i < testCount; i++) {
            newTests[i] = tests[i];
        }

        newTests[testCount] = new Test();
        newTests[testCount]->create();

        delete[] tests;
        tests = newTests;
        testCount++;
    }
    void showTests() const {
        if (testCount == 0) {
            system("cls");
            cout << "No tests available\n";
            return;
        }
        system("cls");
        cout << endl;
        for (int i = 0; i < testCount; i++) {
            tests[i]->showTopic(i);
        }
    }
    void deleteTest() {
        showTests();
        if (testCount == 0) return;
        int num;
        while (true) {
            cout << "\nEnter test number to delete: ";
            cin >> num;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input\n";
                continue;
            }
            if (num < 1 || num > testCount) {
                cin.ignore(1000, '\n');
                cout << "Out of range\n";
                continue;
            }
            cin.ignore(1000, '\n');
            break;
        }
        delete tests[num - 1];

        for (int i = num - 1; i < testCount - 1; i++) {
            tests[i] = tests[i + 1];
        }

        testCount--;
        Test** newTests = nullptr;
        if (testCount > 0) {
            newTests = new Test* [testCount];
            for (int i = 0; i < testCount; i++) {
                newTests[i] = tests[i];
            }
        }

        delete[] tests;
        tests = newTests;
        cout << "\nTest deleted\n";
    }

    void adminMenu() {
        int choice;
        while (true) {
            while (true) {
                system("cls");
                cout << "\nADMIN MENU:\n";
                cout << "1. Create test\n2. Show tests\n3. Delete test\n4. Exit\n";
                cout << "\n> ";
                cin >> choice;

                if (cin.fail() || choice < 1 || choice > 4) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    system("cls");
                    continue;
                }
                cin.ignore(1000, '\n');
                break;
            }

            if (choice == 1) {
                createTest();
            }
            else if (choice == 2) {
                showTests();
                cout << "\n> ";
                cin.ignore();
            }
            else if (choice == 3) {
                deleteTest();
                cout << "\n> ";
                cin.ignore();
            }
            else if (choice == 4) return;
        }
    }
    void guestMenu() {
        int choice;
        while (true) {
            while (true) {
                system("cls");
                cout << "\nGUEST MENU:\n\n";
                cout << "1. Take a test\n2. Show tests\n3. Exit\n";
                cout << "\n> ";
                cin >> choice;

                if (cin.fail() || choice < 1 || choice > 3) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    system("cls");
                    cout << "Invalid input\n";
                    continue;
                }
                cin.ignore(1000, '\n');
                break;
            }

            if (choice == 1) {
                takeTest();
            }
            else if (choice == 2) {
                showTests();
                cout << "\n> ";
                cin.ignore();
            }
            else if (choice == 3) return;
        }
    }
    void takeTest() {
        showTests();
        if (testCount == 0) {
            cout << "\n> ";
            cin.ignore(1000, '\n');
            return;
        }
        int num;
        while (true) {
            cout << "\nChoose test number: ";
            cin >> num;

            if (cin.fail() || num < 1 || num > testCount) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input\n";
                continue;
            }
            cin.ignore(1000, '\n');
            break;
        }
        tests[num - 1]->take();
    }

public:
    ~Program() {
        for (int i = 0; i < testCount; i++) {
            delete tests[i];
        }
        delete[] tests;
    }

    void menu() {
        int choice;
        while (true) {
            while (true) {
                system("cls");
                cout << "\nUSER SELECTION:\n\n";
                cout << "1. Admin\n2. Guest\n3. Exit\n";
                cout << "\n> ";
                cin >> choice;

                if (cin.fail() || choice < 1 || choice > 3) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    system("cls");
                    continue;
                }
                cin.ignore(1000, '\n');
                break;
            }

            if (choice == 1) {
                system("cls");
                string password;
                cout << "Enter password: ";
                cin >> password;
                cin.ignore(1000, '\n');
                if (password == ADMIN_PASSWORD) {
                    adminMenu();
                }
                else {
                    cout << "\nWrong password!\n";
                    cout << "\n> ";
                    cin.ignore();
                }
            }
            else if (choice == 2) {
                guestMenu();
            }
            else if (choice == 3) {
                system("cls");
                cout << "\nApp break\n";
                break;
            }
        }
    }
};