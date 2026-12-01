#include "Library.h"
#include <iostream>
#include <limits>

static int readInt(const std::string& prompt){
    int value;std::cout<<prompt;
    while(!(std::cin>>value)){std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');std::cout<<"Please enter a valid number: ";}
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');return value;
}
static std::string readText(const std::string& prompt){std::string s;std::cout<<prompt;std::getline(std::cin,s);return s;}
static void printBooks(const std::vector<Book>& books){
    if(books.empty()){std::cout<<"No books to display.\\n";return;}
    std::cout<<"\\nID | Title | Author | Status\\n";
    for(const auto& b:books)std::cout<<b.id<<" | "<<b.title<<" | "<<b.author<<" | "<<(b.borrowed?"Borrowed":"Available")<<"\\n";
}
int main(){
    Library library;std::string message;
    library.load("library_data.txt",message);std::cout<<message<<"\\n";
    bool running=true;
    while(running){
        std::cout<<"\\n=== LIBRARY MANAGER ===\\n1. Add book\\n2. Remove book\\n3. Search by ID\\n4. Search title\\n5. List all (by ID)\\n6. Borrow book\\n7. Return book\\n8. Report\\n9. Save\\n0. Exit\\n";
        int choice=readInt("Choice: ");
        switch(choice){
        case 1:{Book b;b.id=readInt("ID: ");b.title=readText("Title: ");b.author=readText("Author: ");b.borrowed=false;library.addBook(b,message);std::cout<<message<<"\\n";break;}
        case 2:library.removeBook(readInt("ID to remove: "),message);std::cout<<message<<"\\n";break;
        case 3:{int id=readInt("ID to search: ");const Book*b=library.findById(id);if(b)printBooks({*b});else std::cout<<"Book not found.\\n";break;}
        case 4:printBooks(library.searchByTitle(readText("Title search: ")));break;
        case 5:printBooks(library.booksSortedById());break;
        case 6:library.borrowBook(readInt("ID to borrow: "),message);std::cout<<message<<"\\n";break;
        case 7:library.returnBook(readInt("ID to return: "),message);std::cout<<message<<"\\n";break;
        case 8:std::cout<<"Total: "<<library.totalBooks()<<" | Borrowed: "<<library.borrowedCount()<<" | Available: "<<library.availableCount()<<"\\n";break;
        case 9:library.save("library_data.txt",message);std::cout<<message<<"\\n";break;
        case 0:library.save("library_data.txt",message);std::cout<<message<<"\\nGoodbye!\\n";running=false;break;
        default:std::cout<<"Invalid menu option.\\n";
        }
    }
    return 0;
}
