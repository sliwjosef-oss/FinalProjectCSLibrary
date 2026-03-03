//Brent Dalebroux
#include "books.h"
#include<iostream>
#include<fstream>
#include<string>
#include<iomanip>
#include <vector>
#include <algorithm>
using namespace std;

//default constructor
Books::Books() {
	count = 0;
}

//parameter constructor
Books::Books(string id, string title, string author, string publisher, int count) 
{
	bookID = id;
	bookTitle = title;
	bookAuthor = author;
	bookPublisher = publisher;
	this->count = count;
}

//destructor
Books::~Books()
{
	//deletes book objects from heap memory
	
}

//Getters
string Books::getBookID() 
{
	return bookID;
}
string Books::getBookTitle() 
{
	return bookTitle;
}
string Books::getBookAuthor() 
{
	return bookAuthor;
}
string Books::getBookPublisher() 
{
	return bookPublisher;
}
int Books::getCount() 
{
	return count;
}

// Setters
void Books::setBookID(string id) 
{
	bookID = id;
}

void Books::setBookTitle(string title) 
{
	bookTitle = title;
}

void Books::setBookAuthor(string author) 
{
	bookAuthor = author;
}

void Books::setBookPublisher(string publisher) 
{
	bookPublisher = publisher;
}

void Books::setCount(int c) 
{
	count = c;
}

//add books to inventory
void Books::addBook(Books**& ptrBooks, int& numBooks) const{
    //declare pointer arrays
	Books* newBook = new Books(this->bookID, this->bookTitle, this->bookAuthor, this->bookPublisher, this->count);
	Books** newArray = new Books*[numBooks + 1];
    //loop through the index arrays
    for (int i = 0; i < numBooks; ++i) {
        newArray[i] = ptrBooks[i];
    }
    newArray[numBooks] = newBook; //assign the new book to the new array
    //delete the old array after assigning values to new array
	if(ptrBooks != nullptr) {
		for (int i = 0; i < numBooks; ++i) {
			newArray[i] = ptrBooks[i];
		}
		delete[] ptrBooks;
	}
    //new array assigned to global static pointer array
    ptrBooks = newArray;
    //output file to update books file
	ofstream file("books.txt", ios::app);
	if (file.is_open()) {
		file << "ID: " << bookID << endl;
		file << "Title: " << bookTitle << endl;
		file << "Author: " << bookAuthor << endl;
		file << "Publisher: " << bookPublisher << endl;
		file << "Quantity: " << count << endl;
		file.close();
	}
	else {
		cerr << "Error opening books.txt!" << endl;
	}
}

//delete from inventory
void Books::subBook(Books**& ptrBooks, int& numBooks, const string& targetID,int quantityToRemove) const{
	int index = -1;
    //loop through each index of the array
	for (int i = 0; i < numBooks; i++) {
		if (ptrBooks[i]->bookID == targetID) {
			index = i;
			break;
		}
	}
    //if book doesn't exist, return
	if (index == -1) {
		cout << "Book with ID << " << targetID << " not found." << endl;
		return;
	}
	Books* targetBook = ptrBooks[index]; //new pointer array assigned values of current index
	targetBook->count -= quantityToRemove; //reduce count of book
    //if books still remain, reduce count
	if (targetBook->count > 0) {
		cout << "Reduced quantity. Remaining copies: " << targetBook->count << endl;
		return;
	}
    //delete the removed book from the inventory
	delete targetBook;
	Books** newBooksArray = new Books * [numBooks - 1]; //new pointer array
    //loop through the array indexes
	for (int i = 0, j = 0; i < numBooks; ++i) {
		if (i != index) {
			newBooksArray[j++] = ptrBooks[i];
		}
	}
    //delete the pointer array
	delete[] ptrBooks;
	ptrBooks = newBooksArray;
	--numBooks;
	cout << "Book removed successfully!" << endl;
}

//print books
void Books::printBook() 
{
	cout << "ID: " << this->getBookID() << endl;
	cout << "Title: " << this->getBookTitle() << endl;
	cout << "Author: " << this->getBookAuthor() << endl;
	cout << "Publisher: " << this->getBookPublisher() << endl;
	cout << "Count: " << this->getCount() << endl;
	cout << endl;
}

//update inventory
void Books::updateBook(){
    //menu options to update book inventory
	cout << "Select what property of the book to update: " << endl;
	cout << "1 - ID" << endl;
	cout << "2 - Title" << endl;
	cout << "3 - Author" << endl;
	cout << "4 - Publisher" << endl;
	cout << "5 - Count" << endl;
	int selectEdit; //user input
	cin >> selectEdit;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
	//check for values less than 1 or greater than 5
	while (selectEdit > 5 || selectEdit < 1) {
		cout << "OOPS. Try again: ";
		cin >> selectEdit;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	//switch cases for updating inventory
	switch(selectEdit){
	case 1: {
		cout << "Update the ID. Please insert the new ID: ";
		string nId;
		cin >> nId;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		this->setBookID(nId);
		break;
	}
	case 2: {
		cout << "Update the Title. Please insert the new Title: ";
		string nTitle;
		cin >> nTitle;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		this->setBookTitle(nTitle);
		break;
	}
	case 3: {
		cout << "Update the Author. Please insert the new Author: ";
		string nAuthor;
		cin >> nAuthor;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		this->setBookAuthor(nAuthor);
		break;
	}
	case 4: {
		cout << "Update the Publisher. Please insert the new Publisher: ";
		string nPublisher;
		cin >> nPublisher;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		this->setBookPublisher(nPublisher);
		break;
	}
	case 5: {
		cout << "Update the Count. Please insert the new Count: ";
		int nCount;
		cin >> nCount;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		this->setCount(nCount);
		break;
	}
	default:
		break;
	}
	cout << "Changes have been made!" << endl;
}