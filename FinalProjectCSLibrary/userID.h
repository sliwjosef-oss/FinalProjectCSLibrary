//Josef Sliwinski
#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>

using namespace std;

//external variables (mainly for referencing the static variables within the main)
extern Books** ptrBooks;
extern int bookCount; 
extern string getCurrentTime();
static void rewriteBooks(Books** ptrBooks, int numBooks);
static void searchUi();

class userID {
protected:
	string impId;
public:
	userID();
	virtual string getimpId() = 0;
	void setuserId(string user) {
		//Creating a static ID variable
		ifstream inputFile("userBackup.txt"); // Open the file for reading
		if (inputFile.is_open()) { // Check if the file is successfully opened
			// Read and display each line from the file
			string line; //string to hold individual file line
			int i2 = 0;
			while (getline(inputFile, line)) {
				if (line == "Username: " + user) {
					i2++;
					continue;
				}
				if (i2 == 1) {
					i2++;
					continue;
				}
				if (i2 == 2) {
					impId = line;
					break;
				}
			}
			inputFile.close();
		}
	};
	virtual ~userID();
	virtual void userInfo() const;
};

//default constructor
userID::userID()
{

}


//destructor
userID::~userID() {

}

//user info class
void userID::userInfo() const {
	cout << endl;
	cout << "Here is your user info:" << endl;
	cout << "-----------------------\n\n";
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		int i = 0;
		while (getline(inputFile, line)) {
			if (line == impId) {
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
	cout << "-----------------------" << endl;
	cout << endl;
}

//user object derived class
class userObject : public userID {
private:
	string id2;
public:

	string getimpId() {
		return impId;
	}
	userObject();
	~userObject();
	virtual void menu() const;
	void borrowBook() const;
	void returnBook() const;
	void checkHistory() const;
	void currentBorrowed() const;
	void printUserSummary() const;
};


//default constructor
userObject::userObject()
{

}

//destructor
userObject::~userObject() {

}

//Borrows a book from the library
void userObject::borrowBook() const {
	cout << endl;
	ifstream currentFile("currentBorrows.txt");
	int borrowedCount = 0;
	string line;
	string userIdentifier = id2.substr(4); // Matches your file format
	
	while (getline(currentFile, line)) {
		if (line.length() >= 9 && line.substr(9) == userIdentifier) {
			borrowedCount++;
		}
	}
	currentFile.close();

	if (borrowedCount >= 4) {
		cout << "\nBORROWING DENIED\n";
		cout << "You currently have " << borrowedCount << " books checked out.\n";
		cout << "Maximum allowed: 4 books at a time.\n";
		cout << "Please return some books before borrowing more.\n\n";
		return;
	}

	cout << "Requesting to borrow a book! (You have " << (4 - borrowedCount) << " borrows remaining)\n";
	cout << "Available Books:\n";
	cout << "----------------\n";
	
	for (int i = 0; i < bookCount; i++) {
		ptrBooks[i]->printBook();
	}
	cout << endl;
	string idPick;
	cout << "Insert the ID of a book you would like to borrow: ";
	getline(cin, idPick);

	for (int i = 0; i < bookCount; i++) {
		if (ptrBooks[i]->getBookID() == idPick) {

			cout << "Do you wish to request to borrow the following book [Y/N]: " << endl;
			ptrBooks[i]->printBook();

			char appDen;
			cin >> appDen;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << endl;

			while (appDen != 'Y' && appDen != 'N') {
				"OOPS! Try again [Y/N]: ";
				cin >> appDen;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << endl;
			}

			if (appDen == 'N') {
				continue; //Continue down the list
			}
			else {
				ofstream file("pendingBorrows.txt", ios::app);
				if (file.is_open()) {
					file << "User " << id2 << endl;
					file << "Book ID: " << ptrBooks[i]->getBookID() << endl;
					file << "Title: " << ptrBooks[i]->getBookTitle() << endl;
					file << "Author: " << ptrBooks[i]->getBookAuthor() << endl;
					file.close();
					return;
				}
				else {
					cerr << "Error opening books.txt!" << endl;
				}
				
			}
		}
	}
	cout << endl;
}

//Return a book you currently have borrowed
void userObject::returnBook() const {
	cout << "\nReturn a book! Here are your current books:\n";
	cout << "------------------------------------------\n";
	ifstream currentFile("currentBorrows.txt");
	if (!currentFile.is_open()) {
		cerr << "Error opening currentBorrows.txt!\n";
		return;
	}
	string line;
	string userIdentifier = "User " + id2;
	vector<string> currentBooksBorrowed;
	bool hasBorrowedCurrently = false;
	int borrowNumber = 1;
	while (getline(currentFile, line)) {
		if (line == userIdentifier) {
			hasBorrowedCurrently = true;
			string bookId, title, author, checkoutDate;
			string borrowNumberString = "[" + to_string(borrowNumber) + "]";

			if (getline(currentFile, bookId) &&
				getline(currentFile, title) &&
				getline(currentFile, author) &&
				getline(currentFile, checkoutDate)) {
				cout << borrowNumberString << endl;
				cout << bookId << endl;
				cout << title << endl;
				cout << author << endl;
				cout << checkoutDate << "\n" << endl;
				currentBooksBorrowed.push_back(borrowNumberString);
				currentBooksBorrowed.push_back(bookId);
				currentBooksBorrowed.push_back(title);
				currentBooksBorrowed.push_back(author);
				currentBooksBorrowed.push_back(checkoutDate);
				borrowNumber++;

			}
			else {
				for (int i = 0; i < 5 && getline(currentFile, line); i++) {}
			}
		}
	}

	if (!hasBorrowedCurrently) {
		cout << "No Books detected. Returning. . ." << endl;
	}
	int selectNum;
	cout << "Type in the id of the book you wish to return: " << endl;
	cin >> selectNum;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	string selectNumStringConvert = to_string(selectNum);
	
	for (size_t i = 0; i < currentBooksBorrowed.size(); i++) {
		if (currentBooksBorrowed[i] == selectNumStringConvert) {

			string sbId, sTitle, sAuthor, sCheckoutdate;
			sbId = currentBooksBorrowed[i+1];
			sTitle = currentBooksBorrowed[i+2];
			sAuthor = currentBooksBorrowed[i+3];
			sCheckoutdate = currentBooksBorrowed[i+4];
			cout << "Do you wish to return the following book [Y/N]: \n";
			cout << sbId << endl;
			cout << sTitle << endl;
			cout << sAuthor << endl;
			cout << sCheckoutdate << endl;
			cout << "\n";
			char appDen;
			cin >> appDen;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << endl;

			while (appDen != 'Y' && appDen != 'N') {
				cout << "OOPS! Try again! [Y/N]: ";
				cin >> appDen;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << endl;
			}

			if (appDen == 'N') {
				cout << "Cancelling book return. Returning. . .\n" << endl;
				return;
			} else {
				string sCheckindate = getCurrentTime();

				// 1. Add to history.txt
				ofstream historyFile("history.txt", ios::app);
				if (historyFile.is_open()) {
					historyFile << "User " << id2 << endl;
					historyFile << sbId << endl;
					historyFile << sTitle << endl;
					historyFile << sAuthor << endl;
					historyFile << sCheckoutdate << endl;
					historyFile << "Date Checked In: " << sCheckindate << endl << endl;
					historyFile.close();
				}
				else {
					cerr << "Error writing to history.txt!" << endl;
				}

				//Update book inventory (increment count)
				string bookId = sbId.substr(9); // Extract ID number
				bool bookFound = false;
				for (int i = 0; i < bookCount; i++) {
					if (ptrBooks[i]->getBookID() == bookId) {
						ptrBooks[i]->setCount(ptrBooks[i]->getCount() + 1);
						bookFound = true;
						break;
					}
				}

				if (!bookFound) {
					cerr << "Warning: Book not found in inventory!" << endl;
				}

				// 3. Remove from currentBorrows.txt
				ifstream currentIn("currentBorrows.txt");
				vector<string> currentLines;
				string currentLine;
				bool skipNextFive = false;

				while (getline(currentIn, currentLine)) {
					if (currentLine == userIdentifier) {
						string tempBookId;
						getline(currentIn, tempBookId);
						if (tempBookId == sbId) {
							// Skip this record (user + next 4 lines)
							skipNextFive = true;
							for (int i = 0; i < 4; i++) getline(currentIn, currentLine);
							continue;
						}
						else {
							// Keep this record
							currentLines.push_back(currentLine);
							currentLines.push_back(tempBookId);
							for (int i = 0; i < 4; i++) {
								getline(currentIn, currentLine);
								currentLines.push_back(currentLine);
							}
						}
					}
					else if (!skipNextFive) {
						currentLines.push_back(currentLine);
					}
					else {
						skipNextFive = false;
					}
				}
				currentIn.close();

				// Write updated currentBorrows.txt
				ofstream currentOut("currentBorrows.txt");
				for (const auto& line : currentLines) {
					currentOut << line << endl;
				}
				currentOut.close();

				// Update books.txt
				rewriteBooks(ptrBooks, bookCount);
				cout << "Book successfully returned!\n";
			}
		}
	}
}

//Looks at your past borrows/returns
void userObject::checkHistory() const {
	cout << endl;
	cout << "\nYour Borrowing History:\n";
	cout << "-----------------------\n";

	ifstream historyFile("history.txt");
	if (!historyFile.is_open()) {
		cerr << "No borrowing history found.\n";
		return;
	}

	string line;
	string userIdentifier = "User " + id2; // This must match exactly what's in the file
	bool foundHistory = false;
	int entryCount = 0;

	while (getline(historyFile, line)) {
		// Check if this line matches the user's ID
		if (line == userIdentifier) {
			foundHistory = true;
			entryCount++;

			// Read and display the next 5 lines (book details + dates)
			string bookId, title, author, checkoutDate, returnDate;

			if (getline(historyFile, bookId) &&
				getline(historyFile, title) &&
				getline(historyFile, author) &&
				getline(historyFile, checkoutDate) &&
				getline(historyFile, returnDate)) {

				cout << "\nEntry #" << entryCount << ":\n";
				cout << bookId << endl;
				cout << title << endl;
				cout << author << endl;
				cout << checkoutDate << endl;
				cout << returnDate << endl;
			}

			// Skip the empty line between entries if it exists
			if (historyFile.peek() == '\n') {
				historyFile.ignore();
			}
		}
		else {
			// Skip non-matching entries (advance to next potential entry)
			while (getline(historyFile, line) && !line.empty()) {
				// Keep reading until we hit an empty line
			}
		}
	}
	historyFile.close();

	if (!foundHistory) {
		cout << "You have no borrowing history.\n";
	}
	cout << "\n-----------------------\n";
}

//Looks at books you are currently borrowing
void userObject::currentBorrowed() const {
	cout << endl;
	cout << "\nYour current Borrowed Books:\n";
	cout << "---------------------------\n";
	ifstream currentFile("currentBorrows.txt");

	if (!currentFile.is_open()) {
		cerr << "Error opening current borrows file!\n";
		return;
	}
	string line;
	string userIdentifier = "User " + id2;
	bool foundBooks = false;

	while (getline(currentFile, line)) {
		if (line == userIdentifier) {
			foundBooks = true;
			string bookId, title, author, checkoutDate;

			if (getline(currentFile, bookId) &&
				getline(currentFile, title) &&
				getline(currentFile, author) &&
				getline(currentFile, checkoutDate)) {
				cout << "\nBook ID: " << bookId.substr(9) << endl;
				cout << title << endl;
				cout << author << endl;
				cout << checkoutDate << "\n" << endl;
			}
			else {
				for (int i = 0; i < 5 && getline(currentFile, line); i++) {}
			}
		}
	}
	currentFile.close();

	if (!foundBooks) {
		cout << "You currently have no books checked out.\n";
	}
	cout << "---------------------------\n" << endl;
}

//Prints out user Information
void userObject::printUserSummary() const {
	userInfo();
	checkHistory();
	currentBorrowed();
}

//user menu
void userObject::menu() const {
	int i = 0;
	//menu options
	while (i == 0) {
		cout << endl;
		cout << "Please enter a command" << endl;
		cout << "1. Borrow Book" << endl;
		cout << "2. Return Book" << endl;
		cout << "3. History" << endl;
		cout << "4. User Info" << endl;
		cout << "5. Currently Borrowed Books" << endl;
		cout << "6. Print User Summary" << endl;
		cout << "7. Search Books" << endl;
		cout << "8. Log Out" << endl;
		
		int b;
		cin >> b;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

        //switch statement for menu options
		switch (b) {
		case 1:
			borrowBook();
			break;
		case 2:
			returnBook();
			break;
		case 3:
			checkHistory();
			break;
		case 4:
			userInfo();
			break;
		case 5:
			currentBorrowed();
			break;
		case 6:
			cout << "\n--------------\n";
			cout << "User Summary";
			cout << "\n--------------\n" << endl;
			cout << endl;
			printUserSummary();
			break;
		case 7:
			searchUi();
			break;
		case 8:
			cout << "Logging out" << endl;
			i = 1;
			break;
		default:
			cout << "Please enter a valid option" << endl;
			break;
		}
	}
}
