#include <iostream>
#include <iomanip> // formatting for table output
using namespace std;

int menu();
void option(int choice, int studnets[][3], int &size);
void CIS66(int students[][3], int& effectiveSize);
void displayCIS66(int students[][3], int effectiveSize);
bool duplicateCheck(int student[][3], int studnetID, int effectiveSize);
bool rangeCheck(int value, int min, int max);
char letterGrade(int midterm, int finalGrade);

int main() {
  const int MAX_STUDENTS = 5;
  const int COLS = 3; // ID, Midterm, Final columns
  int student[MAX_STUDENTS][COLS];
  int size = 0; //effective sizing
 
  int choice ;
  do { 
      choice = menu(); // get validated option
      option(choice, students, size); //process option choice from user input
  } while (choice != 2); // quit if 2 branch
  cout << "Program ended." << endl;
int menu() {
  int choice;
  do {
      cout << "\n MENU \n";
      cout << "1.) CIS66\n";
      cout << "2.) Quit\n";
      cout << "Enter choice: ";
      cin >> choice;
  } while (!rangeCheck(choice, 1, 2)); //validate users input
  return choice;
}
//option function
void option(int choice, int students[][3], int &size) {
  switch (choice) {
    case 1:
      CIS66(students, size);
      break;
    case 2:
      displayCIS66(students, size);
      break;
    default:
      cout << "Invalid choice(should not happen due to validation).\n";
  }
}
// CIS66 Function
// Add student
void CIS66(int student[][3], int &size) {
  if (size>= 5) {
    cout << "Cannot add more students. Maximum reached.\n";
    return;
  }
int id, midterm, final;

// Get StudentID
do {
  cout << "Enter Studnet ID (1-50): ";
  cin >> id;
  if (!rangeCheck(id, 1, 50)) {
    cout << "Invalid ID. Must be between 1 and 50.";
  } else if (duplicatecheck(students, size, id)) {
    cout << "Duplicate ID. Try again.";
    id = -1; // force re-entry
  }
} while (!rangeCheck(id, 1, 50) || duplicateCheck(students, size, id));
// Get Midterm
    do {
        cout << "Enter Midterm grade (0-100): ";
        cin >> midterm;
        if (!rangeCheck(midterm, 0, 100)) {
            cout << "Invalid score. Must be 0-100.\n";
        }
    } while (!rangeCheck(midterm, 0, 100));

    // Get Final
    do {
        cout << "Enter Final grade (0-100): ";
        cin >> final;
        if (!rangeCheck(final, 0, 100)) {
            cout << "Invalid score. Must be 0-100.\n";
        }
    } while (!rangeCheck(final, 0, 100));

    // Store in array
    students[size][0] = id;
    students[size][1] = midterm;
    students[size][2] = final;
    size++;

    cout << "Student added successfully.\n";
}

// --- Display Function ---
void displayCIS66(int students[][3], int size) {
    if (size == 0) {
        cout << "No students entered yet.\n";
        return;
    }

    cout << left << setw(12) << "StudentID"
         << setw(12) << "Midterm"
         << setw(12) << "Final"
         << setw(12) << "Grade" << endl;
    cout << "----------------------------------------\n";

    for (int i = 0; i < size; i++) {
        double avg = (students[i][1] + students[i][2]) / 2.0;
        cout << left << setw(12) << students[i][0]
             << setw(12) << students[i][1]
             << setw(12) << students[i][2]
             << setw(12) << letterGrade(avg)
             << endl;
    }
}

// Duplicate Check
bool duplicateCheck(int students[][3], int size, int id) {
    for (int i = 0; i < size; i++) {
        if (students[i][0] == id) return true;
    }
    return false;
}

// Range Check
bool rangeCheck(int value, int min, int max) {
    return (value >= min && value <= max);
}

// Letter Grade Function
char letterGrade(double avg) {
    if (avg >= 90) return 'A';
    else if (avg >= 80) return 'B';
    else if (avg >= 70) return 'C';
    else if (avg >= 60) return 'D';
    else return 'F';
}
