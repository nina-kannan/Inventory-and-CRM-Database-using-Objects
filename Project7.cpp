/*
 * Name: Nina Kannan
 * EID: nlk536
 * PA7
 * Speight, Spring 2025
 */

#include "Customer.h"
#include "CustomerDB.h"
#include "UTString.h"
#include <iostream>
#include <stdio.h>

void readString(UTString &);
void readNum(int &);

CustomerDB database;

int num_books = 0;
int num_dice = 0;
int num_figures = 0;
int num_towers = 0;

/* clear the inventory and reset the customer database to empty */
void reset(void) {
  database.clear();
  num_books = 0;
  num_dice = 0;
  num_figures = 0;
  num_towers = 0;
}

/*
 * selectInventItem is a convenience function that allows you
 * to obtain a pointer to the inventory record using the item type name
 * word must be "Books", "Dice", "Figures" or "Towers"
 * for example the expression *selectInventItem("Books") returns the
 * current global variable for the number of books in the inventory
 */
int *selectInventItem(UTString word) {
  if (word == "Books") {
    return &num_books;
  } else if (word == "Dice") {
    return &num_dice;
  } else if (word == "Figures") {
    return &num_figures;
  } else if (word == "Towers") {
    return &num_towers;
  }

  /* NOT REACHED */
  return 0;
}

/*
 * this overload of selectInventItem is similar to selectInventItem above,
 * however this overload takes a Customer as a second argument and selects the
 * data member of that Customer that matches "word". The function returns a
 * pointer to one of the three data members from the specified customer.
 */
int *selectInventItem(UTString word, Customer &cust) {
  if (word == "Books") {
    return &cust.books;
  } else if (word == "Dice") {
    return &cust.dice;
  } else if (word == "Figures") {
    return &cust.figures;
  } else if (word == "Towers") {
    return &cust.towers;
  }

  /* NOT REACHED */
  return 0;
}

/*
 * findMax searches through the CustomerDB "database" and returns the Customer
 * who has purchased the most items of the specified type.
 * type must be one of "Books", "Dice", "Figures" or "Towers".
 *
 * Note: if two or more Customers are tied for having purchased the most of that
 * item type then findMax returns the first Customer in the CustomerDB who has
 * purchased that maximal quantity.
 *
 * Note: in the special case (invalid case) where there are zero Customers in
 * the CustomerDB, fundMax returns a null pointer (0)
 */
Customer *findMax(UTString type) {
  Customer *result = 0;
  int max = 0;
  for (int k = 0; k < database.size(); k += 1) {
    Customer &cust = database[k];
    int *p = selectInventItem(type, cust);
    if (*p > max) {
      max = *p;
      result = &cust;
    }
  }

  return result;
}

void processPurchase() {
  UTString name;
  readString(name);
  UTString item;
  int numItem;
  readString(item);
  readNum(numItem);
  if (numItem <= 0) {
    return;
  }
  
  if (numItem > *selectInventItem(item)){
    std::cout << "Sorry " << name.c_str() << ", we only have " << *selectInventItem(item) <<" "<< item.c_str() << std::endl;
  } else {
    *selectInventItem(item) -= numItem;
    *selectInventItem(item, database[name]) += numItem;
  }
}

void processReturn() {
  UTString name;
  readString(name);
  UTString item;
  int numItem;
  readString(item);
  readNum(numItem);

  if (numItem <= 0) {
    return;
  }
  if (!database.isMember(name)){
    std::cout<<"Sorry "<< name.c_str()<<", we do not have you in our database"<<std::endl;
    return;
  }
  if (numItem > *selectInventItem(item, database[name])){
    std::cout <<name.c_str()<<", you do not have "<< numItem <<" "<<item.c_str()<< std::endl;
  } else {
    *selectInventItem(item) += numItem;
    *selectInventItem(item, database[name]) -= numItem;
  }
}

void processSummarize() {
  std::cout<<"There are "<<num_books<<" Books "<<num_dice<<" Dice "<<num_figures<<" Figures and "<<num_towers<<" Towers in inventory"<<std::endl;
  std::cout<<"we have had a total of "<<database.size()<<" different customers"<<std::endl;
  UTString book("Books");
  UTString dice("Dice");
  UTString figure("Figures");
  UTString tower("Towers");
  if (findMax(book) == NULL || findMax(book)->books == 0){
    std::cout<<"no one has purchased any Books"<<std::endl;
  } else {
    std::cout<<findMax(book)->name.c_str()<<" has purchased the most Books ("<<findMax(book)->books<<")"<<std::endl;
  }
  if (findMax(dice) == NULL|| findMax(dice)->dice == 0){
    std::cout<<"no one has purchased any Dice"<<std::endl;
  } else {
    std::cout<<findMax(dice)->name.c_str()<<" has purchased the most Dice ("<<findMax(dice)->dice<<")"<<std::endl;
  }
  if (findMax(figure) == NULL || findMax(figure)->figures == 0){
    std::cout<<"no one has purchased any Figures"<<std::endl;
  } else {
    std::cout<<findMax(figure)->name.c_str()<<" has purchased the most Figures ("<<findMax(figure)->figures<<")"<<std::endl;
  }
  if (findMax(tower) == NULL || findMax(tower)->towers == 0){
    std::cout<<"no one has purchased any Towers"<<std::endl;
  } else {
    std::cout<<findMax(tower)->name.c_str()<<" has purchased the most Towers ("<<findMax(tower)->towers<<")"<<std::endl;
  }
}

void processInventory() {
  UTString item;
  int numItem;
  readString(item);
  readNum(numItem);
  
  *selectInventItem(item) += numItem;
}
