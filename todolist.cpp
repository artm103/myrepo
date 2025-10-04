#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <windows.h>
#include <limits>

using namespace std;

struct Task {
    string text;
    string date; // дд.мм.гггг
    bool done;
};

vector<Task> tasks;

string getToday() {
    time_t t = time(nullptr);
    tm *now = localtime(&t);
    char buf[11];
    strftime(buf, sizeof(buf), "%d.%m.%Y", now);
    return string(buf);
}

string getTomorrow() {
    time_t t = time(nullptr) + 24 * 60 * 60;
    tm *now = localtime(&t);
    char buf[11];
    strftime(buf, sizeof(buf), "%d.%m.%Y", now);
    return string(buf);
}

// Перевод даты дд.мм.гггг в число для сортировки
int dateToInt(const string &date) {
    int d, m, y;
    if (sscanf(date.c_str(), "%d.%d.%d", &d, &m, &y) == 3) {
        return y * 10000 + m * 100 + d;
    }
    return 0;
}

void saveToFile(const string &filename) {
    ofstream out(filename);
    for (auto &t : tasks) {
        out << t.done << "|" << t.date << "|" << t.text << "\n";
    }
    out.close();
}

void loadFromFile(const string &filename) {
    tasks.clear();
    ifstream in(filename);
    if (!in.is_open()) return;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Task t;
        t.done = (line[0] == '1');
        size_t pos1 = line.find('|', 2);
        if (pos1 != string::npos) {
            t.date = line.substr(2, pos1 - 2);
            t.text = line.substr(pos1 + 1);
            tasks.push_back(t);
        }
    }
    in.close();
}

// Цвета
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

void showTasks(const string &filterDate = "") {
    if (tasks.empty()) {
        cout << RED << "Задач пока нет!\n" << RESET;
        return;
    }

    // сортируем по дате
    vector<Task> sorted = tasks;
    sort(sorted.begin(), sorted.end(), [](const Task &a, const Task &b) {
        return dateToInt(a.date) < dateToInt(b.date);
    });

    bool found = false;
    cout << CYAN << "\n----------- СПИСОК ЗАДАЧ -----------\n" << RESET;
    for (size_t i = 0; i < sorted.size(); i++) {
        if (filterDate.empty() || sorted[i].date == filterDate) {
            cout << YELLOW << i + 1 << ". "
                 << (sorted[i].done ? GREEN "[Выполнено] " : "[ ] ")
                 << sorted[i].text 
                 << "  (" << sorted[i].date << ")" << RESET << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << RED << "Нет задач по выбранному фильтру!\n" << RESET;
    }
    cout << CYAN << "------------------------------------\n" << RESET;
}

void addTask() {
    cin.ignore(); // очищаем старый Enter от меню
    cout << "Введите новую задачу: ";
    string text;
    getline(cin, text);

    cout << "Выберите дату:\n";
    cout << "1. Сегодня\n2. Завтра\n3. Другая (дд.мм.гггг)\nВаш выбор: ";
    int choice;
    cin >> choice;
    string date;

    if (choice == 1) {
        date = getToday();
    } else if (choice == 2) {
        date = getTomorrow();
    } else {
        cout << "Введите дату (дд.мм.гггг): ";
        cin >> date;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // <<< ВАЖНО! очищаем буфер
    }

    tasks.push_back({text, date, false});
    cout << GREEN << "Задача добавлена на " << date << "!\n" << RESET;
}


void removeTask() {
    showTasks();
    cout << "Введите номер задачи для удаления: ";
    int n; cin >> n;
    if (n > 0 && n <= (int)tasks.size()) {
        tasks.erase(tasks.begin() + (n - 1));
        cout << RED << "Задача удалена!\n" << RESET;
    } else {
        cout << "Некорректный номер!\n";
    }
}

void markTask() {
    showTasks();
    cout << "Введите номер задачи для отметки как выполненной: ";
    int n; cin >> n;
    if (n > 0 && n <= (int)tasks.size()) {
        tasks[n - 1].done = true;
        cout << GREEN << "Задача отмечена как выполненная!\n" << RESET;
    } else {
        cout << "Некорректный номер!\n";
    }
}

int main() {
    string filename = "tasks.txt";
    loadFromFile(filename);
    SetConsoleOutputCP(65001); // включаем UTF-8
    SetConsoleCP(65001);

    cout << CYAN << "Задачи на сегодня (" << getToday() << "):" << RESET << "\n";
    showTasks(getToday());

    int choice;
    do {
        cout << CYAN << "\n----------- МЕНЮ -----------\n" << RESET;
        cout << YELLOW << "1. Показать все задачи\n";
        cout << "2. Показать задачи на сегодня\n";
        cout << "3. Добавить задачу\n";
        cout << "4. Удалить задачу\n";
        cout << "5. Отметить задачу выполненной\n";
        cout << "6. Сохранить и выйти\n" << RESET;
        cout << CYAN << "-----------------------------\n" << RESET;
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
            case 1: showTasks(); break;
            case 2: showTasks(getToday()); break;
            case 3: addTask(); break;
            case 4: removeTask(); break;
            case 5: markTask(); break;
            case 6: saveToFile(filename); cout << "Сохранение...\n"; break;
            default: cout << "Некорректный выбор!\n"; break;
        }
    } while (choice != 6);

    return 0;
}
