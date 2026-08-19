#include<iostream>
#include<fstream>
#include<iomanip>
#include<conio.h>
#include<string>
#include<stack>
#include<queue>
using namespace std;


class student
{

private:
	stack<int> rollNumberStack;
	queue<int> rollNumberQueue;
public:
	int rollno;
	char name[50];
	int p_marks, c_marks, m_marks, e_marks, cs_marks;
	double per;
	char grade;
	void calculate();
public:
	void getdata();
	void showdata() const;
	void show_tabular() const;
	int retrollno() const;

	int Login_Menu() {
		char ch;
		cout.setf(ios::fixed | ios::showpoint);
		cout << setprecision(2);

		do
		{
			system("cls");
			cout << "\n\n\t*******************************************************" << endl;
			cout << "\n\t\t WElCOME TO STUDENT GRADEBOOK SYSTEM" << endl;
			cout << "\n\t*******************************************************" << endl;
			cout << "\n\n\t\t01. REPORT / RESULT MENU ";
			cout << "\n\n\t\t02. NEW RECORD MENU";
			cout << "\n\n\t\t03. EXIT";
			cout << "\n\n\t*******************************************************" << endl;
			cout << "\n\n\t\tPlease Select Your Option (1-3): ";
			cin >> ch;
			switch (ch)
			{
			case '1':
				result();
				break;
			case '2':
				entry_menu();
				break;
			case '3':
				exit(0);
				break;
			default:
				cout << "\n\t\tInvalid choice";
			}
		} while (ch != '3');
		return 0;
	}
	void pushRollNumber(int n) {
		rollNumberStack.push(n);
		rollNumberQueue.push(n);
	}
	int dequeueRollNumber() {
		if (!rollNumberQueue.empty()) {
			int front = rollNumberQueue.front();
			rollNumberQueue.pop();
			return front;
		}
		return -1;

	}
	int popRollNumber() {
		if (!rollNumberStack.empty()) {
			int top = rollNumberStack.top();
			rollNumberStack.pop();
			return top;
		}
		return -1;
	}

	void write_student()
	{
		student st;
		ofstream outFile;
		outFile.open("student.dat", ios::binary | ios::app);
		st.getdata();
		st.pushRollNumber(st.retrollno());
		outFile.write(reinterpret_cast<char*> (&st), sizeof(student));
		outFile.close();
		cout << "\n\n\t\tStudent record Has Been Created ";
		char choice;
		cout << " \n\n\t\t DO you want to add new record of Student( y for yes and N for NO):";
		cin >> choice;
		if (choice == 'y' || choice == 'Y')
		{
			write_student();
			system("PAUSE");
			entry_menu();
		}
		else
			entry_menu();

	}

	void display_all()
	{
		try {
			student st;
			ifstream inFile;

			inFile.open("student.dat", ios::binary);
			if (!inFile)
			{
				throw "File could not be open !! Press any Key...";
				cin.ignore();
				cin.get();
				return;
			}
			while (inFile.read(reinterpret_cast<char*> (&st), sizeof(student)))
			{
				st.showdata();
			}
			inFile.close();
			cin.ignore();
			cin.get();
			entry_menu();
		}
		catch (const char* msg) {
			cerr << msg << endl;
		}

	}
	void class_result()
	{
		try {


			student st;
			ifstream inFile;
			inFile.open("student.dat", ios::binary);
			if (!inFile)
			{
				throw "\n\t\tFile could not be open !! Press any Key...";
				cin.ignore();
				cin.get();
				return;
			}
			cout << "\n===============================================================\n";

			cout << "\t\t    ALL STUDENTS RESULT \n";
			cout << "===============================================================\n";
			cout << "R.No       Name           P   C   M   E   CS   %age   Grade" << endl;
			cout << "===============================================================\n";
			while (inFile.read(reinterpret_cast<char*> (&st), sizeof(student)))
			{
				st.show_tabular();
			}
			cin.ignore();
			cin.get();
			inFile.close();
			result();
		}
		catch (const char* msg) {
			cerr << msg << endl;
		}

	}
	void display_sp(int n)
	{
		try {

			student st;
			ifstream inFile;

			inFile.open("student.dat", ios::binary);
			if (!inFile)
			{
				throw "\n\t\tFile could not be open !! Press any Key...";
				cin.ignore();
				cin.get();
				return;
			}
			bool flag = false;
			while (inFile.read(reinterpret_cast<char*> (&st), sizeof(student)))
			{
				if (st.retrollno() == n)
				{
					st.showdata();
					flag = true;
				}
			}
			inFile.close();
			if (flag == false)
				cout << "\n\n\t\trecord not exist";
			cin.ignore();
			cin.get();
			entry_menu();
		}
		catch (const char* msg) {
			cerr << msg << endl;
		}
	}
	void delete_student(int n)
	{
		try {
			student st;
			ifstream inFile;
			st.popRollNumber();
			inFile.open("student.dat", ios::binary);
			if (!inFile)
			{
				throw "\n\t\tFile could not be open !! Press any Key...";
				cin.ignore();
				cin.get();
				return;
			}
			ofstream outFile;
			outFile.open("Temp.dat", ios::out);
			inFile.seekg(0, ios::beg);
			while (inFile.read(reinterpret_cast<char*> (&st), sizeof(student)))
			{
				if (st.retrollno() != n)
				{
					outFile.write(reinterpret_cast<char*> (&st), sizeof(student));
				}
			}
			outFile.close();
			inFile.close();
			remove("student.dat");
			rename("Temp.dat", "student.dat");
			cout << "\n\n\tRecord Deleted. Press ENTER to Continue......";
			cin.ignore();
			cin.get();
			char choice;
			cout << " \n\n\t\t Do you want to Delete Another record of Student( y for yes and N for NO):";
			cin >> choice;
			if (choice == 'y' || choice == 'Y')
			{
				cout << "\n\t*******************************************************" << endl;
				cout << "\n\t\t      DELETE STUDENT RECORD " << endl;
				cout << "\n\t*******************************************************" << endl;
				cout << "\n\n\tPlease Enter The roll number: ";
				int n;
				cin >> n;
				delete_student(n);
				system("PAUSE");
				entry_menu();
			}
			else
				entry_menu();
		}
		catch (const char* msg) {
			cerr << msg << endl;
		}

	}


