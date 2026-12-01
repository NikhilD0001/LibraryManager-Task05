#include "Library.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cctype>

bool Library::addBook(const Book& book, std::string& message) {
    if (book.id <= 0) { message = "Book ID must be a positive integer."; return false; }
    if (book.title.empty() || book.author.empty()) { message = "Title and author cannot be empty."; return false; }
    if (findById(book.id)) { message = "A book with this ID already exists."; return false; }
    books_.push_back(book); message = "Book added."; return true;
}
bool Library::removeBook(int id, std::string& message) {
    auto it=std::find_if(books_.begin(),books_.end(),[id](const Book& b){return b.id==id;});
    if(it==books_.end()){message="Book not found.";return false;}
    books_.erase(it);message="Book removed.";return true;
}
bool Library::borrowBook(int id, std::string& message) {
    auto it=std::find_if(books_.begin(),books_.end(),[id](const Book& b){return b.id==id;});
    if(it==books_.end()){message="Book not found.";return false;}
    if(it->borrowed){message="Book is already borrowed.";return false;}
    it->borrowed=true;message="Book borrowed.";return true;
}
bool Library::returnBook(int id, std::string& message) {
    auto it=std::find_if(books_.begin(),books_.end(),[id](const Book& b){return b.id==id;});
    if(it==books_.end()){message="Book not found.";return false;}
    if(!it->borrowed){message="Book is already available.";return false;}
    it->borrowed=false;message="Book returned.";return true;
}
const Book* Library::findById(int id) const {
    auto it=std::find_if(books_.begin(),books_.end(),[id](const Book& b){return b.id==id;});
    return it==books_.end()?nullptr:&(*it);
}
std::vector<Book> Library::searchByTitle(const std::string& query) const {
    std::vector<Book> result;
    auto lower=[](std::string s){for(char& c:s)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));return s;};
    const auto q=lower(query);
    for(const auto& b:books_) if(lower(b.title).find(q)!=std::string::npos) result.push_back(b);
    return result;
}
std::vector<Book> Library::allBooks() const { return books_; }
std::vector<Book> Library::booksSortedByTitle() const {
    auto v=books_;std::sort(v.begin(),v.end(),[](const Book&a,const Book&b){return a.title<b.title;});return v;
}
std::vector<Book> Library::booksSortedById() const {
    auto v=books_;std::sort(v.begin(),v.end(),[](const Book&a,const Book&b){return a.id<b.id;});return v;
}
int Library::totalBooks() const { return static_cast<int>(books_.size()); }
int Library::borrowedCount() const { return static_cast<int>(std::count_if(books_.begin(),books_.end(),[](const Book&b){return b.borrowed;})); }
int Library::availableCount() const { return totalBooks()-borrowedCount(); }
bool Library::save(const std::string& path,std::string& message) const {
    std::ofstream out(path);
    if(!out){message="Could not open data file for writing.";return false;}
    for(const auto& b:books_) out<<b.id<<'|'<<b.title<<'|'<<b.author<<'|'<<(b.borrowed?1:0)<<'\n';
    if(!out){message="Error while writing data.";return false;}
    message="Library data saved.";return true;
}
bool Library::load(const std::string& path,std::string& message) {
    std::ifstream in(path);
    if(!in){message="No saved file found; starting with an empty library.";return false;}
    std::vector<Book> loaded;std::string line;
    while(std::getline(in,line)){
        if(line.empty())continue;
        std::stringstream ss(line);std::string id,title,author,borrowed,extra;
        if(!std::getline(ss,id,'|')||!std::getline(ss,title,'|')||!std::getline(ss,author,'|')||!std::getline(ss,borrowed,'|')||std::getline(ss,extra,'|')){
            message="Malformed record; load aborted.";return false;
        }
        try{
            int bookId=std::stoi(id),state=std::stoi(borrowed);
            if(bookId<=0||(state!=0&&state!=1)||title.empty()||author.empty()){message="Invalid record; load aborted.";return false;}
            if(std::any_of(loaded.begin(),loaded.end(),[bookId](const Book&b){return b.id==bookId;})){message="Duplicate ID in data file; load aborted.";return false;}
            loaded.push_back({bookId,title,author,state==1});
        }catch(...){message="Invalid numeric data; load aborted.";return false;}
    }
    books_=std::move(loaded);message="Library data loaded.";return true;
}
