#ifndef LIBRARY_H
#define LIBRARY_H
#include "Book.h"
#include <string>
#include <vector>

class Library {
public:
    bool addBook(const Book& book, std::string& message);
    bool removeBook(int id, std::string& message);
    bool borrowBook(int id, std::string& message);
    bool returnBook(int id, std::string& message);
    const Book* findById(int id) const;
    std::vector<Book> searchByTitle(const std::string& query) const;
    std::vector<Book> allBooks() const;
    std::vector<Book> booksSortedByTitle() const;
    std::vector<Book> booksSortedById() const;
    int totalBooks() const;
    int borrowedCount() const;
    int availableCount() const;
    bool save(const std::string& path, std::string& message) const;
    bool load(const std::string& path, std::string& message);
private:
    std::vector<Book> books_;
};
#endif
