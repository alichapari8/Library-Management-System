
#ifndef LIBRARYMANAGEMENTSYSTEM_LIBRARY_H
#define LIBRARYMANAGEMENTSYSTEM_LIBRARY_H

#include <iostream>
#include "Book.h"
#include "Member.h"
#include <vector>
#include <sstream>
#include <string>
#include <fstream>

class Library {
  private:
  std::vector <Book> books;
  std::vector <Member> members;

  Book* findBookById(int bookId);
  Member* findMemberById(int memberId);

  const Book* findBookById(int bookId) const;
  const Member* findMemberById(int memberId) const;



  public:
  bool addBook(const Book& book);
  bool addMember(const Member& member);

  bool saveBooksToFile(const std::string& fileName) const;
  void loadBooksFromFile(const std::string& fileName);

  bool removeBook(int bookId);
  bool removeMember(int memberId);

  bool borrowBook(int memberId , int bookId);
  bool returnBook(int memberId , int bookId);

  void searchBookById(int bookId)const;
  void searchMemberById(int memberId)const;
  void searchBooksByName(const std::string& bookName) const;
  void searchBooksByAuthor(const std::string& bookAuthor) const;

  void displayAllBooks()const;
  void displayAllMembers()const;
  void displayBorrowedBooks(int memberId)const;

  bool saveMembersToFile(const std::string& filename) const;
  void loadMembersFromFile(const std::string& filename);


};


#endif //LIBRARYMANAGEMENTSYSTEM_LIBRARY_H
