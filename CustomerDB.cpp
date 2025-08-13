/*
 * Name: Nina Kannan
 * EID: nlk536
 * PA7
 * Speight, Spring 2025
 */
#include <iostream>
#include <cassert>
#include "UTString.h"
#include "CustomerDB.h"

using namespace std;

const int default_capacity = 1;

Customer::Customer(UTString name) { // done, please do not edit
    this->books = 0;
    this->dice = 0;
    this->figures = 0;
    this->towers = 0;
    this->name = name;
}

CustomerDB::CustomerDB(void) { // done, please do not edit
    this->capacity = default_capacity;
    this->data = new Customer[this->capacity];
    this->length = 0;
}

int CustomerDB::size(void) { // done, please do not edit
    return this->length;
}

CustomerDB::~CustomerDB(void) { // done, please do not edit
    delete[] this->data;
}



void CustomerDB::clear(void) { // done, please do not edit
    delete[] this->data;
    this->capacity = default_capacity;
    this->data = new Customer[this->capacity];
    this->length = 0;
}

Customer& CustomerDB::operator[](int k) { // done, please do not edit
    assert(k >= 0 && k < this->length);
    return this->data[k];
}

Customer& CustomerDB::operator[](UTString name) { // not done, your effort goes here
	int i;
    for (i = 0; i < this->length; i++){
        if (name == this->data[i].name){
            return this->data[i];
        }
    }
    this->length++;
    if (this->length > this->capacity){
        Customer* temp = new Customer[this->capacity * 2];
        for (int j = 0; j < this->capacity; j++){
            temp[j] = this->data[j];
        }
        this->capacity *= 2;
        delete[] this->data;
        this->data = temp;
    }
    Customer newGuy(name);
    this->data[i] = newGuy;
    return this->data[i];
}

bool CustomerDB::isMember(UTString name) { 
    for(int i = 0; i < this->length; i++){
        if (name == this->data[i].name){
            return true;
        }
    }
    return false;
}
