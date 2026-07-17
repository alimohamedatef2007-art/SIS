#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <iomanip>
#include <fstream>
using namespace std;


const int Total_students = 100;
const int Total_courses = 50;
const int Total_grades = 500;



struct Student {

	char id[10];
	char name[50];
	char national_id[15];
	char gender[3];
	char DateBirth[12];
	char Phone[12];

	char program[5];//cse ....
	int level;// 1 2 3 4
	float gpa;
};


struct Course {

	char courseCode[9];
	char title[50];
	int credithours;

};


struct Grade {

	char studentId[10];
	char code[10];//cse141 
	int midterm;
	int finalexam;
	int total;
	char grade[3];//A B+ ....

};


Student students[Total_students];
Course courses[Total_courses];
Grade grades[Total_grades];

int studentCount = 0;
int courseCount = 0;
int gradeCount = 0;
int nextStudentNum = 1;//25p0001 0002 0003 0004 ...





// add student validation

void toUpperStr(char* s) {
	for (int i = 0; s[i] != '\0'; i++)
		s[i] = toupper(s[i]);
}

bool validName(const char* name) {
	int NameLen = strlen(name);
	int space = 0;
	int spacepos = -1;
	for (int i = 0; i < NameLen; i++) {
		if (name[i] == ' ') {
			space++;
			spacepos = i;
		}
	}
	if (space != 1 || spacepos == 0 || spacepos == NameLen - 1) {
		cout << "ERROR: Name must be two words with space between" << endl;
		return false;
	}
	return true;
}

bool validNationalID(const char* id) {
	if ((int)strlen(id) != 14) {
		cout << "ERROR: National ID must be exactly 14 digits." << endl;
		return false;
	}
	if (id[0] == '0') {
		cout << "ERROR: National ID must not start with 0." << endl;
		return false;
	}
	for (int i = 0; i < 14; i++) {
		if (!isdigit(id[i])) {
			cout << "ERROR: National ID must contain digits only." << endl;
			return false;
		}
	}
	for (int i = 0; i < studentCount; i++) {
		if (strcmp(students[i].national_id, id) == 0) {
			cout << "ERROR: A student with this National ID already exists." << endl;
			return false;
		}
	}
	return true;
}

bool validGender(const char* g) {
	char up = toupper(g[0]);
	if ((int)strlen(g) != 1 || (up != 'M' && up != 'F')) {
		cout << "ERROR: Gender must be M or F." << endl;
		return false;
	}
	return true;
}

bool validPhone(const char* phone) {
	if ((int)strlen(phone) != 11) {
		cout << "ERROR: Phone number must be exactly 11 digits." << endl;
		return false;
	}
	if (phone[0] != '0' || phone[1] != '1') {
		cout << "ERROR: Phone number must start with 01." << endl;
		return false;
	}
	for (int i = 0; i < 11; i++) {
		if (!isdigit(phone[i])) {
			cout << "ERROR: Phone number must contain digits only." << endl;
			return false;
		}
	}
	return true;
}

bool validProgram(const char* prog) {
	char up[5];
	strncpy(up, prog, 4);
	up[4] = '\0';
	toUpperStr(up);
	if (strcmp(up, "CSE") != 0 &&
		strcmp(up, "CCE") != 0 &&
		strcmp(up, "MCT") != 0) {
		cout << "ERROR: Program must be CSE, CCE, or MCT." << endl;
		return false;
	}
	return true;
}

bool validLevel(int lvl) {
	if (lvl < 1 || lvl > 4) {
		cout << "ERROR: Academic level must be 1, 2, 3, or 4." << endl;
		return false;
	}
	return true;
}

void clearBuffer() {
	cin.ignore(1000, '\n');
}
// end of add student validations







