#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
using namespace std;

static string userFinalId; //

//checks didgits of a phone number
bool is_digits3(const string& str)
{
	return str.find_first_not_of("0123456789-") == string::npos;
}

bool is_digits4(const string& str)
{
	return str.find_first_not_of("0123456789") == string::npos;
}

//replaces a line with another line
void replaceLineInFile(const string& filePath, const string& oldLine, const string& newLine) 
{
	ifstream fileIn(filePath);
	if (!fileIn.is_open()) {
		cerr << "Error opening file." << endl; //error output
		return;
	}
	vector<string> lines; //string vector for document lines
	string line; //variable for individual lines
	while (getline(fileIn, line)) {
		if (line == oldLine) {
			lines.push_back(newLine);
		}
		else {
			lines.push_back(line);
		}
	}
	fileIn.close();
	ofstream fileOut(filePath); //output file
	if (!fileOut.is_open()) {
		cerr << "Error opening file." << endl;
		return;
	}

	for (const auto& l : lines) {
		fileOut << l << endl;
	}
	fileOut.close();
}

string findIdfromUser(string a) {

	string fline;
	ifstream inputFile("userBackup.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {

			if (line == a) {
				i++;
				continue;
			}
			if (i == 1) {
				i++;
				continue;
			}
			if (i == 2) {
				fline = line;
				break;
			}


		}
		inputFile.close();
	}
	return fline;
}

//verifies ID
int verifyId(string n) {
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;

		while (getline(inputFile, line)) {

			if (line == n) {
				cout << "Here is the users info: " << endl;
				userFinalId = line;
				inputFile.close();
				return 0;
			}
		}
		inputFile.close();
		return 1;
	}
}
//change user's first name
void changeFirst() {
	string first;
	string firstfull;
	cout << "Please enter a new first name:" << endl;
	cin >> first;
	firstfull = "First Name: " + first;
	string firstrep;

	//saving the old line as a string
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {

			if (line == userFinalId) {
				i++;
				continue;
			}
			if (i == 1) {
				firstrep = line;
				break;
			}
		}
		inputFile.close();
	}
	cout << firstrep << " is being replaced with " << firstfull << endl;
	cout << "Rewriting file..." << endl;
	//Rewriting the file
	replaceLineInFile("users.txt", firstrep, firstfull);
	cout << "First name overwritten!" << endl;
}
//change user's last name
void changeLast() {
	string first;
	string firstfull;
	cout << "Please enter a new last name:" << endl;
	cin >> first;
	firstfull = "Last Name: " + first;
	string firstrep;

	//saving the old line as a string
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {

			if (line == userFinalId) {
				i++;
				continue;
			}
			if (i == 1) {
				i++;
				continue;
			}
			if (i == 2) {
				firstrep = line;
				break;
			}
		}
		inputFile.close();
	}
	cout << firstrep << " is being replaced with " << firstfull << endl;
	cout << "Rewriting file..." << endl;
	//Rewriting the file
	replaceLineInFile("users.txt", firstrep, firstfull);

	cout << "Last name overwritten!" << endl;
}
//change user's address
void changeAdd() {
	string first;
	string firstfull;
	cout << "Please enter a new Address:" << endl;
	cin.ignore();
	getline(cin, first);
	firstfull = "Address: " + first;
	string firstrep;

	//saving the old line as a string
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0; //index for file lines
		while (getline(inputFile, line)) {

			if (line == userFinalId) {
				i++;
				continue;
			}
			if (i == 1) {
				i++;
				continue;
			}
			if (i == 2) {
				i++;
				continue;
			}
			if (i == 3) {
				firstrep = line;
				break;
			}
		}
		inputFile.close();
	}
	cout << firstrep << " is being replaced with " << firstfull << endl;
	cout << "Rewriting file..." << endl;
	//Rewriting the file
	replaceLineInFile("users.txt", firstrep, firstfull);
	cout << "Address overwritten!" << endl;
}
//change user's email address
void changemail() {
	string first;
	string firstfull;
	int k = 0;
	while (k == 0) { // checks if email contains important values
		cout << "Please enter a valid email address" << endl;
		cin >> first;

		if (first.find('@') != string::npos && first.find('.') != string::npos) {
			k = 1;
		}
		else {
			cout << "Invalid email" << endl;
		}
	}
	firstfull = "Email: " + first;
	string firstrep;

	//saving the old line as a string
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {
			if (line == userFinalId) {
				i++;
				continue;
			}
			if (i == 1) {
				i++;
				continue;
			}
			if (i == 2) {
				i++;
				continue;
			}
			if (i == 3) {
				i++;
				continue;
			}
			if (i == 4) {
				firstrep = line;
				break;
			}
		}
		inputFile.close();
	}
	cout << firstrep << " is being replaced with " << firstfull << endl;
	cout << "Rewriting file..." << endl;
	//Rewriting the file
	replaceLineInFile("users.txt", firstrep, firstfull);
	cout << "Email overwritten!" << endl;
}
//change user's phone number
void changePhone() {
	string first;
	string firstfull;
	int k2 = 1;
	while (k2 == 1) {
		cout << "Please enter a new phone number (XXX-XXX-XXXX)" << endl;
		cin >> first;
		bool r = is_digits3(first);

		if (r == 1) {
			k2 = 0;
		}
		else {
			cout << "Phone number must contain only numbers and dashes" << endl;
		}
	}
	firstfull = "Phone Number: " + first;
	string firstrep;

	//saving the old line as a string
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {
			if (line == userFinalId) {
				i++;
				continue;
			}
			if (i >= 1 && i < 5) {
				i++;
				continue;
			}
			if (i == 5) {
				firstrep = line;
				break;
			}
		}
		inputFile.close();
	}
	cout << firstrep << " is being replaced with " << firstfull << endl;
	cout << "Rewriting file..." << endl;
	//Rewriting the file
	replaceLineInFile("users.txt", firstrep, firstfull);
	cout << "Phone Number overwritten!" << endl;
}
//change faculty ID
void changefacId() {
	string first;
	string firstfull;
	int k2 = 1;
	while (k2 == 1) {
		cout << "Please enter a new faculty ID" << endl;
		cin >> first;
		bool r = is_digits4(first);

		if (r == 1) {
			k2 = 0;
		}
		else {
			cout << "Symbols and letters not allowed" << endl;
		}
	}
	firstfull = "Faculty ID: " + first;
	string firstrep;

	//saving the old line as a string
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {

			if (line == userFinalId) {
				i++;
				continue;
			}
			if (i >= 1 && i < 6) {
				i++;
				continue;
			}
			if (i == 6) {
				firstrep = line;
				break;
			}
		}
		inputFile.close();
	}
	cout << firstrep << " is being replaced with " << firstfull << endl;
	cout << "Rewriting file..." << endl;
	//Rewriting the file
	replaceLineInFile("users.txt", firstrep, firstfull);
	cout << "Phone Number overwritten!" << endl;
}
//change username
void changeUser() {
	string first;
	string firstfull;
	cout << "Please enter a new username" << endl;
	cin >> first;
	firstfull = "Username: " + first;
	string firstrep;

	//saving the old line as a string
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {
			if (line == userFinalId || 1 <= i < 6) {
				i++;
				continue;
			}
			if (i < 7 && i >= 1) {
				i++;
				continue;
			}
			if (i == 7) {
				firstrep = line;
				break;
			}
		}
		inputFile.close();
	}
	cout << firstrep << " is being replaced with " << firstfull << endl;
	cout << "Rewriting file..." << endl;
	//Rewriting the file
	replaceLineInFile("users.txt", firstrep, firstfull);
	cout << "Username overwritten!" << endl;
}
//change user password
void changePass() {
	string first;
	string firstfull;
	cout << "Please enter a new password:" << endl;
	cin >> first;
	firstfull = "Password: " + first;
	string firstrep;

	//saving the old line as a string
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {

			if (line == userFinalId) {
				i++;
				continue;
			}
			if (i >= 1 && i < 8) {
				i++;
				continue;
			}
			if (i == 8) {
				firstrep = line;
				break;
			}
		}
		inputFile.close();
	}
	cout << firstrep << " is being replaced with " << firstfull << endl;
	cout << "Rewriting file..." << endl;
	//Rewriting the file
	replaceLineInFile("users.txt", firstrep, firstfull);
	cout << "Password overwritten!" << endl;
}

