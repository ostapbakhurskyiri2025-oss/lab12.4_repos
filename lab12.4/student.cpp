#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio> // для remove і rename
#include "student.h"

using namespace std;

// Допоміжна функція для введення даних одного студента
Student InputStudent() {
    Student s;
    cout << "Enter surname: ";
    cin >> s.surname;
    cout << "Enter initials: ";
    cin >> s.initials;
    cout << "Enter 5 marks (1-5): ";
    for (int i = 0; i < 5; i++) {
        cin >> s.marks[i];
    }
    return s;
}

// Додавання запису в кінець файлу [cite: 310, 324]
void AppendToFile(const char* filename) {
    // Відкриваємо в бінарному режимі (ios::binary) та режимі дозапису (ios::app)
    ofstream f(filename, ios::binary | ios::app);
    if (!f) {
        cerr << "Error opening file for writing!" << endl;
        return;
    }

    Student s = InputStudent();
    // write приймає адресу пам'яті, перетворену на char*, і розмір структури
    f.write((char*)&s, sizeof(Student));
    f.close();
}

// Виведення всіх студентів [cite: 367-376]
void PrintAllStudents(const char* filename) {
    ifstream f(filename, ios::binary);
    if (!f) {
        cout << "File implies empty or does not exist." << endl;
        return;
    }

    Student s;
    cout << "\n--- All Students ---\n";
    // Читаємо поки read повертає успіх
    while (f.read((char*)&s, sizeof(Student))) {
        cout << s.surname << " " << s.initials << " Marks: ";
        for (int m : s.marks) cout << m << " ";
        cout << endl;
    }
    f.close();
}

// Студенти тільки з "5"
void PrintExcellentStudents(const char* filename) {
    ifstream f(filename, ios::binary);
    Student s;
    bool found = false;

    cout << "\n--- Excellent Students (All 5) ---\n";
    while (f.read((char*)&s, sizeof(Student))) {
        bool isExcellent = true;
        for (int i = 0; i < 5; i++) {
            if (s.marks[i] != 5) {
                isExcellent = false;
                break;
            }
        }
        if (isExcellent) {
            cout << s.surname << " " << s.initials << endl;
            found = true;
        }
    }
    if (!found) cout << "None found.\n";
    f.close();
}

// Студенти з трійками
void PrintStudentsWithThrees(const char* filename) {
    ifstream f(filename, ios::binary);
    Student s;
    bool found = false;

    cout << "\n--- Students with marks '3' ---\n";
    while (f.read((char*)&s, sizeof(Student))) {
        bool hasThree = false;
        for (int i = 0; i < 5; i++) {
            if (s.marks[i] == 3) {
                hasThree = true;
                break;
            }
        }
        if (hasThree) {
            cout << s.surname << " " << s.initials << endl;
            found = true;
        }
    }
    if (!found) cout << "None found.\n";
    f.close();
}

// Студенти з двійками (але не більше однієї, бо більше 1 видаляються згідно умови)
void PrintStudentsWithTwos(const char* filename) {
    ifstream f(filename, ios::binary);
    Student s;

    cout << "\n--- Students with marks '2' ---\n";
    while (f.read((char*)&s, sizeof(Student))) {
        int countTwos = 0;
        for (int i = 0; i < 5; i++) {
            if (s.marks[i] == 2) countTwos++;
        }

        // Виводимо тільки якщо є двійки
        if (countTwos > 0) {
            cout << s.surname << " " << s.initials << " (Twos count: " << countTwos << ")" << endl;
        }
    }
    f.close();
}

// Логіка видалення згідно методички [cite: 707-723]
// Ми створюємо TMP файл, копіюємо туди "хороших", а "поганих" ( > 1 двійки) пропускаємо.
void RemoveBadStudents(const char* filename) {
    ifstream f(filename, ios::binary);
    if (!f) return;

    // Тимчасовий файл
    ofstream t("temp.dat", ios::binary);

    Student s;
    int removedCount = 0;

    while (f.read((char*)&s, sizeof(Student))) {
        int countTwos = 0;
        for (int i = 0; i < 5; i++) {
            if (s.marks[i] == 2) countTwos++;
        }

        // Умова видалення: більше ніж одна двійка [cite: 2891]
        if (countTwos > 1) {
            removedCount++; // Пропускаємо запис (не пишемо в новий файл)
        }
        else {
            t.write((char*)&s, sizeof(Student)); // Пишемо хорошого студента
        }
    }

    f.close();
    t.close();

    // Видаляємо старий файл і перейменовуємо новий [cite: 716-719]
    remove(filename);
    rename("temp.dat", filename);

    cout << "Removed " << removedCount << " students with more than one '2'." << endl;
}