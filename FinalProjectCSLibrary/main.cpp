//Group 4: Brent Dalebroux, Tom Lovesee, Josef Sliwinski
#include <iostream>
#include <algorithm>
#include <cctype>
#include <vector>
#include <ctime>
#include <iomanip>
#include <sstream> // stringstream library
#include <chrono> // chrono library for system time
#include "books.h"
#include "query.h"
#include "users.h"
#include "userID.h"

using namespace std;

// Ignore the following two lines for now
static Books** ptrBooks; // referential pointer array
static int bookCount; // holds count for books

// get current system time
static string getCurrentTime() {
	auto now = chrono::system_clock::now();
	time_t currentTime = chrono::system_clock::to_time_t(now);
	tm localTime;
    //use system clock for time
	localtime_s(&localTime, &currentTime);

	stringstream sstr; //declare stringstream variable
	sstr << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
	return sstr.str();
}

// Logs all books from text file into pointer list
int loadBooks(Books**& ptrBooks) {
	ifstream file("books.txt");
	if (!file.is_open()) {
		cerr << "Failed to open books.txt" << endl;
		return 0;
	}
	string id, title, author, publisher, quantityLabel;
	int count;
	vector<Books*> tempBooks; // Books vector pointer
	while (getline(file, id)) {
		getline(file, title);
		getline(file, author);
		getline(file, publisher);
		getline(file, quantityLabel);

		// Extract values from lines
		string bookID = id.substr(4);
		string bookTitle = title.substr(7);
		string bookAuthor = author.substr(8);
		string bookPublisher = publisher.substr(11);
		count = stoi(quantityLabel.substr(10));
		Books* b = new Books(bookID, bookTitle, bookAuthor, bookPublisher, count); // new Books pointer
		tempBooks.push_back(b);
	}
	file.close();
	size_t size = tempBooks.size(); // Scale the pointer array to the amount of books
	ptrBooks = new Books* [size]; // Assign the size to the actual array
	for (size_t i = 0; i < size; ++i) { // Populate all the Books within the vector into the pointer array
		ptrBooks[i] = tempBooks[i];
	}
	return static_cast<int>(tempBooks.size()); //Returns what will be the book count
}

//Rewrite Books Sheet
static void rewriteBooks(Books** ptrBooks, int numBooks) 
{
	ofstream file("books.txt", ios::trunc);  // Truncate to overwrite
	if (!file.is_open()) {
		cerr << "Error opening books.txt for rewriting!" << endl;
		return;
	}

    //loop to get each book item and replace any text/values (If any changes were made such as quantity or title) in the txt file
	for (int i = 0; i < numBooks; ++i) {
		file << "ID: " << ptrBooks[i]->getBookID() << endl;
		file << "Title: " << ptrBooks[i]->getBookTitle() << endl;
		file << "Author: " << ptrBooks[i]->getBookAuthor() << endl;
		file << "Publisher: " << ptrBooks[i]->getBookPublisher() << endl;
		file << "Quantity: " << ptrBooks[i]->getCount() << endl;
	}
	file.close();
}

//Lower Case conversions
string toLowerCase(string str) {
	transform(str.begin(), str.end(), str.begin(), ::tolower);
	return str;
}

//Finds matches for the query
void compareBook(Query q) {
	cout << endl << "Current Book Count: " << bookCount << endl;
	cout << endl;
	string search = toLowerCase(q.item); //search is set to lowercase by default
	string field = q.type;
	int resultCount = 0; //initialize results counted

	for (int i = 0; i < bookCount; i++) 
    {
		Books* selectBook = ptrBooks[i]; // Grabs each book from the pointer array to be compared to the query
		bool matching = false; // initialize boolean variable to false to keep track if their is a match and or are matches
		
		//match title to search query
		if (q.type == "Title" && toLowerCase(selectBook->getBookTitle()).find(search) != string::npos) {
			matching = true;
		}

        //match author to search query
		else if (q.type == "Author" && toLowerCase(selectBook->getBookAuthor()).find(search) != string::npos) {
			matching = true;
		}

        //match publisher to search query
		else if (q.type == "Publisher" && toLowerCase(selectBook->getBookPublisher()).find(search) != string::npos) {
			matching = true;
		}

        //if matching, increase counted results and print out the book to display
		if (matching) {
			resultCount++;
			selectBook->printBook();
		}
	}
	cout << endl;
	if (resultCount == 0) {
		cout << "No matches Found for your query!" << endl;
	}
	else {
		cout << "Matches found: " << resultCount << endl;
	}
}