//Users class
class Users {
private:
	string firstName;
	string lastName;
	string address;
	string username;
	string password;
	string email;
	string pnumber;
	string facId;

public:
	Users();
	Users(string first, string last, string address, string email, string pnumber, string facId, string username, string password);
	void userLogin() const;
	void editUsers() const;
	void searchUsername() const;
	~Users();
};
//parameter constructor
Users::Users(string first, string last, string add, string mail, string p, string f, string user, string pass)
{
	firstName = first;
	lastName = last;
	address = add;
	email = mail;
	pnumber = p;
	username = user;
	password = pass;
	facId = f;
}
//default constructor
Users::Users() : firstName("f"), lastName("l"), username("u"), password("p"), email("e"), pnumber("p"), facId("fa") {

}
//destructor
Users::~Users() {

}
//user login function
void Users::userLogin() const {
	//Creating a new ID
	int id = 10000;
	ifstream inputFile("userBackup.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		while (getline(inputFile, line)) {
			string a = "ID:"; //We will check to see how many ID's there are and create a new ID
			// value based on the amount of previous ID's there are
			int res = line.find(a); //finds how many "ID:" are in the database
			if (res != string::npos) {
				id++;
			}
		}
		inputFile.close();
		cout << "Your ID is: " << id << endl;
		// Writing to a text file
		ofstream outputFile("users.txt", ofstream::app);
		if (outputFile.is_open()) {
			outputFile << "ID: " << id << endl;
			outputFile << "First Name: " << firstName << endl;
			outputFile << "Last Name: " << lastName << endl;
			outputFile << "Address: " << address << endl;
			outputFile << "Email: " << email << endl;
			outputFile << "Phone Number: " << pnumber << endl;
			outputFile << "Faculty ID: " << facId << endl;
			outputFile << "Username: " << username << endl;
			outputFile << "Password: " << password << endl;
			outputFile << endl;

			// Close the file after writing
			outputFile.close();
			cout << "User Created Successfully!" << endl;
		}
		else {
			cout << "Unable to open the file for writing." << endl;
		}
	}
	//Creating a backup
	// Writing to a text file
	ofstream outputFile("userBackup.txt", ofstream::app);
	if (outputFile.is_open()) {
		outputFile << "Username: " << username << endl;
		outputFile << "Password: " << password << endl;
		outputFile << "ID: " << id << endl;
		outputFile << endl;

		// Close the file after writing
		outputFile.close();
	}
	else {
		cout << "Unable to open the file for writing." << endl;
	}
}
//edit users function
void Users::editUsers() const {
	string userId;
	cout << "Enter the ID of a user: " << endl;
	cin >> userId;
	string fullId = "ID: " + userId;
	int c = verifyId(fullId);
	int n = 1;
	if (c == 1) {
		cout << "ID not found. returning to admin menu" << endl;
	}
	else {
		while (n == 1) {
			//Print current info
			ifstream inputFile("users.txt"); // Open the file for reading
			if (inputFile.is_open()) { // Check if the file is successfully opened
				// Read and display each line from the file
				string line;
				int i = 0;
				while (getline(inputFile, line)) {

					if (line == fullId) {
						i++;
						cout << line << endl;
						continue;
					}
					if (i >= 1 && i < 10) {
						i++;
						cout << line << endl;
						continue;
					}
					if (i == 10) {
						break;
					}
				}
				inputFile.close();
			}
			char b;
			//admin menu options
			cout << "What would you like to edit?" << endl;
			cout << "1. First name" << endl;
			cout << "2. Last name" << endl;
			cout << "3. Address" << endl;
			cout << "4. Email" << endl;
			cout << "5. Phone Number" << endl;
			cout << "6. Faculty Number" << endl;
			cout << "7. Username" << endl;
			cout << "8. Password" << endl;
			cout << "9. Admin Menu" << endl;
			cin >> b;
			switch (b) {
			case '1':
				changeFirst();
				break;
			case '2':
				changeLast();
				break;
			case '3':
				changeAdd();
				break;
			case '4':
				changemail();
				break;
			case '5':
				changePhone();
				break;
			case '6':
				changefacId();
				break;
			case '7':
				changeUser();
				break;
			case '8':
				changePass();
				break;
			case '9':
				cout << "Returning to Admin Menu..." << endl;
				n = 0;
				break;
			default:
				cout << "Please enter a valid option" << endl;
				break;
			}
		}
	}
}

