#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

class Book {

protected:
    string Name;
    int ID;
    int floor;
    int Year;

public:
    Book(string n, int i, int f, int y) {

        Name = n;
        ID = i;
        floor = f;
        Year = y;
    }

    void print() const {
        cout << "Name: " << Name << endl;
        cout << "ID: " << ID << endl;
        cout << "Floor: " << floor << endl;
        cout << "Year: " << Year << endl;
    }

    string getName() const {
        return Name;
    }
};
class addBook : public Book {
public:
    addBook(string n, int i, int f, int y): Book(n, i, f, y) {
    }

    bool isInList(string bookFind) {

        ifstream ListFile("BookList2.txt");

        string line;

        if (!ListFile.is_open()) {
            return false;
        }
        while (getline(ListFile, line)) {
            if (line.find("Name: " + bookFind)!= string::npos) {
                ListFile.close();
                return true;
            }
        }
        ListFile.close();
        return false;
    }
    void addBookToList() {
        ofstream Booklist("BookList2.txt",ios::app);
        if (!Booklist.is_open()) {
            cout << "Error opening file!"<< endl;
            return;
        }
        Booklist << "Name: " << Name << endl;
        Booklist << "ID: " << ID << endl;
        Booklist << "Floor: " << floor << endl;
        Booklist << "Year: " << Year << endl;
        Booklist << endl;
        Booklist.close();
    }
};

class Member {
protected:
    string Name;
    int ID;
public:
    Member(string n, int i) {

        Name = n;
        ID = i;
    }

    string getName() const {
        return Name;
    }

    int getID() const {
        return ID;
    }
};

class Book_distribution {
private:
    Member* borrower;
    Book* loanedBook;
public:
    Book_distribution(Member* m,Book* b) 
    {
        borrower = m;
        loanedBook = b;
    }

    void distributeBook() {
        if (loanedBook != nullptr &&
            borrower != nullptr) {
            cout<<"\nBook '"<< loanedBook->getName()<< "' is being given to "<< borrower->getName()<< endl;
        }
    }

    void saveToDistributionList() {

        ofstream ListFile("DistributionList.txt",ios::app);

        if (ListFile.is_open()) {
            ListFile<< "Book: "<< loanedBook->getName()<< endl;
            ListFile<< "Borrower: "<< borrower->getName()<< endl;
            ListFile<< "-----------------------------"<< endl;
            ListFile.close();
        }
    }
};

class Library {
protected:
    string LibName;
    string Address;
    vector<vector<string>> Books;
public:
    Library(string n, string a) {

        LibName = n;
        Address = a;
    }

    void syncWithFile() {

        Books.clear();

        ifstream readFile("BookList2.txt");
        if (!readFile.is_open()) {
            cout << "Error: File not found."<< endl;
            return;
        }

        string line;
        vector<string> oneBook;

        while (getline(readFile, line)) {

            if (line.empty()) {

                if (!oneBook.empty()) {

                    Books.push_back(oneBook);
                    oneBook.clear();
                }

                continue;
            }

            oneBook.push_back(line);
        }

        if (!oneBook.empty()) {
            Books.push_back(oneBook);
        }

        readFile.close();
    }

    void printBooks() const {

        if (Books.empty()) {

            cout << "No books found."<< endl;

            return;
        }

        cout<< "\n--- BOOK LIST ---\n" << endl;
        for (const auto& book : Books) {
            for (const auto& info : book) {
                cout << info << endl;
            }

            cout << "----------------------"<< endl;
        }
    }

    void print_LibraryInfo() const {

        cout<< "\nLibrary Name: "<< LibName << endl;

        cout<< "Address: "<< Address << endl;
    }
};