//students
void AddStudent() {

	if (studentCount >= Total_students) {
		cout << "ERROR: Maximum student capacity reached." << endl;
		return;
	}

	Student s;
	s.gpa = 0.0f;
	char input[60];

	clearBuffer();

	cout << endl << "=== Add New Student ===" << endl;

	// Name
	do {
		cout << "Enter Student Name: ";
		cin.getline(input, 60);
	} while (!validName(input));
	strcpy(s.name, input);

	// National ID
	do {
		cout << "Enter National ID: ";
		cin >> input;
		clearBuffer();
	} while (!validNationalID(input));
	strcpy(s.national_id, input);

	// Gender
	do {
		cout << "Enter Gender (M/F): ";
		cin >> input;
		clearBuffer();
		input[0] = toupper(input[0]);
		input[1] = '\0';
	} while (!validGender(input));
	strcpy(s.gender, input);

	// Phone
	do {
		cout << "Enter Phone Number: ";
		cin >> input;
		clearBuffer();
	} while (!validPhone(input));
	strcpy(s.Phone, input);

	// Program
	do {
		cout << "Enter Program (CSE/CCE/MCT): ";
		cin >> input;
		clearBuffer();
		toUpperStr(input);
	} while (!validProgram(input));
	strcpy(s.program, input);

	// Level
	int lvl;
	do {
		cout << "Enter Academic Level 1-4: ";
		cin >> lvl;
		clearBuffer();
	} while (!validLevel(lvl));
	s.level = lvl;

	// ── Point 5: Auto-generate Student ID ──
	s.id[0] = '2';
	s.id[1] = '6';
	s.id[2] = 'P';
	s.id[3] = '0' + (nextStudentNum / 1000) % 10;
	s.id[4] = '0' + (nextStudentNum / 100) % 10;
	s.id[5] = '0' + (nextStudentNum / 10) % 10;
	s.id[6] = '0' + nextStudentNum % 10;
	s.id[7] = '\0';

	// ── Point 6: Save to array ──
	students[studentCount] = s;
	studentCount++;
	nextStudentNum++;

	cout << "\nStudent added successfully!" << endl;
	cout << "Student ID: " << s.id << endl;


}






void listStudents() {

	if (studentCount == 0) {
		cout << "\nNo Students found.\n" << endl;
		return;
	}

	int sortchoice;
	do {
		cout << "Sort by:" << endl;
		cout << "1. Student ID" << endl;
		cout << "2. Name (A-Z)" << endl;
		cout << "3. GPA (Highest First)" << endl;
		cout << "4. go back " << endl;
		cout << "Enter your choice: ";
		cin >> sortchoice;
		if (sortchoice < 1 || sortchoice > 4)
			cout << "Invalid choice. Try again." << endl;
	} while (sortchoice < 1 || sortchoice > 4);

	if (sortchoice == 4) return;//exit function



	// Bubble Sort
	for (int pass = 0; pass < studentCount - 1; pass++) {
		for (int j = 0; j < studentCount - pass - 1; j++) {

			bool shouldSwap = false;

			switch (sortchoice) {
			case 1: // ID (String)
				if (strcmp(students[j].id, students[j + 1].id) > 0) {
					shouldSwap = true;
				}
				break;

			case 2: // Name (String)
				if (strcmp(students[j].name, students[j + 1].name) > 0) {
					shouldSwap = true;
				}
				break;

			case 3: // GPA (Float - Highest First)
				if (students[j].gpa < students[j + 1].gpa) {
					shouldSwap = true;
				}
				break;
			}

			// swapping happens here after deciding if we should swap 
			if (shouldSwap) {
				Student temp = students[j];
				students[j] = students[j + 1];
				students[j + 1] = temp;
			}
		}
	}


	cout << "\nTotal Students: " << studentCount << endl;
	cout << "-----------------------------------------------------------------------" << endl;
	cout << left << setw(10) << "ID" << setw(20) << "Name" << setw(10) << "Program" << setw(8) << "Level" << setw(5) << "GPA" << endl;
	cout << "-----------------------------------------------------------------------" << endl;

	for (int i = 0; i < studentCount; i++) {
		cout << left << setw(10) << students[i].id
			<< setw(20) << students[i].name
			<< setw(10) << students[i].program
			<< setw(8) << students[i].level
			<< setw(5) << students[i].gpa << endl;
	}
	cout << "-----------------------------------------------------------------------" << endl;









}




