#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <iomanip>
using namespace std;

const int MAX = 100;

// ================= BOOK =================
class Book {
public:
    string isbn, title, author;
    double price;
    int stock, sold;

    //Default book.
    Book() {}

    Book(string i, string t, string a, double p, int s) {
        isbn = i;
        title = t;
        author = a;
        price = p;
        stock = s;
        sold = 0;
    }


    void display() {
        cout << left
             << setw(12) << isbn
             << setw(25) << title
             << setw(30) << author              //Show as a Table
             << setw(8) << price
             << setw(6) << stock
             << setw(6) << sold << endl;
    }
};   


//================== CUSTOMER =================
class Customer {
public:
    string id;
    string name, NIC, phone, address;

    int purchaseCount;  

    //default customer
    Customer() {
        id = "";
        name = "";
        NIC = "";
        phone = "";
        address = "";
        purchaseCount = 0;
    }

    Customer(string n , string i, string nic="", string ph="", string addr="") {
        name = n;
        id = i;
        NIC = nic;
        phone = ph;
        address = addr;
        purchaseCount = 0;
    }

    //Customer detail fn.
    void display() {
        cout << left
             << setw(10) << id
             << setw(30) << name
             << setw(15) << NIC
             << setw(12) << phone
             << setw(40) << address
             << setw(5) << purchaseCount << endl;
    }
};

    void header() {
        cout << left
            << setw(12) << "ISBN"
            << setw(25) << "Title"
            << setw(30) << "Author"             //Show as a table  
            << setw(8) << "Price"
            << setw(6) << "Qty"
            << setw(6) << "Sold" << endl;

        cout << string(85, '-') << endl;
    }

    void customerHeader() {
        cout << left
             << setw(10) << "ID"
             << setw(30) << "Name"
             << setw(15) << "NIC"
             << setw(12) << "Phone"
             << setw(40) << "Address"
             << setw(5) << "NO. of Visits" << endl;

        cout << string(120, '-') << endl;
    }

// ================= LINKED LIST for Books =================
class Node {
public:
    Book* book;
    Node* next;

    //default node.
    Node() {
        book = NULL;
        next = NULL;
    }

    Node(Book* b) {
        book = b;
        next = NULL;
    }
};

class BookList {
public:
    Node* head;      
    Node* tail;     
    int size;
    

    BookList() {
        head = NULL;
        tail = NULL;
        size = 0;
    }

    //inserting book.
    void insert(Book* b) {
        Node* temp = new Node(b);       

        if (head==NULL) {     
            head = temp;
            tail = temp;
        } else {
            tail->next = temp;
            tail = temp;
        }

        size++;
    }

    void displayAll() {
        if (head==NULL) {
            cout << "No books\n";
            return;
        }

        header();
        Node* curr = head;
        while (curr != NULL) {
            curr->book->display(); //displaying the book part of curr node.
            curr = curr->next;
        }
    }
};

// ================= LINKED LIST for Customers =================

class CustomerNode {
public:
    Customer* customer;
    CustomerNode* next;

    CustomerNode() {
        customer = NULL;
        next = NULL;
    }

    CustomerNode(Customer* c) {
        customer = c;
        next = NULL;
    }
};

class CustomerList {
public:
    CustomerNode* head;      
    CustomerNode* tail;     
    int size;
    

    CustomerList() {
        head = NULL;
        tail = NULL;
        size = 0;
    }

    void insert(Customer* c) {
        CustomerNode* temp = new CustomerNode(c);       

        if (head==NULL) {     
            head = temp;
            tail = temp;
        } else {
            tail->next = temp;
            tail = temp;
        }

        size++;
    }

    void displayAllC() {
        if (head==NULL) {
            cout << "No customers\n";
            return;
        }

        customerHeader();
        CustomerNode* curr = head;
        while (curr != NULL) {
            curr->customer->display();
            curr = curr->next;
        }
    }
};

// ================= BST =================
class BSTNode {
public:
    Book* book;
    BSTNode* left;
    BSTNode* right;
    BSTNode* parent;

    BSTNode(Book* b) {
        book = b;
        left = NULL;
        right = NULL;
        parent = NULL;
    }
};

class NameBST {
public:
    BSTNode* root;

    NameBST() { 
        root = NULL; }

    
    void insert(Book* b) {
        BSTNode* temp = new BSTNode(b);
        BSTNode* current = root;
        BSTNode* prev = NULL;

        while(current != NULL){
            prev = current;
            if(b->title > current->book->title){
                current = current -> right;
            }
            else if(b->title < current->book->title){
                current = current -> left;
            }
            else if(b->title == current->book->title){
                cout<<"Duplicate not allowed"<<endl;
                return;
            }
        }

        if(prev == NULL){
            root = temp;
        }
        else if(b->title > prev->book->title){
            prev->right = temp;
            temp -> parent = prev;
        }
        else if(b->title < prev->book->title){
            prev->left = temp;
            temp->parent = prev;
        }

    }

