#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;


struct Review {
    string reviewer;
    string content;
    Review() = default;
    Review(const string& reviewer, const string& content){
        this->reviewer = reviewer;
        this->content = content;
    }
};

struct Book {
    int id;
    string title;
    string author;
    vector<Review> reviews;
    Book() = default;
    Book(int id, const string& title, const string& author) {
        this->id = id;
        this->title = title;
        this->author = author;
    }
};

class Library {
private:
    vector<Book> books;
    int nextBookId = 1;

    static string toLower(string s) {
        transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return tolower(c); });
        return s;
    }

public:
    int addBook(const string& title, const string& author) {
        books.emplace_back(nextBookId, title, author);
        return nextBookId++;
    }

    bool removeBook(int bookId) {
        auto it = find_if(books.begin(), books.end(), [bookId](const Book& b) { return b.id == bookId; });
        if (it == books.end()) return false;
        books.erase(it);
        return true;
    }

    Book* findBookById(int bookId) {
        for (auto& b : books) if (b.id == bookId) return &b;
        return nullptr;
    }

    void listBooks() const {
        if (books.empty()) {
            cout << "No books in library yet.\n";
            return;
        }
        cout << "Books in library:\n";
        for (const auto& b : books) {
            cout << "  [" << b.id << "] \"" << b.title << "\" by " << b.author
                << " (reviews: " << b.reviews.size() << ")\n";
        }
    }

    bool addReviewToBook(int bookId, const string& reviewer, const string& content) {
        Book* b = findBookById(bookId);
        if (!b) return false;
        b->reviews.emplace_back(reviewer, content);
        return true;
    }

    void listReviewsForBook(int bookId) const {
        auto it = find_if(books.begin(), books.end(), [bookId](const Book& b) { return b.id == bookId; });
        if (it == books.end()) {
            cout << "Book with id " << bookId << " not found.\n";
            return;
        }
        const Book& b = *it;
        cout << "Reviews for \"" << b.title << "\" by " << b.author << ":\n";
        if (b.reviews.empty()) {
            cout << "  No reviews yet.\n";
            return;
        }
        for (size_t i = 0; i < b.reviews.size(); ++i) {
            const Review& r = b.reviews[i];
            cout << "  Review " << (i + 1) << " — " << r.reviewer << ":\n";
            cout << "    \"" << r.content << "\"\n";
        }
    }

    void searchReviews(const string& query) const {
        string q = toLower(query);
        bool found = false;
        for (const auto& b : books) {
            for (size_t i = 0; i < b.reviews.size(); ++i) {
                const Review& r = b.reviews[i];
                string reviewerLower = toLower(r.reviewer);
                string contentLower = toLower(r.content);
                if (reviewerLower.find(q) != string::npos ||
                    contentLower.find(q) != string::npos) {
                    if (!found) {
                        cout << "Search results for \"" << query << "\":\n";
                        found = true;
                    }
                    cout << "  Book [" << b.id << "] \"" << b.title << "\" by " << b.author << "\n";
                    cout << "    Review " << (i + 1) << " — " << r.reviewer << ":\n";
                    cout << "      \"" << r.content << "\"\n";
                }
            }
        }
        if (!found) {
            cout << "No reviews matched the query \"" << query << "\".\n";
        }
    }
};

void readLineIgnoreEmpty(string& out) {
    getline(cin, out);
}

int main() {
    Library lib;

    lib.addBook("The Little Prince", "Antoine de Saint-Exupery");
    lib.addBook("Clean Code", "Robert C. Martin");
    lib.addReviewToBook(1, "Andra", "A touching and poetic story for all ages.");
    lib.addReviewToBook(2, "Crist", "Great practical advice for writing better code.");
    lib.addReviewToBook(2, "David", "Some opinions are strong but the book is useful.");

    while (true) {
        cout << "\n--- Library Reviews ---\n";
        cout << "1) List books\n";
        cout << "2) Add book\n";
        cout << "3) Add review to book\n";
        cout << "4) Show reviews for a book\n";
        cout << "5) Search reviews / reviewers\n";
        cout << "6) Remove book\n";
        cout << "0) Exit\n";
        cout << "Choose an option: ";

        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting.\n";
            break;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        }

        if (choice == 1) {
            lib.listBooks();
        }
        else if (choice == 2) {
            string title, author;
            cout << "Enter book title: ";
            getline(cin, title);
            if (title.empty()) {
                cout << "Title cannot be empty. Aborting add.\n";
                continue;
            }
            cout << "Enter author: ";
            getline(cin, author);
            int id = lib.addBook(title, author);
            cout << "Added book [" << id << "] \"" << title << "\".\n";
        }
        else if (choice == 3) {
            lib.listBooks();
            cout << "Enter book id to add review to: ";
            int id;
            if (!(cin >> id)) {
                cout << "Invalid id.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            Book* b = lib.findBookById(id);
            if (!b) {
                cout << "Book not found.\n";
                continue;
            }
            string reviewer, content;
            cout << "Reviewer name: ";
            getline(cin, reviewer);
            if (reviewer.empty()) {
                cout << "Reviewer name cannot be empty.\n";
                continue;
            }
            cout << "Review content: ";
            getline(cin, content);
            lib.addReviewToBook(id, reviewer, content);
            cout << "Review added.\n";
        }
        else if (choice == 4) {
            lib.listBooks();
            cout << "Enter book id to show reviews: ";
            int id;
            if (!(cin >> id)) {
                cout << "Invalid id.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            lib.listReviewsForBook(id);
        }
        else if (choice == 5) {
            string query;
            cout << "Enter search text (will match reviewer names and review content): ";
            getline(cin, query);
            if (query.empty()) {
                cout << "Empty query — please enter something.\n";
                continue;
            }
            lib.searchReviews(query);
        }
        else if (choice == 6) {
            lib.listBooks();
            cout << "Enter book id to remove: ";
            int id;
            if (!(cin >> id)) {
                cout << "Invalid id.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (lib.removeBook(id)) {
                cout << "Book removed.\n";
            }
            else {
                cout << "Could not find book with id " << id << ".\n";
            }
        }
        else {
            cout << "Unknown option.\n";
        }
    }

    return 0;
}