//Beginning of the Book Search Query UI
static void searchUi() {
	cout << endl;
	cout << "Welcome to the library Book Search!" << endl;
	bool loop = false; //default boolean loop value
	while (loop != true) {
		cout << "What would you like to search by?" << endl;
		cout << "1 - Title" << endl;
		cout << "2 - Author" << endl;
		cout << "3 - Publisher" << endl;
		cout << "4 - Quit" << endl;
		int qx;
		cin >> qx;
		cout << endl;
		while (qx < 1 || qx > 3) {
			cout << "Oops! Try again!" << endl;
			cin >> qx;
			cout << endl;
		}
		string searchInput;
		cout << "Alright. Now try searching what you want to search for given what you just selected: ";
		cin.ignore();
		getline(cin, searchInput);
		Query queryInput;
		cout << endl;
		switch (qx) {
		case (1):
			queryInput = Query("TestID", "Title", searchInput);
			break;
		case (2):
			queryInput = Query("TestID", "Author", searchInput);
			break;
		case (3):
			queryInput = Query("TestID", "Publisher", searchInput);
			break;
		}
		//querySearch(queryInput);
		compareBook(queryInput);
		loop = true;
	}
	cout << endl << "SearchUI Stopped!" << endl;
}

//Removes lines from a text file
void removeLines(const string& filename, const vector<int>& linesToRemove) 
{
	ifstream inputFile(filename);
	if (!inputFile.is_open()) {
		cerr << "Error opening file!" << std::endl;
		return;
	}
	vector<string> lines; //string vector for file lines
	string line; //variable to hold individual line
	int lineNumber = 1; //initialize to starting line in file
    //go through each line of the file
	while (getline(inputFile, line)) {
		if (find(linesToRemove.begin(), linesToRemove.end(), lineNumber) == linesToRemove.end()) {
			lines.push_back(line);
		}
		lineNumber++;
	}
	inputFile.close();
    //output file
	ofstream outputFile(filename);
	if (!outputFile.is_open()) {
		cerr << "Error opening file!" << endl;
		return;
	}
	for (const auto& l : lines) {
		outputFile << l << endl;
	}
	outputFile.close();
}

//Deletes a user
void deleteUsers() {
	int check = 0;
	while (check == 0) {
		char Y;
		cout << "Are you sure you want to delete a user? (Y or N)" << endl;
		cin >> Y;
        //verify input to delete user
		if (Y == 'Y') {
			//delete user
			string user;
			cout << "Please enter the ID of the user you want to delete" << endl;
			cin >> user;
			string fulluser = "ID: " + user;
			int value = 0;
			int check2 = 0;
			//Opening the txt file, saves as a vector
			ifstream inputFile("users.txt"); // Open the file for reading
			if (inputFile.is_open()) // Check if the file is successfully opened
            { 
				// Read and display each line from the file
				string line;
				while (getline(inputFile, line)) 
                {
					value++;
					if (line == fulluser) 
                    {
						check2 = 1;
						break;
					}
				}
				inputFile.close();
			}
			if (check2 == 0) 
            {
				cout << "No User found. Returning to the admin menu" << endl;
				check = 1;
				}
			else 
            {
				//Deletes the value form the txt
				cout << value << endl;
				string filename = "users.txt"; //file of registered users
                //integer vector for the file lines
				vector<int> linesToRemove; 
				for (int i = 0; i < 10; i++) 
                {
					linesToRemove.push_back(value - 1 + i);
				}
				removeLines(filename, linesToRemove);
				cout << "User removed successfully!" << endl;
				check = 1;
			}
		}
        else {
			cout << "Returning to admin menu" << endl;
			check = 1;
			break;
		}
	}
}