        Book* search(string title) {
        if(root == NULL){
            cout<<"Stock empty"<<endl;
        }
        else{
            BSTNode* current = root;
            while (current != NULL){
                if(title == current->book->title){
                    return current->book;
                }
                else if(title < current->book->title){
                    current = current->left;
                }
                else if(title > current->book->title){
                    current = current-> right;
                }
            }
        }
        return NULL;
    }


    //Inorder traversal.
    void searchRecAuthor(BSTNode* r, string author, bool& found) {

        if (r == NULL)
            return;

        searchRecAuthor(r->left, author, found);

        if (r->book->author == author) {

            r->book->display();
            found = true;
        }

        searchRecAuthor(r->right, author, found);
    }

    bool searchAuthor(string author) {

        bool found = false;

        header();

        searchRecAuthor(root, author, found);

        return found;
    }
};

// ================= STACK =================
struct Sale {
    Book* book;
    int qty;
};

class SaleStack {
public:
    stack<Sale> s;

    void push(Book* b, int q) {
        Sale x;
        x.book = b;
        x.qty = q;
        s.push(x);
    }

    void undo() {                 // Undo Function is Sell undo only
        if (s.empty()) {
            cout << "Nothing to undo\n";
            return;
        }

        Sale x = s.top();
        s.pop();

        x.book->stock += x.qty;
        x.book->sold -= x.qty;

        cout << "Undo: " << x.book->title << endl;
    }
};



// ================= MAIN SYSTEM =================
class Shop {
public:
    BookList list;
    CustomerList clist;
    NameBST nameBST;
    SaleStack ss;

    Book* arr[MAX];
    int n;

    //shop's default constructor
    Shop() { 
        n = 0;
        loadDummyData();
    }

// Dummy Data ==============================================================================================

    void addBookToSystem(Book* b) {
        list.insert(b);
        nameBST.insert(b); 
        arr[n++] = b;
    }

    void loadDummyData() {
        addBookToSystem(new Book("B001", "Harry Potter", "J.K.Rowling", 2500, 20));
        addBookToSystem(new Book("B002", "Sherlock Holmes", "Arthur Conan Doyle", 750, 15));
        addBookToSystem(new Book("B003", "The Alchemist", "Paulo Coelho", 1000, 12));
        addBookToSystem(new Book("B004", "Rich Dad Poor Dad", "Robert Kiyosaki", 3000, 10));
        addBookToSystem(new Book("B005", "Atomic Habits", "James Clear", 3500, 18));
        addBookToSystem(new Book("B006", "The Fifth Mountain", "Paulo Coelho", 1500, 15));

        clist.insert(new Customer("Malsha Nethnuwan", "C001", "200112345678", "0711111111", "Katugasthota, Kandy"));
        clist.insert(new Customer("Chethiya Kaushal", "C002", "199923456789", "0722222222", "Balangoda, Ratnapura"));
        clist.insert(new Customer("Nimmitha Idirimana", "C003", "200045678912", "0773333333", "Hapugala, Galle"));
    }
//========================================================================================================

        void addBook() {
            string t, a;
            double p;
            int s;

            // AUTO ID GENERATION
            string id = "B";

            if (n + 1 < 10)
                id += "00" + to_string(n + 1);
            else if (n + 1 < 100)
                id += "0" + to_string(n + 1);
            else
                id += to_string(n + 1);

            //Getting details of books.
            cin.ignore();

            cout << "Title: ";
            getline(cin, t);

            cout << "Author: ";
            getline(cin, a);

            cout << "Price: ";
            cin >> p;

            cout << "Stock: ";
            cin >> s;

            //Creating new book.
            Book* b = new Book(id, t, a, p, s);

            list.insert(b);
            nameBST.insert(b);

            arr[n++] = b;

            cout << "\nBook ID: " << id << endl;
            cout << "\n                [    Added Successfully    ]\n";
        }
        void addCustomer() {
            string name, NIC, phone, address;

            string id = "C";

            if (clist.size + 1 < 10)
                id += "00" + to_string(clist.size + 1);
            else if (clist.size + 1 < 100)
                id += "0" + to_string(clist.size + 1);
            else
                id += to_string(clist.size + 1);

            cin.ignore();

            //Getting data of customer.
            cout << "Name: ";
            getline(cin, name);

            cout << "NIC: ";
            getline(cin, NIC);

            cout << "Phone: ";
            getline(cin, phone);

            cout << "Address: ";
            getline(cin, address);

            Customer* c = new Customer(name, id, NIC, phone, address);

            clist.insert(c);

            cout << "\nCustomer ID: " << id << endl;
            cout << "\n                [    Added Successfully    ]\n";
        }