void Users::searchUsername() const {
	string username;
	cout << "Enter the username of a user: " << endl;
	cin >> username;
	cout << endl;
	string fullname = "Username: " + username;
	int c = verifyId(fullname);
	int n = 1;
	if (c == 1) {
		cout << "Username not found. returning to admin menu" << endl;
	}
	else {

		string fullId = findIdfromUser(fullname);

		//Print current info
		ifstream inputFile("users.txt"); // Open the file for reading
		if (inputFile.is_open()) { // Check if the file is successfully opened
			// Read and display each line from the file
			string line;
			int i = 0;
			while (getline(inputFile, line)) {

				if (line == fullId) {
					i++;
					cout << line << endl;
					continue;
				}
				if (i >= 1 && i < 10) {
					i++;
					cout << line << endl;
					continue;
				}
				if (i == 10) {
					break;
				}

			}
			inputFile.close();
		}
	}

}
//Start of the Admin Class:
class Admin {
private:
	string user;
	string pass;
public:
	Admin(string username, string password);
	Admin();
	int adminLogin() const;
	~Admin();
};
//parameter constructor
Admin::Admin(string username, string password) {
	user = username;
	pass = password;
}
//default constructor
Admin::Admin()
{

}

//destructor
Admin::~Admin() {

}
//admin login function
int Admin::adminLogin() const {
	ifstream inputFile("admin.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {
			if (line == "Username: " + user) {
				i++;
				continue;
			}
			if (i == 1) {
				if (line == "Password: " + pass) {
					i++;
				}
				else {
					break;
				}
			}
		}
		inputFile.close();
		if (i == 2) {
			cout << "Welcome, " << user << "!" << endl;
			return 1;
			//TODO: Admin Menu
		}
		else {
			cout << "Incorrect username and password" << endl;
			return 0;
		}
	}
	else {
		cout << "Unable to open the file for reading." << endl;
		return 0;
	}
}