void SearchStudent() {

	if (studentCount == 0) {
		cout << "\nNo Students found.\n" << endl;
		return;
	}

	int searchChoice;
	do {
		cout << "=== Search Student ===" << endl;
		cout << "1. Search by ID" << endl;
		cout << "2. Search by Name" << endl;
		cout << "3. Search by National ID" << endl;
		cout << "4. go back " << endl;
		cout << "Enter your choice: ";
		cin >> searchChoice;

		if (searchChoice < 1 || searchChoice > 4) {
			cout << "Invalid choice! Please try again." << endl;
		}
	} while (searchChoice < 1 || searchChoice > 4);
	if (searchChoice == 4) return;//exit function

	//logic
	bool found = false;
	char searchKey[50];
	cout << "Enter search term: ";
	cin.ignore();
	cin.getline(searchKey, 50);
	if (searchChoice == 1)
		toUpperStr(searchKey);

	for (int i = 0; i < studentCount; i++) {
		bool match = false;
		switch (searchChoice) {
		case 1:
			if (strcmp(students[i].id, searchKey) == 0) match = true;
			break;
		case 2:
			if (strcmp(students[i].name, searchKey) == 0) match = true;
			break;
		case 3:
			if (strcmp(students[i].national_id, searchKey) == 0) match = true;
			break;
		}
		if (match) {
			if (!found) {
				cout << "\nStudent(s) Found:" << endl;
				cout << "-----------------------------------------------------------------------" << endl;
				cout << left << setw(10) << "ID"
					<< setw(20) << "Name"
					<< setw(10) << "Program"
					<< setw(8) << "Level"
					<< setw(5) << "GPA" << endl;
				cout << "-----------------------------------------------------------------------" << endl;
			}
			cout << left << setw(10) << students[i].id
				<< setw(20) << students[i].name
				<< setw(10) << students[i].program
				<< setw(8) << students[i].level
				<< setw(5) << students[i].gpa << endl;
			found = true;
		}
	}
	if (!found)
		cout << "\nNo student matches that search term." << endl;






}


















void UpdateStudent() {}
void removeStudent() {}




//course
void AddCourse() {}



void ViewCourses() {
	if (courseCount == 0) {
		cout << "No courses found" << endl;
		return;
	}
	cout << "\nTotal Courses: " << courseCount << endl;
	cout << "---------------------------------------" << endl;
	cout << left << setw(10) << "Code"
		<< setw(30) << "Title"
		<< setw(5) << "Credits" << endl;
	cout << "---------------------------------------" << endl;
	for (int i = 0; i < courseCount; i++) {
		cout << left << setw(10) << courses[i].courseCode
			<< setw(30) << courses[i].title
			<< setw(5) << courses[i].credithours << endl;
	}
	cout << "---------------------------------------" << endl;
}
void DeleteCourse() {}
void modifyCourse() {}





//grades
void EnterGrades() {}


void ViewGrades() {
	if (gradeCount == 0) {
		cout << "No grades found." << endl;
		return;
	}
	cout << "\nTotal Grades: " << gradeCount << endl;
	cout << "-----------------------------------------------" << endl;
	cout << left << setw(10) << "StudentID"
		<< setw(10) << "Course"
		<< setw(10) << "Midterm"
		<< setw(10) << "Final"
		<< setw(5) << "Grade" << endl;
	cout << "-----------------------------------------------" << endl;
	for (int i = 0; i < gradeCount; i++) {
		cout << left << setw(10) << grades[i].studentId
			<< setw(10) << grades[i].code
			<< setw(10) << grades[i].midterm
			<< setw(10) << grades[i].finalexam
			<< setw(5) << grades[i].grade << endl;
	}
	cout << "-----------------------------------------------" << endl;
}
void calculateGPA() {}

void studentReport() {}




// display funcs
void showMainMenu() {

	cout << "========================================" << endl;
	cout << "      STUDENT INFORMATION SYSTEM   " << endl;
	cout << "========================================" << endl;
	cout << "1. Student Management" << endl;
	cout << "2. Course Management" << endl;
	cout << "3. Grades Management" << endl;
	cout << "4. Exit" << endl;
	cout << "Enter your choice:";

}
void showStudentMenu() {

	cout << endl << "=== Student Management ===" << endl;
	cout << "1. Add New Student" << endl;
	cout << "2. Search Student" << endl;
	cout << "3. Update Student" << endl;
	cout << "4. Delete Student" << endl;
	cout << "5. List All Students" << endl;
	cout << "6. Back to Main Menu" << endl;
	cout << "Enter your choice: ";
}


