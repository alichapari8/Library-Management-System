#include <iostream>
#include <vector>
#include "Library.h"
#include <algorithm>

Book* Library::findBookById(int bookId) {
    for (Book& book : books) {
        if (book.getBookId() == bookId) return &book;
    }
    return nullptr;
}

Member* Library::findMemberById(int memberId) {
    for (Member& member : members) {
        if (member.getMemberId() == memberId) return &member;
    }
    return nullptr;
}

const Book* Library::findBookById(int bookId) const {
    for (const Book& book : books) {
        if (book.getBookId() == bookId) return &book;
    }
    return nullptr;
}

const Member* Library::findMemberById(int memberId) const {
    for (const Member& member : members) {
        if (member.getMemberId() == memberId) return &member;
    }
    return nullptr;
}

bool Library::addBook(const Book& book) {
    if (findBookById(book.getBookId()) != nullptr) {
        std::cout << "Error: Book ID " << book.getBookId() << " already exists!\n";
        return false;
    }
    books.push_back(book);
    return true;
}

bool Library::addMember(const Member& member) {
    if (findMemberById(member.getMemberId()) != nullptr) {
        std::cout << "Error: Member ID " << member.getMemberId() << " already exists!\n";
        return false;
    }
    members.push_back(member);
    return true;
}

bool Library::removeBook(int bookId) { // [NEW]
    const Book* book = findBookById(bookId);
    if (book == nullptr) {
        std::cout << "Book does not exist\n";
        return false;
    }
    if (book->isTaken()) {
        std::cout << "Cannot remove a borrowed book\n";
        return false;
    }

    auto it = std::remove_if(books.begin(), books.end(),
        [bookId](const Book& b) { return b.getBookId() == bookId; });
    books.erase(it, books.end());
    return true;
}

bool Library::removeMember(int memberId) { // [NEW]
    const Member* member = findMemberById(memberId);
    if (member == nullptr) {
        std::cout << "Member does not exist\n";
        return false;
    }
    if (!member->getBorrowedBookIds().empty()) {
        std::cout << "Cannot remove a member who has borrowed books\n";
        return false;
    }

    auto it = std::remove_if(members.begin(), members.end(),
        [memberId](const Member& m) { return m.getMemberId() == memberId; });
    members.erase(it, members.end());
    return true;
}

bool Library::borrowBook(int memberId, int bookId) {
    Member* member = findMemberById(memberId);
    Book* book = findBookById(bookId);

    if (member == nullptr) {
        std::cout << "Error: Member not found!\n";
        return false;
    }
    if (book == nullptr) {
        std::cout << "Error: Book not found!\n";
        return false;
    }
    if (!member->canBorrowMore()) {
        std::cout << "Cannot borrow more members!\n";
        return false;
    }

    if (book->isTaken()) {
        std::cout << "Error: Book is already borrowed!\n";
        return false;
    }

    book->borrowBook();
    member->addBorrowedBook(bookId);
    return true;
}

bool Library::returnBook(int memberId, int bookId) {
    Member* member = findMemberById(memberId);
    Book* book = findBookById(bookId);

    if (member == nullptr || book == nullptr) {
        std::cout << "Error: Invalid Member ID or Book ID!\n";
        return false;
    }
    if (!book->isTaken()) {
        std::cout << "Error: This book was not borrowed!\n";
        return false;
    }
    if (!member->removeBorrowedBook(bookId)) {
        std::cout << "Error: This member did not borrow this specific book!\n";
        return false;
    }

    book->returnBook();
    return true;
}

void Library::displayAllBooks() const {
    if (books.empty()) {
        std::cout << "No books in the library.\n";
        return;
    }
    for (const Book& book : books) {
        book.displayBook();
        std::cout << "------------------------\n";
    }
}

void Library::displayAllMembers() const {
    if (members.empty()) {
        std::cout << "No members registered.\n";
        return;
    }
    for (const Member& member : members) {
        member.displayMember();
    }
}

void Library::searchBookById(int bookId) const {
    const Book* book = findBookById(bookId);
    if (book != nullptr) {
        book->displayBook();
    } else {
        std::cout << "Book does not exist.\n";
    }
}

void Library::searchBooksByName(const std::string& keyword) const { // [NEW]
    bool found = false;
    for (const Book& book : books) {
        if (book.getName().find(keyword) != std::string::npos) {
            book.displayBook();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No book found with this name\n";
    }
}

void Library::searchBooksByAuthor(const std::string& authorKeyword) const { // [NEW]
    bool found = false;
    for (const Book& book : books) {
        if (book.getAuthor().find(authorKeyword) != std::string::npos) {
            book.displayBook();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No book found for this author\n";
    }
}

void Library::searchMemberById(int memberId) const {
    const Member* member = findMemberById(memberId);
    if (member != nullptr) {
        member->displayMember();
    } else {
        std::cout << "Member does not exist.\n";
    }
}

void Library::displayBorrowedBooks(int memberId) const {
    const Member* member = findMemberById(memberId);
    if (member == nullptr) {
        std::cout << "Member does not exist.\n";
        return;
    }

    const auto& borrowedIds = member->getBorrowedBookIds();
    if (borrowedIds.empty()) {
        std::cout << member->getName() << " has no borrowed books.\n";
        return;
    }

    std::cout << "Books borrowed by " << member->getName() << ":\n";
    for (int id : borrowedIds) {
        const Book* book = findBookById(id);
        if (book != nullptr) {
            std::cout << " - [" << book->getBookId() << "] " << book->getName()
                      << " by " << book->getAuthor() << '\n';
        }
    }
}

bool Library::saveBooksToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cout << "cannot open file \n";
        return false;
    }

    for (const Book& book : books) {
        out << book.getBookId() << '|'
            << book.getName() << '|'
            << book.getAuthor() << '|'
            << book.getYear() << '|'
            << book.isTaken() << '\n';
    }

    return true;

}

void Library::loadBooksFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return;
    }

    books.clear();
    std::string line;

    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string idStr, name, author, yearStr, takenStr;

        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, name, '|') &&
            std::getline(ss, author, '|') &&
            std::getline(ss, yearStr, '|') &&
            std::getline(ss, takenStr, '|')) {

            int id = std::stoi(idStr);
            int year = std::stoi(yearStr);
            bool taken = (std::stoi(takenStr) != 0);

            books.emplace_back(id, name, author, year, taken);
            }
    }
}


bool Library::saveMembersToFile(const std::string &filename) const {
    std::ofstream outfile(filename);
    if (!outfile.is_open()) {
        std::cout << "Cannot open file " << filename << std::endl;
        return false;
    }
    for (const Member& member : members) {
        outfile << member.getMemberId() << '|'
            << member.getName() << '|'
            << member.getEmail() << '\n';
    }

    return  true;
}

void Library::loadMembersFromFile(const std::string &filename) {
    std::ifstream infile(filename);
    if (!infile.is_open()) {
        return;
    }
    members.clear();
    std::string line ;
    while (std::getline(infile, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, name, email;

        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, name, '|') &&
            std::getline(ss, email, '|')) {
            int id = std::stoi(idStr);
            members.emplace_back(id, name, email);
        }
    }

}






