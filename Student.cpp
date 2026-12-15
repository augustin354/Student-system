#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// ====================================================
// STUDENT CLASS
// ====================================================

class Student {

private:
    int id;
    string name;
    int age;
    string course;

    double programming;
    double database;
    double mathematics;
    double networking;

public:

    // Constructor
    Student(
        int id = 0,
        string name = "",
        int age = 0,
        string course = "",
        double programming = 0,
        double database = 0,
        double mathematics = 0,
        double networking = 0
    ){
        this->id = id;
        this->name = name;
        this->age = age;
        this->course = course;
        this->programming = programming;
        this->database = database;
        this->mathematics = mathematics;
        this->networking = networking;
    }
    
     // Getters
    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }

    string getCourse() const {
        return course;
    }

    double getProgramming() const {
        return programming;
    }
    
    double getDatabase() const {
        return database; 
    }

    double getMathematics() const {
        return mathematics;
    }

    double getNetworking() const {
        return networking;
    }

    // Setters
    void setName(string name) {
        this->name = name;
    }

    void setAge(int age) {
        this->age = age;
    }
    void setCourse(string course) {
        this->course = course;
    }

    void setMarks(
        double programming,
        double database,
        double mathematics,
        double networking
    ){
        this->programming = programming;
        this->database = database;
        this->mathematics = mathematics;
        this->networking = networking;
    }

    // Calculate total
    double getTotal() const {
    	
        return programming + 
               database + 
               mathematics + 
               networking;
    }

    // Calculate average
    double getAverage() const {
        return getTotal() / 4;
    }

    // Calculate grade
    char getGrade() const {

        double average = getAverage();

        if (average >= 70)
            return 'A';

        else if (average >= 60)
            return 'B';

        else if (average >= 50)
            return 'C';

        else if (average >= 40)
            return 'D';
            
        else
            return 'F';
    }    

    // Pass or fail
    
    string getStatus() const {

        if (getAverage() >= 40)
            return "PASS";

        else
            return "FAIL";
    }

    // Display student
    void display() const {

        cout << "\n------------------------------------\n";

        cout << "Student ID  :" << id << endl;
        cout << "Name        :" << name << endl;
        cout << "Age         :" << age << endl;
        cout << "Course      :" << course << endl;

        cout << "\nMarks\n";

        cout << "Programming  :" << programming << endl;
        cout << "Database     :" << database << endl;
        cout << "Mathematics  :" << mathematics << endl;
        cout << "Networking   :" << networking << endl;

        cout << "\nTotal      :" << getTotal() << endl;

        cout << fixed << setprecision(2);

        cout << "Average    :" << getAverage() << "%" << endl;

        cout << "Grade      :" << getGrade() << endl;
        cout << "Status     :" << getStatus() << endl;

        cout << "------------------------------------\n";
    
    
    }

    // Save student to file
    void save(ofstream &file) const {

        file << id << "|"
             << name << "|"
             << age << "|"
             << course << "|"
             << programming << "|"
             << database << "|"
             << mathematics << "|"
             << networking
             << endl;
    }
};

// ===========================================
// GLOBAL VECTOR
// ===========================================

vector<Student> students;

// ===========================================
// INPUT VALIDATION
// ===========================================

int getInteger(string message) {

    int value;

    while (true) {

        cout << message;

        cin >> value;

        if (!cin.fail()) {

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            return value; 
		}
	
        cout << "Invalid input. Enter a number.\n";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }
}

// ===========================================
// MARK VALIDATION
// ===========================================

double getMark(string subject) {

    double mark;

    while (true) {

        cout << "Enter " << subject << " mark: ";

        cin >> mark;

        if (
            !cin.fail() &&
            mark >= 0 &&
            mark <= 100
        ){

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            return mark;
        }

        cout << "Mark must be between 0 and 100.\n";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }
}

// ===========================================
// FIND STUDENT
// ===========================================

int findStudent(int id) {

    for (int i = 0; i < students.size(); i++) {

        if (students[i].getId() == id)
            return i;
    }

    return -1;
}

// ===========================================
// ADD STUDENT
// ===========================================

void addStudent() {

    cout << "\n=========== ADD STUDENT ===========\n";

    int id = getInteger("Enter student ID: ");

    if (findStudent(id)!= -1) {

        cout << "Student ID already exists.\n";

        return;
    }

    string name;

    cout << "Enter student name: ";
    getline(cin, name);

    int age =
        getInteger("Enter student age: ");

    string course;
    
    cout << "Enter course: ";
    getline(cin, course);

    double programming =
        getMark("Programming");

    double database =
        getMark("Database");

    double mathematics =
        getMark("Mathematics");

    double networking =
        getMark("Networking");

    Student student(
        id,
        name,
        age,
        course,
        programming,
        database,
        mathematics,
        networking
    );

    students.push_back(student);

    cout << "\nStudent added successfully!\n";
}

// ===========================================
// DISPLAY ALL STUDENTS
// ===========================================

void displayStudents() {

    if (students.empty()) {

        cout << "\nNo student records available.\n";

        return;
    }

    cout << "\n=========== ALL STUDENTS ==========\n";
    for (const Student &student : students) {

        student.display();
    }
}

// ===========================================
// SEARCH STUDENT
// ===========================================