//Verifies name
int verifyname(string n) {
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
        //verify if username is already in use
		while (getline(inputFile, line)) {
			if (line == n) {
				cout << "Username already taken" << endl;
				inputFile.close();
				return 0;
			}
		}
		inputFile.close();
		return 1;
	}
}

//Checks phone number for specific digits
bool is_digits(const string& str)
{
	return str.find_first_not_of("0123456789-") == string::npos;
}

bool is_digits2(const string& str)
{
	return str.find_first_not_of("0123456789") == string::npos;
}

//Creates Users
void createUsers() { //Asks the user for inputs
	cout << endl;
	string b;
	//initializing data strings
	string firstName;
	string lastName;
	string address;
	string email;
	string pnumber;
	string username;
	string password;
	string facId;
    //verify creating new user
	cout << "You are now creating a new user. Are you sure you want to create a new user? (Y to continue, N to go back to main menu)" << endl;
	cin >> b;
	if (b == "Y") {
		cout << "Please enter a first name" << endl;
		cin >> firstName;
		cout << "Please enter a last name" << endl;
		cin >> lastName;
		cout << "Please enter an address" << endl;
		cin.ignore();
		getline(cin, address);
		int k2 = 1;
		while (k2 == 1) {
			cout << "Please enter a phone number (XXX-XXX-XXXX)" << endl;
			cin >> pnumber;
            //verify phonenumber is valid input
			bool r = is_digits(pnumber);
			if (r == 1) {
				k2 = 0;
			}
			else {
				cout << "Phone number must contain only numbers and dashes" << endl;
			}
		}
		int k = 0;
		while (k == 0) { // checks if email contains necessary values
			cout << "Please enter a valid email address" << endl;
			cin >> email;
			if (email.find('@') != string::npos && email.find('.') != string::npos) 
            {
				k = 1;
			}
			else {
				cout << "Invalid email" << endl;
			}
		}
		int k3 = 1;
		while (k3 == 1) {
			cout << "Please enter a faculty ID" << endl;
			cin >> facId;
			//verify phonenumber is valid input
			bool r = is_digits2(facId);
			if (r == 1) {
				k3 = 0;
			}
			else {
				cout << "Faculty ID must enter numbers only" << endl;
			}
		}
		int i = 0;
		while (i == 0) {
			//Here we will check to see if the username is new or already in the database
			cout << "Please enter a username" << endl;
			cin >> username;
			string lin2 = "Username: " + username;
			i = verifyname(lin2);
		}
		cout << "Please enter a password" << endl;
		cin >> password;
		int l = 0;
		while (l == 0) { //Verifies password
			string password2;
			cout << "Please verify your password by typing it in again" << endl;
			cin >> password2;
			if (password == password2) {
				l = 1;
				cout << "Password verified" << endl;
			}
			else {
				cout << "Passwords do not match. Please enter a password" << endl;
				cin >> password;
			}
		}
		Users Users(firstName, lastName, address, email, pnumber, facId, username, password);
		Users.userLogin();
	}
	else {
		cout << "Returning to the main menu" << endl;
	}
}

