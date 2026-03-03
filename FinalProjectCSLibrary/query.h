#pragma once
#include <iostream>
using namespace std;

class Query {
public:
	string id; //Query ID
	string type; //Search based on this type
	string item; //Item within search bar
public:
	Query();
	Query(string id, string type, string item); //Constructor
	Query(const Query& q); //Copy Constructor
	~Query(); //Destructor
};

//default constructor
Query::Query() {

}
//parameter constructor
Query::Query(string id, string type, string item) {
	this->id = id;
	this->type = type;
	this->item = item;
}
//copy constructor
Query::Query(const Query& q) {
	this->id = q.id;
	this->type = q.type;
	this->item = q.item;
}
//destructor
Query::~Query() {

}