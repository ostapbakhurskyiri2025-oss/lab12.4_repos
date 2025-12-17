#include <iostream>
#include "student.h" // Підключаємо наш інтерфейс

using namespace std;

int main() {
    char filename[100];
    cout << "Enter binary file name (e.g., data.bin): ";
    cin >> filename;

    int choice;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Add student\n";
        cout << "2. Print all students\n";
        cout << "3. Print students with only '5'\n";
        cout << "4. Print students with '3'\n";
        cout << "5. Print students with '2'\n";
        cout << "6. Exclude (delete) students with >1 '2'\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            AppendToFile(filename);
            break;
        case 2:
            PrintAllStudents(filename);
            break;
        case 3:
            PrintExcellentStudents(filename);
            break;
        case 4:
            PrintStudentsWithThrees(filename);
            break;
        case 5:
            PrintStudentsWithTwos(filename);
            break;
        case 6:
            RemoveBadStudents(filename); // Це реалізує вимогу "виключається із списку"
            break;
        case 0:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}