//Add a book to inventory
void addItem() {
	cout << endl;
	cin.ignore();
	string id, title, author, publisher;
	int count;
	cout << "ADD BOOK: " << endl;
	cout << "Enter Book Id: ";
	getline(cin, id);
    //loop through file of books to verify if book already exists or new book
	for (int i = 0; i < bookCount; ++i) 
    {
		if (ptrBooks[i]->getBookID() == id) 
        {
			int addCount;
			cout << "Book already exists! Would you still like to add copies to the following book [Y/N]:" << endl << endl;
			ptrBooks[i]->printBook();
			string yn; //holds user input for yes/no confirmation
			cin >> yn;
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); //ignore's blank input
            //while input is invalid, request new input
            while (yn != "Y" && yn != "N")
            {
                cout << "Invalid input! Try again: ";
                cin >> yn;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
			//if Yes (Y)
            if (yn == "Y") {
				cout << "Great! Insert How many will you be adding to this book's stock: ";
				cin >> addCount;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				ptrBooks[i]->setCount(ptrBooks[i]->getCount() + addCount);
				cout << "Book count updated! New quantity: " << ptrBooks[i]->getCount() << endl;
				rewriteBooks(ptrBooks,bookCount);
				return;
			}
            //if No (N)
			else if (yn == "N"){
				cout << "Opted out of modifying book. Returning....." << endl << endl;
				return;
			}
		}
	}
    //add new book to the list
	cout << "Book Id does not exist! Starting new book creation....." << endl << endl;
	cout << "Enter Title: ";
	getline(cin, title);
	cout << "Enter Author: ";
	getline(cin, author);
	cout << "Enter publisher: ";
	getline(cin, publisher);
	cout << "Enter number of copies: ";
	cin >> count;
	cin.ignore(numeric_limits<streamsize>::max(), '\n'); //ignore blank newline
	Books newBook = Books(id, title, author, publisher, count);
	newBook.addBook(ptrBooks,bookCount);
	bookCount++;
	cout << "Book Added!" << endl;
}

//Remove a book from inventory
void removeItem() {
	cout << endl;
	cin.ignore();
	string id;
	int amount;
	cout << "REMOVE BOOK:" << endl;
	cout << "Enter Book ID to remove from: ";
	getline(cin, id);
	cout << "Great. Now enter the amount of books you would like to remove given this id: ";
	cin >> amount;
	cin.ignore(numeric_limits<streamsize>::max(), '\n'); //ignore blank newline

	// Create a dummy object just to call the method
	Books temp;
	temp.subBook(ptrBooks, bookCount, id, amount);
	rewriteBooks(ptrBooks, bookCount);
}

//function for counting total users
int totalUsers() {
	cout << endl;
	int i = 0;
	string findTot = "ID: ";
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
		while (getline(inputFile, line)) {
			int tot = line.find(findTot);
			if (tot != string::npos) {
				i++;
				continue;
			}
		}
		inputFile.close();
	}
	return i / 2;
}