int main() {

    Library* currentLibrary = nullptr;

    vector<Member*> members;

    while (true) {

        int choice;

        cout<< "\n--- Welcome to the Library Management System! ---"<< endl;
        cout<<"1. Add a book to file"<< endl;
        cout<<"2. Show all books (from file)"<<endl;
        cout<<"3. Create/Setup library"<<endl;
        cout<<"4. Register member"<<endl;
        cout<<"5. Show library info"<<endl;
        cout<<"6. Book distribution"<<endl;
        cout<< "7. Print distribution list"<<endl;
        cout<<"8. Print book info"<<endl;
        cout<<"9. Exit"<<endl;

        cout<<"Choice: ";
        cin>>choice;
        switch (choice) {

        case 1: {
            string name;
            int id;
            int floor;
            int year;
            cin.ignore(numeric_limits<streamsize>::max(),'\n');

            cout << "Enter book name: ";
            getline(cin, name);
            cout << "Enter book ID: ";
            cin>> id;
            cout<< "Enter book floor: ";
            cin>> floor;
            cout<< "Enter book year: ";
            cin>> year;
            addBook newBook(name,id,floor,year);

            if (newBook.isInList(name)) {

                cout<< "This book is already in the list."<< endl;
            }
            else {
                newBook.addBookToList();
                cout<<"Book added successfully!"<< endl;
            }

            break;
        }

        case 2: {
            if (currentLibrary == nullptr) {
                currentLibrary = new Library("Default Library","Unknown Address");
            }
            currentLibrary->syncWithFile();
            currentLibrary->printBooks();
            break;
        }

        case 3: {
            string libName;
            string address;

            cin.ignore(numeric_limits<streamsize>::max(),'\n');

            cout << "Enter library name: ";

            getline(cin, libName);

            cout << "Enter library address: ";

            getline(cin, address);

            if (currentLibrary != nullptr) {
                delete currentLibrary;
            }

            currentLibrary = new Library(libName,address);

            cout<<"Library '"<<libName<<"' created!" << endl;

            break;
        }

        case 4: {

            string memberName;
            int memberID;

            cin.ignore(numeric_limits<streamsize>::max(),'\n');

            cout << "Enter member name: ";

            getline(cin, memberName);

            cout<<"Enter member ID: ";

            cin>>memberID;

            Member* newMember = new Member(memberName,memberID);

            members.push_back(newMember);

            cout<<"Member registered successfully!"<<endl;

            break;
        }

        case 5: {

            if (currentLibrary != nullptr) {

                currentLibrary->print_LibraryInfo();
            }
            else {

                cout<<"No library created yet!"<< endl;
            }

            break;
        }

        case 6: {

            if (currentLibrary == nullptr) {

                cout<<"Error: Setup library first!"<<endl;

                break;
            }
            if (members.empty()) {
                cout<<"Error: No members registered!"<<endl;

                break;
            }
            string bookName;
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout<< "Enter book name for distribution: ";
            getline(cin, bookName);
            addBook checker(bookName,0,0,0);
            if (!checker.isInList(bookName)) {

                cout<<"Error: Book '"<<bookName<<"' not found in file."<< endl;

                break;
            }

            cout<< "\n--- Members List ---\n";

            for (int i = 0; i < members.size(); i++) {

                cout<<i + 1<< ". "<<members[i]->getName()<<" (ID: "<<members[i]->getID()<<")"<< endl;
            }

            int memberChoice;

            cout<<"\nChoose member number: ";

            cin>> memberChoice;

            if (memberChoice < 1 ||
                memberChoice > members.size()) {
                cout<<"Error: Invalid member!"<<endl;

                break;
            }
            Member* selectedMember =
                members[memberChoice - 1];

            Book tempBook(
                bookName,0,0,0
            );
            Book_distribution distribution(
                selectedMember,
                &tempBook
            );
            distribution.distributeBook();
            distribution.saveToDistributionList();
            cout<<"Success!"<<endl;
            break;
        }

        case 7: {
            ifstream distFile("DistributionList.txt");
            if (!distFile.is_open()) {

                cout<<"Error: Distribution list file not found."<<endl;

                break;
            }
            string line;
            cout<< "\n--- Distribution List ---\n"<< endl;

            while (
                getline(distFile, line)
            ) 
            {
                cout<<line<<endl;
            }
            distFile.close();
            break;
        }

        case 8: {
            string bookName;
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout<<"Enter book name to view info: ";
            getline(cin, bookName);

            addBook checker(
                bookName, 0, 0, 0
            );

            if (checker.isInList(bookName)) {
                ifstream ListFile(
                    "BookList2.txt"
                );
                string line;
                bool found = false;
                while (
                    getline(ListFile, line)
                ) {
                    if (line.find(
                        "Name: " + bookName
                    ) != string::npos) {
                        found = true;
                    }
                    if (found) {
                        cout<<line<<endl;
                        if (line.empty()) {
                            break;
                        }
                    }
                }
                ListFile.close();
            }
            else {
                cout<<"Error: Book '"<<bookName<<"' not found in file."<<endl;
            }
            break;
        }
        case 9: {
            cout<<"Exiting. Goodbye!"<<endl;
            delete currentLibrary;
            for (Member* m : members) {
                delete m;
            }
            return 0;
        }
        default:
            cout<<"Invalid choice. Try again."<< endl;
        }
    }

    return 0;
}