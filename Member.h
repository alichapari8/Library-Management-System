//
// Created by HP on 12/1/2026.
//

#ifndef LIBRARYMANAGEMENTSYSTEM_MEMBER_H
#define LIBRARYMANAGEMENTSYSTEM_MEMBER_H
#include <string>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>


class Member {

public:
    static constexpr int MAX_BORROWED_BOOKS = 3;
private:
    int memberId;
    std::string name;
    std::string email;
    std::vector<int> borrowedBookIds;

    public:

    Member(int s_memberId,
               const std::string& s_name,
               const std::string& s_email);

    
    //Getters
    int getMemberId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;
    const std::vector<int>& getBorrowedBookIds() const;
    bool canBorrowMore() const;

    //functions
    void addBorrowedBook(int  bookId);
    bool removeBorrowedBook(int  bookId);

    //display
    void displayMember() const;


};




#endif //LIBRARYMANAGEMENTSYSTEM_MEMBER_H