//Select a book to change within the library
void inventoryChange() {
	cout << endl;
	string selectId;
	cout << "Input an id for a book you would like to change: ";
	cin >> selectId; //user input
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
    //loop through list of books
	for (int i = 0; i < bookCount; i++) {
		if (ptrBooks[i]->getBookID() == selectId) {
			cout << "Book found! Would you still like to change the following book [Y/N]: " << endl;
			ptrBooks[i]->printBook();
			cout << endl;
			char confirmDeny;
			cin >> confirmDeny;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
			while (confirmDeny != 'Y' && confirmDeny != 'N') {
				cout << "Incorrect input. Try again: ";
				cin >> confirmDeny;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
            //if no, return to menu
			if (confirmDeny == 'N') {
				cout << "No longer editting said book. Returning. . . . ." << endl;
				return;
			} 
            //if yes, rewrite book info in file
            else if (confirmDeny == 'Y'){
				ptrBooks[i]->updateBook();
				rewriteBooks(ptrBooks, bookCount);
				return;
			}
			else {
				cout << "Invalid Command. Returning. . . ." << endl;
				return;
			}
		}
	}
	cout << "Book with ID not found. Returning. . . ." << endl;
}

//borrowing books request
void borrowRequests() {
	cout << endl;
	// Load pending requests
	ifstream inFile("pendingBorrows.txt");
	if (!inFile.is_open()) {
		cerr << "Error: Could not open pendingBorrows.txt" << endl;
		return;
	}

	// Store all pending requests
	vector<string> pendingRequests; //string vector for pending requests in file
	string line; //string for each individual line in file
	while (getline(inFile, line)) {
		pendingRequests.push_back(line);
	}
	inFile.close();

	// Display requests with numbers
	cout << "\nPending Borrow Requests:\n";
	cout << "-----------------------------\n";
    //loop through each line in the file
	for (size_t i = 0; i < pendingRequests.size(); i += 4) 
    {
		cout << "Request #" << (i / 4 + 1) << ":\n";
		cout << pendingRequests[i] << endl;   // User ID
		cout << pendingRequests[i + 1] << endl; // Book ID
		cout << pendingRequests[i + 2] << endl; // Due Date
		cout << pendingRequests[i + 3] << endl; // Status
		cout << endl;
	}
	cout << "-----------------------------\n";

	// Approval process
	char choice;
	cout << "Would you like to approve a borrow request? [Y/N]: ";
	cin >> choice;
	cin.ignore();
	if (toupper(choice) == 'Y') {
		int requestNum;
		cout << "Enter the request number to approve: ";
		cin >> requestNum;
		cin.ignore();
		bool requestMatched = false;
        //loop through each of pending request in the file
		for (size_t i = 0; i < pendingRequests.size(); i += 4) 
        {
			if (requestNum == (i / 4 + 1)) 
            {
				requestMatched = true;
				string uId = pendingRequests[i];
				string bId = pendingRequests[i + 1];
				string bTitle = pendingRequests[i + 2];
				string bAuthor = pendingRequests[i + 3];
				string checkedOut = getCurrentTime(); //Converts time into string
				ofstream file("currentBorrows.txt", ios::app);
				if (file.is_open()) 
                {
					file << uId << endl;
					file << bId << endl;
					file << bTitle << endl;
					file << bAuthor << endl;
					file << "Date Checked Out: " << checkedOut << endl << endl;
					file.close();
				}
				else {
					cerr << "Error opening currentBorrows.txt!" << endl;
					return;
				}
				
				for (int i = 0; i < bookCount; i++) 
                {
					if (ptrBooks[i]->getBookID() == bId.substr(9)) 
                    {
						ptrBooks[i]->setCount(ptrBooks[i]->getCount() - 1);
						break;
					}
				}
                //rewrite the book and count
				rewriteBooks(ptrBooks, bookCount);
                //erase the fulfilled pending request
				pendingRequests.erase(pendingRequests.begin() + i, pendingRequests.begin() + i + 4);
                //output to file for saving
				ofstream outFile("pendingBorrows.txt");
				for (const auto& req : pendingRequests) 
                {
					outFile << req << endl;
				}
				outFile.close();
				break;
			}
		}
        //verify request
		if (requestMatched) {
			cout << "Book approved & Inventory Updated! Returning. . . ." << endl;
		} else {
			cout << "Book not found! Returning" << endl;
		}
		return;
	} 
    else {
		return;
	}
}

//change a history record
void historyChange() {
	cout << endl;
	cout << "\nEdit Historical Borrow Records\n";
	cout << "-------------------------------\n";

	ifstream history("history.txt");
	vector<vector<string>> historyRecords; //Vector for all history records
	vector<string> currentRecord; //Values within a history record
	string line;

	if (!history) {
		cerr << "Error: Could not open history file!\n";
		return;
	}
	
	while (getline(history, line)) {
		if (line.empty()) {
			if (!currentRecord.empty()) {
				historyRecords.push_back(currentRecord);
				currentRecord.clear();
			}
			continue;
		}
		currentRecord.push_back(line);
	}

	//Conditional implemented incase file ends with an empty line
	if (!currentRecord.empty()) {
		historyRecords.push_back(currentRecord);
	}
	history.close();
	cout << "Historical Records:\n";
	cout << "--------------------\n";
	for (size_t i = 0; i < historyRecords.size(); i++) {
		cout << "[" << i + 1 << "]\n";
		for (const auto& field : historyRecords[i]) {
			cout << field << "\n";
		}
		cout << "\n";
	}
	int recordPick;
	cout << "Enter the number of the record to edit (0 to cancel): ";
	cin >> recordPick;
	cin.ignore();

	while (recordPick <= 0 || recordPick > (historyRecords.size())) {
		cout << "Invalid input; try again.: ";
		cin >> recordPick;
		cin.ignore();
	}

	vector<string>& recordToEdit = historyRecords[recordPick - 1]; //Grabs the history Record to edit
	cout << "\nWhich field would you like to edit?\n";
	cout << "1. User ID\n";
	cout << "2. Book ID\n";
	cout << "3. Title\n";
	cout << "4. Author\n";
	cout << "5. Date Checked Out\n";
	cout << "6. Date Checked In\n";
	cout << "Enter your choice: ";
	int fieldChoice;
	cin >> fieldChoice;
	cin.ignore();

	while (fieldChoice < 1 || fieldChoice > 6) {
		cout << "Invalid input. Please try again!\n";
		cin >> fieldChoice;
		cin.ignore();
	}
	string newValue;
	string fieldName;

	switch (fieldChoice) {
		case 1: 
			fieldName = "User ID"; 
			break;
		case 2: 
			fieldName = "Book ID"; 
			break;
		case 3: 
			fieldName = "Title"; 
			break;
		case 4: 
			fieldName = "Author"; 
			break;
		case 5: 
			fieldName = "Date Checked Out"; 
			break;
		case 6: 
			fieldName = "Date Checked In"; 
			break;
		default: 
			break;
	}
	cout << "Current " << fieldName << ": " << recordToEdit[fieldChoice - 1].substr(fieldName.length() + 2) << "\n";

	if (fieldName.find("Date") != string::npos) {
		// Handle date input
		int year, month, day, hour, min, sec;
		bool validDate = false;

		while (!validDate) {
			cout << "Enter new date (YYYY-MM-DD HH:MM:SS format):\n";

			// Year input
			do {
				cout << "Year (2000-2025): ";
				cin >> year;
				cin.ignore();
			} while (year < 2000 || year > 2025);

			// Month input
			do {
				cout << "Month (1-12): ";
				cin >> month;
				cin.ignore();
			} while (month < 1 || month > 12);

			// Day input with validation
			int maxDay = 31;
			if (month == 4 || month == 6 || month == 9 || month == 11) {
				maxDay = 30;
			}
			else if (month == 2) {
				maxDay = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 29 : 28;
			}

			do {
				cout << "Day (1-" << maxDay << "): ";
				cin >> day;
				cin.ignore();
			} while (day < 1 || day > maxDay);

			// Time input
			do {
				cout << "Hour (0-23): ";
				cin >> hour;
				cin.ignore();
			} while (hour < 0 || hour > 23);

			do {
				cout << "Minute (0-59): ";
				cin >> min;
				cin.ignore();
			} while (min < 0 || min > 59);

			do {
				cout << "Second (0-59): ";
				cin >> sec;
				cin.ignore();
			} while (sec < 0 || sec > 59);

			// Format the date
			char buffer[20];
			snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d %02d:%02d:%02d",
				year, month, day, hour, min, sec);
			newValue = buffer;
			cout << "New " << fieldName << " will be: " << newValue << "\n";
			cout << "Confirm this change? (y/n): ";
			char confirm;
			cin >> confirm;
			cin.ignore();
			validDate = (tolower(confirm) == 'y');
		}
	} 
    else {
		cout << "Enter new " << fieldName << ": ";
		getline(cin, newValue);
	}
	recordToEdit[fieldChoice - 1] = fieldName + ": " + newValue;

	// Write all records back to file
	ofstream outFile("history.txt", ios::trunc);

	if (!outFile) {
		cerr << "Error: Could not open file for writing!" << endl;
		return;
	}

	for (const auto& record : historyRecords) {
		for (const auto& field : record) {
			outFile << field << "\n";
		}
		outFile << "\n"; // Add empty line between records
	}
	outFile.close();
	cout << "Record updated successfully!\n";
}