void showCourseMenu() {
	cout << endl << "=== Course Management ===" << endl;
	cout << "1. Add New Course" << endl;
	cout << "2. View All Courses" << endl;
	cout << "3. Update Course" << endl;
	cout << "4. Delete Course" << endl;
	cout << "5. Back to Main Menu" << endl;
	cout << "Enter your choice: ";
}



void showGradesMenu() {
	cout << endl << "=== Grades Management ===" << endl;
	cout << "1. Enter Student Grades" << endl;
	cout << "2. View Student Grades" << endl;
	cout << "3. Calculate GPA" << endl;
	cout << "4. Generate Transcript" << endl;
	cout << "5. Back to Main Menu" << endl;
	cout << "Enter your choice: ";
}
//end of display funcs






// menu functions logic


void studentMenu() {

	while (true) {

		showStudentMenu();
		int choice;
		cin >> choice;

		if (choice < 1 || choice>6) {
			cout << "Invalid choice. Try again." << endl;
			continue;
		}

		switch (choice) {
		case 1: AddStudent(); break;
		case 2: SearchStudent(); break;
		case 3: UpdateStudent(); break;
		case 4: removeStudent(); break;
		case 5:listStudents(); break;
		case 6: return;


		}
	}

}
void courseMenu() {

	while (true) {

		showCourseMenu();

		int choice;
		cin >> choice;

		if (choice < 1 || choice>5) {
			cout << "Invalid choice. Try again." << endl;
			continue;
		}
		switch (choice) {

		case 1:AddCourse(); break;
		case 2:ViewCourses(); break;
		case 3:modifyCourse(); break;
		case 4:DeleteCourse(); break;
		case 5:return;

		}
	}

}
void gradesMenu() {


	while (true) {

		showGradesMenu();

		int choice;
		cin >> choice;

		if (choice < 1 || choice>5)
		{
			cout << "Invalid choice. Try again." << endl;
			continue;
		}
		switch (choice) {

		case 1:EnterGrades(); break;
		case 2:ViewGrades(); break;
		case 3:calculateGPA(); break;
		case 4:studentReport(); break;
		case 5:return;
		}

	}
}



//bonus start

void saveStudents() {
	ofstream file("students.txt");
	for (int i = 0; i < studentCount; i++) {
		file << students[i].id << "|"
			<< students[i].name << "|"
			<< students[i].national_id << "|"
			<< students[i].gender << "|"
			<< students[i].DateBirth << "|"
			<< students[i].Phone << "|"
			<< students[i].program << "|"
			<< students[i].level << "|"
			<< students[i].gpa << endl;
	}
	file.close();
}




void loadStudents() {
	ifstream file("students.txt");
	if (!file) return;

	char line[200];
	while (file.getline(line, 200) && studentCount < Total_students) {
		Student s;
		char* token = strtok(line, "|");
		if (!token) continue;
		strcpy(s.id, token);

		token = strtok(NULL, "|");
		strcpy(s.name, token);

		token = strtok(NULL, "|");
		strcpy(s.national_id, token);

		token = strtok(NULL, "|");
		strcpy(s.gender, token);

		token = strtok(NULL, "|");
		strcpy(s.DateBirth, token);

		token = strtok(NULL, "|");
		strcpy(s.Phone, token);

		token = strtok(NULL, "|");
		strcpy(s.program, token);

		token = strtok(NULL, "|");
		s.level = atoi(token);  // convert string to int

		token = strtok(NULL, "|");
		s.gpa = atof(token);    // convert string to float

		// extract nextStudentNum from id
		nextStudentNum = atoi(s.id + 3) + 1;

		students[studentCount] = s;
		studentCount++;
	}
	file.close();
}

//bonus end



void mainMenu() {

	while (true) {

		showMainMenu();
		int choice;
		cin >> choice;

		if (choice < 1 || choice>4) {
			cout << "Invalid choice. Try again." << endl;
			continue;
		}

		switch (choice) {

		case 1:studentMenu(); break;
		case 2:courseMenu(); break;
		case 3:gradesMenu(); break;
		case 4:
			saveStudents();      //saves students into file when exit
			cout << "Goodbye!" << endl;
			exit(0);

		}



	}


}





int main() {
	loadStudents();
	mainMenu();
	return 0;
}