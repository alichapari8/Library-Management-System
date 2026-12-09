#include <iostream>
#include <string> // [NEW]
#include <limits> // [NEW]
#include "Book.h"
#include "Member.h"
#include "Library.h"

namespace { // [NEW] توابع کمکی فقط برای همین فایل محدود شدند

    void clearInput() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int readInt(const std::string& prompt) {
        int x;
        while (true) {
            std::cout << prompt;
            if (std::cin >> x) {
                clearInput();
                return x;
            }
            std::cout << "Invalid input, try again.\n";
            clearInput();
        }
    }

    std::string readLine(const std::string& prompt) {
        std::string s;
        std::cout << prompt;
        std::getline(std::cin, s);
        return s;
    }

    void printMenu() {
        std::cout << "\n--- Library Menu ---\n"
                  << "1. Add Book\n"
                  << "2. Remove Book\n"
                  << "3. Add Member\n"
                  << "4. Remove Member\n"
                  << "5. Borrow Book\n"
                  << "6. Return Book\n"
                  << "7. Search Book by ID\n"
                  << "8. Search Books by Name\n"
                  << "9. Search Books by Author\n"
                  << "10. Search Member by ID\n"
                  << "11. Display All Books\n"
                  << "12. Display All Members\n"
                  << "13. Display Borrowed Books of Member\n"
                  << "0. Exit\n";
    }

}

int main() {
    Library library;

    // creake books
    library.addBook(Book(101, "Clean code", "Robert Martin", 2008, false));
    library.addBook(Book(102, "c++ programming", "Bjarne strong", 2013, false));
    //create member
    library.addMember(Member(1, "Ali", "ali@gmail.com"));
    library.addMember(Member(2, "Sara", "sara@gmail.com"));

    while (true) { // [NEW]
        printMenu();
        int choice = readInt("Choice: ");

        switch (choice) {
            case 1: {
                int id = readInt("Book ID: ");
                std::string name = readLine("Name: ");
                std::string author = readLine("Author: ");
                int year = readInt("Year: ");
                library.addBook(Book(id, name, author, year, false));
                break;
            }
            case 2:
                library.removeBook(readInt("Book ID to remove: "));
                break;
            case 3: {
                int id = readInt("Member ID: ");
                std::string name = readLine("Name: ");
                std::string email = readLine("Email: ");
                library.addMember(Member(id, name, email));
                break;
            }
            case 4:
                library.removeMember(readInt("Member ID to remove: "));
                break;
            case 5:
                library.borrowBook(readInt("Member ID: "), readInt("Book ID: "));
                break;
            case 6:
                library.returnBook(readInt("Member ID: "), readInt("Book ID: "));
                break;
            case 7:
                library.searchBookById(readInt("Book ID: "));
                break;
            case 8:
                library.searchBooksByName(readLine("Name keyword: "));
                break;
            case 9:
                library.searchBooksByAuthor(readLine("Author keyword: "));
                break;
            case 10:
                library.searchMemberById(readInt("Member ID: "));
                break;
            case 11:
                library.displayAllBooks();
                break;
            case 12:
                library.displayAllMembers();
                break;
            case 13:
                library.displayBorrowedBooks(readInt("Member ID: "));
                break;
            case 0:
                return 0;
            default:
                std::cout << "Wrong choice!\n";
                break;
        }
    }





    return 0;
}