//Logs in admin
void admincheck() {
	cout << endl;
	string username;
	string password;
	cout << "Please enter a username: " << endl;
	cin >> username;
	cout << "Please enter a password:" << endl;
	cin >> password;
	Admin Admin(username, password);
	int thing = Admin.adminLogin();
	
	if (thing == 1) {
		int i = 0;
        //admin menu options
		while (i == 0) {
			cout << endl;
			cout << endl;
			cout << "Please enter a command" << endl;
			cout << "1. Add Inventory Item" << endl;
			cout << "2. Delete Inventory Item" << endl;
			cout << "3. Add a user" << endl;
			cout << "4. Delete a user" << endl;
			cout << "5. Edit Inventory Details" << endl;
			cout << "6. Edit User Details" << endl;
			cout << "7. Search by username" << endl;
			cout << "8. Total Active Users" << endl;
			cout << "9. Search Books" << endl;
			cout << "10. See Borrow Requests" << endl;
			cout << "11. Edit a History Record" << endl;
			cout << "12. Log Out" << endl;
			int b;
			cin >> b;
			cin.clear();
			Users Users(username, username, username, username, username, username, username, username);
            //switch cases for admin input
			switch (b) {
			case 1:
				addItem();
				break;
			case 2:
				removeItem();
				break;
			case 3:
				createUsers();
				break;
			case 4:
				deleteUsers();
				break;
			case 5:
				inventoryChange();
				break;
			case 6:
				Users.editUsers();
				break;
			case 7:
				Users.searchUsername();
				break;
			case 8:
				cout << "\n------------------\n";
				cout << "Total active users: " << totalUsers() << endl;
				cout << "------------------\n";
				break;
			case 9:
				searchUi();
				break;
			case 10:
				borrowRequests();
				break;
			case 11:
                historyChange();
				break;
			case 12:
				i = 1;
				break;
			default:
				cout << "Please enter a valid option" << endl;
				break;
			}
			cin.clear();
		}		
	}
}

