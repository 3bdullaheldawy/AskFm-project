#include <iostream>
#include <string>
#include <vector>
#include <fstream>

#define ll long long
#define dd double

using namespace std;

struct UserStruct {
    int id;
    string username;
    string password;
};

struct QuestionStruct {
    int id;
    int from;
    int to;
    string text;
};

struct AnswerStruct {
    int id;
    int q_id;
    int from;
    int to;
    string text;
};

vector<UserStruct> users;
vector<QuestionStruct> questions;
vector<AnswerStruct> answers;

class User {
protected:
    UserStruct x;
public:
    void setId(int _id) { x.id = _id; }
    int getId() { return x.id; }

    void setUsername(string _username) { x.username = _username; }
    string getUsername() { return x.username; }

    void setPassword(string _password) { x.password = _password; }
    string getPassword() { return x.password; }

    void addUser(UserStruct y) {
        fstream Usersfile("Users.txt", ios::app);
        if (Usersfile.is_open()) {
            Usersfile << y.id << " " << y.username << " " << y.password << "\n";
            users.push_back(y);
            Usersfile.close();
        }
        else cout << "Error opening Users file.\n";
    }

    void loadUsers() {
        users.clear();
        fstream Usersfile("Users.txt", ios::in);
        if (Usersfile.is_open()) {
            UserStruct u;
            while (Usersfile >> u.id >> u.username >> u.password) {
                users.push_back(u);
            }
            Usersfile.close();
        }
        else cout << "Error opening Users file.\n";
    }

    bool usernameExists(string username) {
        for (int i = 0; i < users.size(); i++)
            if (users[i].username == username) return true;
        return false;
    }
};

class Question {
protected:
    QuestionStruct x;
public:
    void setId(int _id) { x.id = _id; }
    int getId() { return x.id; }

    void setFrom(int _from) { x.from = _from; }
    int getFrom() { return x.from; }

    void setTo(int _to) { x.to = _to; }
    int getTo() { return x.to; }

    void setText(string _text) { x.text = _text; }
    string getText() { return x.text; }

    void addQuestion(QuestionStruct y) {
        fstream Questionsfile("Questions.txt", ios::app);
        if (Questionsfile.is_open()) {
            Questionsfile << y.id << " " << y.from << " " << y.to << " " << y.text << "\n";
            questions.push_back(y);
            Questionsfile.close();
        }
        else cout << "Error opening Questions file.\n";
    }

    void loadQuestions() {
        questions.clear();
        fstream Questionsfile("Questions.txt", ios::in);
        if (Questionsfile.is_open()) {
            QuestionStruct q;
            while (Questionsfile >> q.id >> q.from >> q.to) {
                Questionsfile.ignore();
                getline(Questionsfile, q.text);
                questions.push_back(q);
            }
            Questionsfile.close();
        }
        else cout << "Error opening Questions file.\n";
    }
};

class Answer {
protected:
    AnswerStruct x;
public:
    void setId(int _id) { x.id = _id; }
    int getId() { return x.id; }

    void setQId(int _q_id) { x.q_id = _q_id; }
    int getQId() { return x.q_id; }

    void setFrom(int _from) { x.from = _from; }
    int getFrom() { return x.from; }

    void setTo(int _to) { x.to = _to; }
    int getTo() { return x.to; }

    void setText(string _text) { x.text = _text; }
    string getText() { return x.text; }

    void addAnswer(AnswerStruct y) {
        fstream Answersfile("Answers.txt", ios::app);
        if (Answersfile.is_open()) {
            Answersfile << y.id << " " << y.q_id << " " << y.from << " " << y.to << " " << y.text << "\n";
            answers.push_back(y);
            Answersfile.close();
        }
        else cout << "Error opening Answers file.\n";
    }

