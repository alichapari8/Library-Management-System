

#include "Book.h"

int Book::getBookId() const {
    return bookId;
}

const std::string& Book::getName() const {
    return name;
}
const std::string& Book::getAuthor() const {
    return author;
}

int Book::getYear() const {
    return year;
}

bool Book::isTaken() const {
    return taken;
}

void Book::borrowBook() {
    if (taken) {
        std::cout << "This book is already borrowed!\n";
    }
    else {
        taken = true;
    }
}

void Book::returnBook() {
    if (taken) {
        std::cout << "Thank you for returning\n";
        taken = false;
    } else {
        std::cout << "nobody borrow this book\n";
    }
}

void Book::displayBook() const {
    std::cout << "Book id is : " << getBookId() << '\n'
              << "Book name is : " << getName() << '\n'
              << "Book author is : " << getAuthor() << '\n'
              << "Book year is : " << getYear() << '\n'
              << "Status: " << (isTaken() ? "Borrowed" : "Available") << '\n';
}