	void result()
	{
		char ch;
		int rno;
		system("cls");
		cout << "\t*******************************************************" << endl;
		cout << "  \t\t REPORT / RESULT MENU " << endl;
		cout << "\t*******************************************************" << endl;
		cout << "\n\n\t1. Class Result";
		cout << "\n\n\t2. Student Report Card";
		cout << "\n\n\t3. Back to Main Menu";
		cout << "\n\n\t*******************************************************" << endl;

		cout << "\n\n\tEnter Choice (1-3): ";
		cin >> ch;
		system("cls");
		switch (ch)
		{
		case '1':
			class_result();
			break;
		case '2': {
			cout << "\n\t*******************************************************" << endl;
			cout << "\n\t\t      SEARCH STUDENT RECORD " << endl;
			cout << "\n\t*******************************************************" << endl;
			cout << "\n\n\t\tEnter Roll Number Of Student : ";
			cin >> rno;
			display_sp(rno);
			break;
		}
		case '3':
			Login_Menu();
			break;
		default:
			cout << "\a";
		}

	}
	void entry_menu()
	{
		char ch;
		int num;
		system("cls");
		cout << "\n\t*******************************************************" << endl;
		cout << "  \n\t\t NEW RECORD MENU  " << endl;
		cout << "\n\t*******************************************************" << endl;
		cout << "\n\n\t1.NEW STUDENT RECORD";
		cout << "\n\n\t2.DISPLAY ALL STUDENTS RECORDS";
		cout << "\n\n\t3.SEARCH STUDENT RECORD ";
		cout << "\n\n\t4.DELETE STUDENT RECORD ";
		cout << "\n\n\t5.BACK TO MAIN MENU";
		cout << "\n\n\t*******************************************************" << endl;

		cout << "\n\n\tPlease Enter Your Choice (1-4) :";
		cin >> ch;
		system("cls");
		switch (ch)
		{
		case '1':
			write_student();
			break;
		case '2':
			display_all();
			break;
		case '3':
		{
			cout << "\n\t*******************************************************" << endl;
			cout << "\n\t\t      SEARCH STUDENT RECORD " << endl;
			cout << "\n\t*******************************************************" << endl;
			cout << "\n\n\t Enter The roll number: ";
			cin >> num;
			display_sp(num);
			break;
		}
		case '4':
			cout << "\n\t*******************************************************" << endl;
			cout << "\n\t\t      DELETE STUDENT RECORD " << endl;
			cout << "\n\t*******************************************************" << endl;
			cout << "\n\n\tPlease Enter The roll number: ";
			cin >> num;
			delete_student(num);
			break;
		case '5':
			Login_Menu();
			break;
		default:
			cout << "\a";
			entry_menu();
		}
	}
};

void student::calculate()
{
	per = (p_marks + c_marks + m_marks + e_marks + cs_marks) / 5.0;
	if (per >= 80)
		grade = 'A';
	else if (per >= 60)
		grade = 'B';
	else if (per >= 50)
		grade = 'C';
	else if (per >= 45)
		grade = 'D';
	else
		grade = 'F';
}