    void loadAnswers() {
        answers.clear();
        fstream Answersfile("Answers.txt", ios::in);
        if (Answersfile.is_open()) {
            AnswerStruct a;
            while (Answersfile >> a.id >> a.q_id >> a.from >> a.to) {
                Answersfile.ignore();
                getline(Answersfile, a.text);
                answers.push_back(a);
            }
            Answersfile.close();
        }
        else cout << "Error opening Answers file.\n";
    }
};

UserStruct signup() {
    User u;
    u.loadUsers();
    UserStruct newUser;
    cout << "Enter username: ";
    while (true) {
        cin >> newUser.username;
        if (!u.usernameExists(newUser.username)) break;
        cout << "Username exists, enter another: ";
    }
    cout << "Enter password: ";
    cin >> newUser.password;

    if (users.empty()) newUser.id = 1;
    else newUser.id = users.back().id + 1;

    u.addUser(newUser);
    cout << "Signup successful! Welcome, " << newUser.username << "\n";
    return newUser;
}

UserStruct login() {
    User u;
    u.loadUsers();
    UserStruct userLogin;
    bool found = false;
    while (!found) {
        cout << "Username: "; cin >> userLogin.username;
        cout << "Password: "; cin >> userLogin.password;
        for (int i = 0; i < users.size(); i++) {
            if (users[i].username == userLogin.username &&
                users[i].password == userLogin.password) {
                userLogin.id = users[i].id;
                found = true;
                break;
            }
        }
        if (!found) cout << "Invalid credentials. Try again.\n";
    }
    cout << "Login successful!\n";
    return userLogin;
}

void displayAllQuestions() {
    Question q;
    q.loadQuestions();
    for (int i = 0; i < questions.size(); i++) {
        cout << "ID: " << questions[i].id
            << " From: " << questions[i].from
            << " To: " << questions[i].to
            << " Text: " << questions[i].text << "\n";
    }
}

void displayAllAnswers() {
    Answer a;
    a.loadAnswers();
    for (int i = 0; i < answers.size(); i++) {
        cout << "ID: " << answers[i].id
            << " Q_ID: " << answers[i].q_id
            << " From: " << answers[i].from
            << " To: " << answers[i].to
            << " Text: " << answers[i].text << "\n";
    }
}

void displayAnswersOfQuestion(int qid) {
    Answer a;
    a.loadAnswers();
    bool found = false;
    for (int i = 0; i < answers.size(); i++) {
        if (answers[i].q_id == qid) {
            cout << "ID: " << answers[i].id
                << " From: " << answers[i].from
                << " To: " << answers[i].to
                << " Text: " << answers[i].text << "\n";
            found = true;
        }
    }
    if (!found) cout << "No answers for this question.\n";
}

void displayQuestionsOfUser(int uid) {
    Question q;
    q.loadQuestions();
    bool found = false;
    for (int i = 0; i < questions.size(); i++) {
        if (questions[i].from == uid) {
            cout << "ID: " << questions[i].id
                << " To: " << questions[i].to
                << " Text: " << questions[i].text << "\n";
            found = true;
        }
    }
    if (!found) cout << "User has not asked any questions.\n";
}

void displayAnswersOfUser(int uid) {
    Answer a;
    a.loadAnswers();
    bool found = false;
    for (int i = 0; i < answers.size(); i++) {
        if (answers[i].from == uid) {
            cout << "ID: " << answers[i].id
                << " Q_ID: " << answers[i].q_id
                << " To: " << answers[i].to
                << " Text: " << answers[i].text << "\n";
            found = true;
        }
    }
    if (!found) cout << "User has not answered any questions.\n";
}

void displayQuestionsToUser(int uid) {
    Question q;
    q.loadQuestions();
    bool found = false;
    for (int i = 0; i < questions.size(); i++) {
        if (questions[i].to == uid) {
            cout << "ID: " << questions[i].id
                << " From: " << questions[i].from
                << " Text: " << questions[i].text << "\n";
            found = true;
        }
    }
    if (!found) cout << "No questions sent to this user.\n";
}