        void sell() {

            string title;
            int q;
            bool more = true;

            // BILL VARIABLES
            string billTitle[50];
            int billQty[50];
            double billPrice[50];
            double billAmount[50];

            int count = 0;

            while (more) {

                cin.ignore();

                cout << "Title: ";
                getline(cin, title);

                Book* b = nameBST.search(title);

                if (!b) {
                    cout << "Not found\n";
                }

                else{
                    cout << "Qty: ";
                    cin >> q;
                    if (q > b->stock) {
                        cout << "Low stock\n";
                        return;
                    }

                    // UPDATE STOCK
                    b->stock -= q;
                    b->sold += q;

                    // PUSH TO STACK
                    ss.push(b, q);

                    // STORE BILL DETAILS
                    billTitle[count] = b->title;
                    billQty[count] = q;
                    billPrice[count] = b->price;
                    billAmount[count] = q * b->price;

                    count++;
            }

                cout << "More books to sell? (y/n): ";
                char choice;
                cin >> choice;

                if (choice == 'y' || choice == 'Y') {
                    more = true;
                }
                else {
                    more = false;
                }
            }


            cout << "Do you have member card? (y/n): ";
            char memberChoice;
            cin >> memberChoice;
            bool found = false;

            if (memberChoice == 'y' || memberChoice == 'Y') {
                string customerId;
                cout << "Enter Customer ID: ";
                cin >> customerId;

                CustomerNode* temp = clist.head;
                

                while (temp) {
                    if (temp->customer->id == customerId) {
                        temp->customer->purchaseCount++;
                        found = true;
                        break;
                    }
                    temp = temp->next;
                }

                if (!found) {
                    cout << "Customer not found\n";
                }
            }

            // ===== PRINT BILL =====

            double subtotal = 0;

            cout << "\n======= BILL =======\n";

            cout << left
                << setw(20) << "Book"
                << setw(10) << "Qty"
                << setw(10) << "Price"
                << setw(10) << "Amount" << endl;

            cout << "---------------------------------------------\n";

            for (int i = 0; i < count; i++) {

                cout << left
                    << setw(20) << billTitle[i]
                    << setw(10) << billQty[i]
                    << setw(10) << billPrice[i]
                    << setw(10) << billAmount[i] << endl;

                subtotal += billAmount[i];
            }
            double discount = 0;
            if (found) {
                discount = subtotal * 0.1;
            }
            double tax = subtotal * 0.05;
            double total = subtotal + tax - discount;

            cout << "---------------------------------------------\n";

            cout << "Subtotal: " << subtotal << endl;
            cout << "Tax (5%): " << tax << endl;
            cout << "Member Discount (10%): " << discount << endl;
            cout << "Total: " << total << endl;

            cout << "====================\n";
        }

        void updatePrice(){
            string title;
            double newPrice;

            cin.ignore();
            cout << "Enter Book title: ";
            getline(cin, title);
            
            Book* b = nameBST.search(title);
            if (!b) {
                cout << "Book not found\n";
                return;
            }

            cout << "Current Price: " << b->price << endl;
            cout << "Enter new price: ";
            cin >> newPrice;
            b->price = newPrice;
            
            cout << "Price updated successfully!\n";
        }

    void searchName() {
        string t;
        cin.ignore();
        cout << "Title: ";
        getline(cin, t);

        Book* b = nameBST.search(t);

        if (!b) cout << "Book is out of stock\n";
        else {
            header();
            b->display();
        }
    }
    
    void searchbyAuthor() {

        string a;

        cin.ignore();

        cout << "Author: ";
        getline(cin, a);

        bool found = nameBST.searchAuthor(a);

        if (!found) {
            cout << "Not found\n";
        }
    }

    void topSelling() {
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (arr[j]->sold < arr[j + 1]->sold) {
                    Book* temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }

        cout << "\nTop Selling:\n";
        for (int i = 0; i < n; i++) {
            if (arr[i]->sold > 0)
                cout << "   "<<arr[i]->title << " ----> " << arr[i]->sold << endl;
        }
    }

    void bookcount(){
        cout<<"Number of books in the inventory: "<<list.size<<endl;
    }
};

// ================= MAIN =================
int main() {
    Shop s;
    int ch;

    do {
        system("cls");   // Clear screen (Windows)

        cout << "=============================================================\n";
        cout << "                      BOOK SHOP SYSTEM \n";
        cout << "=============================================================\n";
        cout << "   1  Add New Book\n";
        cout << "   2  Sell a Book\n";
        cout << "   3  Undo Last Sale\n";
        cout << "   4  Search Book by Title\n";
        cout << "   5  Search Book by Author\n";
        cout << "   6  Display All Books\n";
        cout << "   7  Display Book Count in inventory\n";
        cout << "   8  Show Top Selling Books\n";
        cout << "   9  Update Book Price\n";
        cout << "   10 Register Customer\n";
        cout << "   11 Display Customers\n";
        cout << "   0  Exit Program\n";
        cout << "-------------------------------------------------------------\n";
        cout << "Enter your choice: ";

        cin >> ch;

        switch (ch) {
            case 1: s.addBook(); break;
            case 2: s.sell(); break;
            case 3: s.ss.undo(); break;
            case 4: s.searchName(); break;
            case 5: s.searchbyAuthor(); break;
            case 6: s.list.displayAll(); break;
            case 7: s.bookcount(); break;
            case 8: s.topSelling();break;
            case 9: s.updatePrice(); break;
            case 10:s.addCustomer();  break;
            case 11:s.clist.displayAllC(); break;
            case 0: cout << "\nExiting...\n"; break;

            default:
                cout << "\n Invalid choice! Try again.\n";
                break;
        }

        if (ch != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }

    } while (ch != 0);
}