void student::getdata()
{
	cout << "\n\t*******************************************************" << endl;
	cout << "  \n\t\t NEW STUDENT RECORD  " << endl;
	cout << "\n\t*******************************************************" << endl;
	cout << "\n\t\tEnter roll number of student: ";
	cin >> rollno;
	cout << "\n\n\t\tEnter The Name of student:  ";
	cin.ignore();
	cin.getline(name, 50);
	cout << "\n\n\t\tEnter The marks in physics out of 100 : ";
	cin >> p_marks;
	cout << "\n\n\t\tEnter The marks in chemistry out of 100 : ";
	cin >> c_marks;
	cout << "\n\n\t\tEnter The marks in maths out of 100 : ";
	cin >> m_marks;
	cout << "\n\n\t\tEnter The marks in english out of 100 : ";
	cin >> e_marks;
	cout << "\n\n\t\tEnter The marks in computer science out of 100 : ";
	cin >> cs_marks;
	calculate();
	cout << "\n\t*******************************************************" << endl;

}
void student::showdata() const
{
	cout << "\n\t*******************************************************" << endl;
	cout << "  \n\t\t  DISPLAY STUDENT RECORD  " << endl;
	cout << "\n\t*******************************************************" << endl;
	cout << "\n\n\t\tRoll number of student : " << rollno;
	cout << "\n\n\t\tName of student : " << name;
	cout << "\n\n\t\tMarks in Physics : " << p_marks;
	cout << "\n\n\t\tMarks in Chemistry : " << c_marks;
	cout << "\n\n\t\tMarks in Maths : " << m_marks;
	cout << "\n\n\t\tMarks in English : " << e_marks;
	cout << "\n\n\t\tMarks in Computer Science :" << cs_marks;
	cout << "\n\n\t\tPercentage of student is  :" << per;
	cout << "\n\n\t\tGrade of student is :" << grade;
	cout << "\n\n\t*******************************************************" << endl;

}
void student::show_tabular() const
{
	cout << rollno << setw(6) << " " << name << setw(10) << p_marks << setw(4) << c_marks << setw(4) << m_marks << setw(4)
		<< e_marks << setw(4) << cs_marks << setw(8) << per << setw(6) << grade << endl;
}


int  student::retrollno() const
{
	return rollno;
}

bool IsLoggedIn() {
	int ch;
	string username, password, pass, name;
	system("CLS");
	cout << "\n\n\t*******************************************************" << endl;
	cout << "\n\t\t\t LOGIN ACCOUNT" << endl;
	cout << "\n\t*******************************************************" << endl;
	cout << "\n\n  \t\t Enter Username : ";
	cin >> username;
	cout << "\n\n  \t\t Enter Password : ";
	// cin >> password;
	ch = _getch();
	while (ch != 13) {
		password.push_back(ch);
		cout << "x";
		ch = _getch();
	}
	cout << "\n\t*******************************************************" << endl;

	ifstream read("C:\\DSA lab\\STudent Gradebook System sample " + username + ".txt");
	getline(read, name);
	getline(read, pass);
	if (username == name && password == pass)
	{
		return true;
	}
	else
		return false;
}
int main() {
	int op = 0;
	student st;
	do
	{
		system("CLS");
		cout << "\n\n\t*******************************************************" << endl;
		cout << "\n\t\t LOGIN OR CREATE ACCOUNT" << endl;
		cout << "\n\t*******************************************************" << endl;
		cout << "\n\t\t1. LOGIN ACCOUNT" << endl;
		cout << "\n\t\t2. CREATE ACCOUNT" << endl;
		cout << "\n\t\t3.EXIT" << endl;
		cout << "\n\t*******************************************************" << endl;
		cout << "\n\t\tEnter Choice : ";
		cin >> op;
		switch (op)
		{
		case 1: {
			int status = IsLoggedIn();
			if (status == 0) {

				cout << "\n\n\t\tLOGIN FAILED.INVALID PASSWORD AND USERNAME" << endl;
				system("PAUSE");
			}
			else
			{
				cout << "\n\n\t\tLOGIN SUCCESSFULLY" << endl;
				system("PAUSE");
				st.Login_Menu();
			}

			break;
		}
		case 2:
		{

			system("CLS");
			int ch;
			cout << "\n\n\t*******************************************************" << endl;
			cout << "\n\t\t\t CREATE ACCOUNT" << endl;
			cout << "\n\t*******************************************************" << endl;
			string username, password;
			cout << "\n\n  \t\t Enter Username : ";
			cin >> username;
			cout << "\n\n  \t\t Enter Password : ";
			ch = _getch();
			while (ch != 13) {
				password.push_back(ch);
				cout << "x";
				ch = _getch();
			}

			cout << "\n\t*******************************************************" << endl;
			ofstream file;
			file.open("C:\DSA lab\STudent Gradebook System sample " + username + ".txt");
			file << username << endl << password;
			file.close();
			system("PAUSE");
			break;
		}
		case 3:
			exit(0);
		default:
			cout << "Invalid Choice" << endl;
		}
	} while (true);
	return 0;
}