void menu(UserStruct u) {
    int choice;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Display all Questions\n";
        cout << "2. Display all Answers\n";
        cout << "3. Display Answers of a Question\n";
        cout << "4. Display Questions of a User\n";
        cout << "5. Display Answers of a User\n";
        cout << "6. Display Questions sent to a User\n";
        cout << "7. Ask a Question\n";
        cout << "8. Answer a Question\n";
        cout << "9. Delete a Question\n";
        cout << "10. Delete an Answer\n";
        cout << "11. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
        case 1: displayAllQuestions(); break;
        case 2: displayAllAnswers(); break;
        case 3: {
            int qid; cout << "Enter Question ID: "; cin >> qid;
            displayAnswersOfQuestion(qid); break;
        }
        case 4: {
            int uid; cout << "Enter User ID: "; cin >> uid;
            displayQuestionsOfUser(uid); break;
        }
        case 5: {
            int uid; cout << "Enter User ID: "; cin >> uid;
            displayAnswersOfUser(uid); break;
        }
        case 6: {
            int uid; cout << "Enter User ID: "; cin >> uid;
            displayQuestionsToUser(uid); break;
        }
        case 7: {
            Question q;
            q.loadQuestions();
            QuestionStruct qs;
            cout << "Enter User ID to ask: "; cin >> qs.to;
            qs.from = u.id;
            cin.ignore();
            cout << "Enter question text: "; getline(cin, qs.text);
            if (questions.empty()) qs.id = 1;
            else qs.id = questions.back().id + 1;
            q.addQuestion(qs);
            cout << "Question sent.\n"; break;
        }
        case 8: {
            Answer a;
            a.loadAnswers();
            AnswerStruct ans;
            cout << "Enter Question ID to answer: "; cin >> ans.q_id;
            ans.from = u.id;
            for (int i = 0; i < questions.size(); i++)
                if (questions[i].id == ans.q_id) ans.to = questions[i].from;
            cin.ignore();
            cout << "Enter answer text: "; getline(cin, ans.text);
            if (answers.empty()) ans.id = 1;
            else ans.id = answers.back().id + 1;
            a.addAnswer(ans);
            cout << "Answer saved.\n"; break;
        }
        case 9: {
            int qid; cout << "Enter Question ID to delete: "; cin >> qid;
            Question q;
            q.loadQuestions();
            for (int i = 0; i < questions.size(); i++) {
                if (questions[i].id == qid && questions[i].from == u.id) {
                    questions.erase(questions.begin() + i);
                    ofstream ofs("Questions.txt", ios::trunc);
                    for (int j = 0; j < questions.size(); j++)
                        ofs << questions[j].id << " " << questions[j].from << " " << questions[j].to << " " << questions[j].text << "\n";
                    ofs.close();
                    cout << "Question deleted.\n";
                    break;
                }
            } break;
        }
        case 10: {
            int aid; cout << "Enter Answer ID to delete: "; cin >> aid;
            Answer a;
            a.loadAnswers();
            for (int i = 0; i < answers.size(); i++) {
                if (answers[i].id == aid && answers[i].from == u.id) {
                    answers.erase(answers.begin() + i);
                    ofstream ofs("Answers.txt", ios::trunc);
                    for (int j = 0; j < answers.size(); j++)
                        ofs << answers[j].id << " " << answers[j].q_id << " " << answers[j].from << " " << answers[j].to << " " << answers[j].text << "\n";
                    ofs.close();
                    cout << "Answer deleted.\n";
                    break;
                }
            } break;
        }
        case 11: cout << "Logging out...\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 11);
}

int main() {
    cout << "--- Welcome to AskFM ---\n";
    cout << "1. Signup\n2. Login\nEnter choice: ";
    int x; cin >> x;
    UserStruct u;
    if (x == 1) u = signup();
    else if (x == 2) u = login();
    else { cout << "Invalid choice\n"; return 0; }

    menu(u);

    cout << "\nPress any key to exit...\n";
    system("pause");
    return 0;
}
