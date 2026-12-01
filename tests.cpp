#include "Library.h"
#include <cassert>
#include <iostream>
#include <cstdio>

int main(){
    Library lib;std::string msg;
    assert(lib.totalBooks()==0&&lib.availableCount()==0);
    assert(!lib.addBook({0,"Bad ID","Author",false},msg));
    assert(!lib.addBook({1,"","Author",false},msg));
    assert(lib.addBook({2,"The C++ Book","A. Author",false},msg));
    assert(lib.addBook({1,"Algorithms","B. Author",true},msg));
    assert(!lib.addBook({1,"Duplicate","Author",false},msg));
    assert(lib.totalBooks()==2&&lib.borrowedCount()==1&&lib.availableCount()==1);
    assert(lib.findById(2)!=nullptr&&lib.findById(99)==nullptr);
    assert(lib.searchByTitle("c++").size()==1);
    assert(lib.borrowBook(2,msg)&&lib.borrowedCount()==2);
    assert(!lib.borrowBook(2,msg));
    assert(lib.returnBook(2,msg)&&lib.availableCount()==1);
    assert(!lib.returnBook(2,msg));
    assert(lib.removeBook(2,msg)&&lib.totalBooks()==1);
    assert(!lib.removeBook(99,msg));
    assert(lib.save("test_library_data.txt",msg));
    Library copy;assert(copy.load("test_library_data.txt",msg));
    assert(copy.totalBooks()==1&&copy.findById(1)!=nullptr);
    std::remove("test_library_data.txt");
    std::cout<<"All capstone tests passed!\\n";
}