void searchStudent() {

    cout << "\n=========== SEARCH STUDENT ===========\n";

    int id =
        getInteger("Enter student ID: ");

    int index = findStudent(id);

    if (index == -1) {

        cout << "Student not found.\n";

        return;
    }

    students[index].display();
}

// ===========================================
// UPDATE STUDENT
// ===========================================

void updateStudent() {

    cout << "\n=========== UPDATE STUDENT ===========\n";

    int id =
        getInteger("Enter student ID: ");

    int index = findStudent(id);

    if (index == -1) {

        cout << "Student not found.\n";
        return;
    }

    string name;

    cout << "Enter new name: ";
    getline(cin, name);

    int age =
        getInteger("Enter new age: ");

    string course;

    cout << "Enter new course: ";
    getline(cin, course);

    double programming =
        getMark("Programming");

    double database =
        getMark("Database");

    double mathematics =
        getMark("Mathematics");

    double networking =
        getMark("Networking");

    students[index].setName(name);

    students[index].setAge(age);

    students[index].setCourse(course);

    students[index].setMarks(
        programming,
        database,
        mathematics,
        networking
    );

    cout << "\nStudent updated successfully.\n";
}

// ===========================================
// DELETE STUDENT 
// ===========================================       

void deleteStudent() {

    cout << "\n=========== DELETE STUDENT ===========\n";

    int id =
        getInteger("Enter student ID: ");

    int index = findStudent(id);

    if (index == -1) {

        cout << "Student not found.\n";

        return;
    }

    students.erase(
        students.begin() + index
    );

    cout << "Student deleted successfully.\n";
}

// ===========================================
// SORT STUDENTS
// ===========================================

void sortStudents() {

    if (students.empty()) {

        cout << "No students available.\n";

        return;
    }

    sort(
        students.begin(),
        students.end(),

        [](const Student &a, const Student &b) {

            return a.getAverage() >
                   b.getAverage();
        }
    );		    
    cout << "\nStudents sorted by average.\n";

    displayStudents();
}

// ===========================================
// TOP STUDENT
// ===========================================

void topStudent() {

    if (students.empty()) {

        cout << "No student records available.\n";

        return;
    }

    auto best =
        max_element(
            students.begin(),
            students.end(),

            [](const Student &a,
               const Student &b) {

                return a.getAverage() <
                       b.getAverage();
            }
        );

    cout << "\n=========== TOP STUDENT ===========\n";

    best->display();
}


// ===========================================
// SAVE DATA
// ===========================================

void saveData() {

    ofstream file("students.txt");

    if (!file) { 	
        cout << "Unable to open file.\n";

        return;
    }

    for (const Student &student : students) {

        student.save(file);
    }

    file.close();

    cout << "Student records saved successfully.\n";
}

// ===========================================
// LOAD DATA
// ===========================================

void loadData() {

    ifstream file("students.txt");

    if (!file)
        return;

    students.clear();

    string idText;
    string name;
    string ageText;
    string course;

    string programmingText;
    string databaseText;
    string mathematicsText;
    string networkingText;

    while (
        getline(file, idText, '|') &&
        getline(file, name, '|') &&
        getline(file, ageText, '|') &&
        getline(file, course, '|') &&
        getline(file, programmingText, '|') &&
        getline(file, databaseText, '|') &&
        getline(file, mathematicsText, '|') &&
        getline(file, networkingText)
    ) {

        int id =
            stoi(idText);

        int age =
            stoi(ageText);

        double programming =
            stod(programmingText);

        double database =
            stod(databaseText);

        double mathematics =
            stod(mathematicsText);

        double networking =
            stod(networkingText);

        students.push_back(
            Student(
                id,
                name,
                age,
                course,
                programming,
                database,
                mathematics,
                networking
            )
        );
    }

    file.close();
}

// ===========================================
// LOGIN SYSTEM
// ===========================================

bool login() {

    string username;
    string password;
    
    cout << "\n===================================\n";
    cout << "    STUDENT MANAGEMENT SYSTEM\n";
    cout << "===================================\n";

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    if (
        username == "admin" &&
        password == "1234"
    ) {

        cout << "\nLogin successful!\n";

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        return true;
    }

    cout << "\nInvalid username or password.\n";

    return false;
}

// ===========================================
// MAIN MENU
// ===========================================

void menu() {

    int choice;

    do {

        cout << "\n\n";
        cout << "===================================\n";
        cout << "    STUDENT MANAGEMENT SYSTEM\n";
        cout << "===================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";	
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Sort Students\n";
        cout << "7. Show Top Student\n";
        cout << "8. Save Records\n";
        cout << "9. Exit\n";

        cout << "===================================\n";

        choice =
          getInteger("Choose option: ");

        switch (choice) {

          case 1:
            addStudent();
            break;

          case 2:
            displayStudents();
            break;

          case 3:
            searchStudent();
            break;

          case 4:
            updateStudent();
            break;

          case 5:
            deleteStudent();
            break;

          case 6:
            sortStudents();
            break;

          case 7:
            topStudent();
            break;

          case 8:
            saveData();
            break;

          case 9:
            cout << "\nThank you for using the system.\n";
            break;

        default:
            cout << "\nInvalid menu option.\n";
    }

  } while (choice != 9);
}

// ===========================================
// MAIN FUNCTION
// ===========================================

int main() {

    loadData();

    if (login()) {

        menu();
    }

    return 0;
}
			

