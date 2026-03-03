//Brent Dalebroux
#pragma once
#ifndef BOOKS_H
#define BOOKS_H
#include<iostream>
#include<string>
#include<fstream>

using namespace std;

//Borrowing books / inventory class
class Books
{
private:
	string bookID;
	string bookTitle;
	string bookAuthor;
	string bookPublisher;
	//int bookCount;
	int count;

public:
	Books(); //default
	Books(string id, string title, string author, string publisher, int count); //constructor
	//void Inventory() const;
	virtual ~Books(); //virtual destructor
	void printBook();
	void addBook(Books**& ptrBooks, int& numBooks) const; //add book to inventory
    void subBook(Books**& ptrBooks, int& numBooks, const string& targetID, int quantityToRemove) const; //remove book from inventory
	void updateBook(); //update inventory

    //get functions
	string getBookID();
	string getBookTitle();
	string getBookAuthor();
	string getBookPublisher();
	int getCount();
    
    //set functions
	void setBookID(string id);
	void setBookTitle(string title);
	void setBookAuthor(string author);
	void setBookPublisher(string publisher);
	void setCount(int c);

};
#endif
