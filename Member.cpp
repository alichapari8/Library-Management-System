#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include "Member.h"


Member::Member(int s_memberId,
               const std::string& s_name,
               const std::string& s_email):
    memberId(s_memberId), name(s_name), email(s_email)
{}

int Member::getMemberId() const {
    return memberId;
}

const std::string& Member::getName() const {
    return name;
}

const std::string& Member::getEmail() const {
    return email;
}
const std::vector<int>& Member::getBorrowedBookIds() const {
    return borrowedBookIds;
}

bool Member::canBorrowMore() const {
    return  static_cast<int> (borrowedBookIds.size()) > MAX_BORROWED_BOOKS;
}

void Member::addBorrowedBook(int bookId) {
    borrowedBookIds.push_back(bookId);
    std::cout<<"you borrowed this book"<<std::endl;
}

bool Member::removeBorrowedBook(int bookId)  {
    auto it = std::find(
        borrowedBookIds.begin(),
        borrowedBookIds.end(),
        bookId
        );

        if (it != borrowedBookIds.end()) {
            borrowedBookIds.erase(it);
            return true;
        }
        return false;

}


void Member::displayMember() const {
    std::cout << "Member ID is : " << getMemberId() << '\n' 
              << "Name : " << getName() << '\n'
              << "Email : " << getEmail() << '\n'
              << "Borrowed books : " << borrowedBookIds.size() << "/" << MAX_BORROWED_BOOKS << '\n';
}