//Logs in user
void usercheck() {
	cout << endl;
	string user;
	string pass;
	cout << "Please enter your username: " << endl;
	cin >> user;
	cout << "Please enter your password: " << endl;
	cin >> pass;
	int i = 0;
	ifstream inputFile("users.txt"); // Open the file for reading
	if (inputFile.is_open()) { // Check if the file is successfully opened
		// Read and display each line from the file
		string line;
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
	}
	if (i == 2) {
		cout << endl;
		cout << "Welcome, " << user << "!" << endl;
		
		userObject ptr;
		
		userID* usd = &ptr;
		
		usd->setuserId(user);
		cout << "Student Information";
		ptr.menu();
		cout << endl;
		
		delete usd;

		
	}
	else {
		cout << "Incorrect username and password" << endl;
	}
}

//Main Function
int main() {
	ptrBooks = nullptr;
	bookCount = loadBooks(ptrBooks);
	int end = 0;

	for (int i = 0; i < bookCount; i++) {
		ptrBooks[i]->printBook();
	}

    //main menu options
	while (end != 1) {
		cout << endl;
		cout << "Please choose an option:" << endl;
		cout << "1. Register New Users" << endl;
		cout << "2. Admin Login" << endl;
		cout << "3. User Login" << endl;
		cout << "4. Exit" << endl;
		int a;
		cin >> a;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

        //switch cases for input
		switch (a) {
		case 1:
			createUsers();
			break;
		case 2:
			admincheck();
			break;
		case 3:
			usercheck();
			break;
		case 4:
			end = 1;
		default:
			cout << "Please enter a valid option" << endl;
		}
	}
    //delete pointer arrays
	for (int l = 0; l < bookCount; ++l) {
		delete ptrBooks[l]; // Clean up old data
		ptrBooks[l] = nullptr;
	}
	return 0;
}
