

#ifndef LIBRARY_MANAGEMENT_SYSTEM_BOOK_H
#define LIBRARY_MANAGEMENT_SYSTEM_BOOK_H

#include <string>
#include <iostream>

class Book {
private:
    int bookId;
    std:: string name;
    std:: string author;
    int year;
    bool taken ;

public:
    Book(int s_id, std::string s_name, std::string s_author, int s_year, bool s_taken)
        : bookId(s_id), name(std::move(s_name)), author(std::move(s_author)), year(s_year), taken(s_taken) {}

    // Getters
    int getBookId() const;
    const std::string& getName() const;
    const std::string& getAuthor() const;
    int getYear() const;
    bool isTaken() const;

    // Book Operations
    void borrowBook();
    void returnBook();

    // Display
    void displayBook() const ;

};

#endif //LIBRARY_MANAGEMENT_SYSTEM_BOOK_H
