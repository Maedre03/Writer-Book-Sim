#include <iostream>
#include <string>
using namespace std;

class Book{
    private:
        string title;
        string isbn;
        double price;
        int stock;
    public:
        //Constructors
        Book()
        {
            this->title="";
            this->isbn="";
            this->price=0.0;
            this->stock=0;
        }
        Book(const  string& t, const  string& i, double p, int s = 0)
        {
            title=t;
            isbn=i;
            price=p;
            stock=s;
        }
        //Getters
        string getTitle() const
        {
            return title;
        }
        string getIsbn() const
        {
            return isbn;
        }
        double getPrice() const
        {
            return price;
        }
        int getStock() const
        {
            return stock;
        }
        //Setter
        void setPrice(double p)
        {
            price=p;
        }
        //Functions
        void addStock(int n)
        {
            if(n<0)
                n=0;
            stock+=n;
        }
        void removeStock(int n)
        {
            if (n >= 0) {
                stock -= n;
                if (stock < 0) stock = 0;
            }
        }
        //Operator Overloading
        friend ostream& operator<<(ostream& COUT,Book& obj)
        {
            COUT << "Title: " << obj.title << endl;
            COUT << "Isbn:" << obj.isbn << endl;
            COUT << "Price: " << obj.price << endl;  
            COUT << "Stock: " << obj.stock << endl;
            return COUT;
        }
        friend istream& operator>>(istream& CİN,Book& obj)
        {
            getline(CİN,obj.title);
            getline(CİN,obj.isbn);
            CİN >> obj.price >> obj.stock;
            return CİN;
        }
        friend bool operator==(Book& obj1,Book& obj2)
        {
            return obj1.isbn == obj2.isbn;
        }
        Book& operator+=(int n)
        {
            addStock(n);
            return *this;
        }
        Book& operator-=(int n)
        {
            removeStock(n);
            return *this;
        }

};

class Writer{
    private:
        string name;
        Book* catalog;
        int size;
        int capacity;
        static double totalRevenue;
    public:
        //Constructors
        Writer(const  string& name)
        {
            this->name=name;
            size=0;
            capacity=2;
            catalog =new Book[capacity];
        }
        Writer(const  string& name, int initialCapacity) // allocate catalogdynamically
        {
            this->name=name;
            capacity=initialCapacity;
            size=0;
            catalog = new Book[capacity];
        }
        ~Writer()// destroying the book array;
        {
            delete[] catalog;
        } 
        Writer(const Writer& other) // deep copyconstructor
        {
            name=other.name;
            size=other.size;
            capacity=other.capacity;
            catalog = new Book[capacity];
            for(int i=0;i<size;i++)
            {
                catalog[i] = other.catalog[i];
            }
        }
        Writer& operator=(const Writer& other)// assignment operator overload for deep copy
        {
            delete[] catalog;
            name=other.name;
            size=other.size;
            capacity=other.capacity;
            catalog = new Book[capacity];
            for(int i=0;i<size;i++)
            {
                catalog[i]=other.catalog[i];
            }
            return *this;
        }
        //Member Functions
        void ensureCapacity(int minCapacity) // member function that first checks the size of the dynamically created array, if the capacity is not enough, it doubles the size.
        {
            if(minCapacity <= capacity)
                return;
            int newCap = capacity * 2;
            Book* newArr = new Book[newCap];
            for(int i=0;i<size;i++)
            {
                newArr[i] = catalog[i];
            }
            delete[] catalog;
            catalog = newArr;
            capacity=newCap;
        }
        int indexOfIsbn(const  string& isbn) const // member function that returns the index of ISBN of the book.
        {
            for(int i=0;i<size;i++)
            {
                if(catalog[i].getIsbn()==isbn)
                {
                    return i;
                }
            }
            return -1;
        }
        void  removeAt(int  idx)  // member  function  that  removes  a  Book  object  at  the  specified indexidx, by shifting all objects at the right of that index to left by one.
        {
            if(idx < 0 || idx>=size) return;
            for(int i=idx;idx<size-1;i++)
            {
                catalog[i] = catalog[i+1];
            }
            size--;
        }
        //Getters
        int getSize() const// member function that gets the current number of Writer’s books
        {
            return size;
        }
        const  string& getName() const
        {
            return name;
        }

        Book* findByIsbn(const  string& isbn)// member function to find and return a Book object by its ISBN.
        {
            int idx = indexOfIsbn(isbn);
            if (idx == -1) return nullptr;
            return &catalog[idx];
        }
        int sell(const  string& isbn, int qty) // member function that updates the stock of a Writer and totalRevenue of the class
        {
            int idx = indexOfIsbn(isbn);
            if (idx == -1 || qty <= 0) return 0;

            Book& b = catalog[idx];
            int sellQty = (qty <= b.getStock()) ? qty : b.getStock();
            b -= sellQty;
            totalRevenue += sellQty * b.getPrice();
            return sellQty;
        }
        void purgeEmpty() // member function that removes the books which have 0 stocks from the catalog.
        {
            int i = 0;
            while (i < size) {
                if (catalog[i].getStock() == 0)
                    removeAt(i);
                else
                    i++;
            }
        }
        static double getTotalRevenue()// function to get the value of totalRevenue static variable
        {
            return totalRevenue;
        }
        //operator Overloading
        friend ostream& operator<<(ostream& os,Writer& w)
        {
            os << "Writers: " << w.name << " | Books: " << w.size << endl;
            for(int i=0;i<w.size;i++)
            {
                os << "  [" << i << "] " << w.catalog[i] << endl;
            }
            return os;
        }
        Writer& operator+=(const Book& b)
        {
            int idx = indexOfIsbn(b.getIsbn());
            if(idx != -1)
            {
                catalog[idx] +=b.getStock();
                catalog[idx].setPrice(b.getPrice());
            }
            else{
                ensureCapacity(size + 1);
                catalog[size++] = b;
            }
            return *this;
        }
        Writer& operator-=(const string& isbn)
        {
            int idx= indexOfIsbn(isbn);
            if(idx !=-1)
            {
                removeAt(idx);
            }
            return *this;
        }
        Book& operator[](int index)
        {
            if(index < 0 || index >=size)
                throw out_of_range("Out of range");
            return catalog[index];
        }
        friend Writer operator+(const Writer& a,const Writer& b)
        {
            Writer merged(a.name + "+" + b.name, a.size + b.size + 2);

            for (int i = 0; i < a.size; i++)
                merged += a.catalog[i];
            for (int i = 0; i < b.size; i++)
                merged += b.catalog[i];

            return merged;
        }
        bool operator<(const Writer& other) const
        {
            return size < other.size;
        }

};  

double Writer::totalRevenue = 0;


int main()
{
    int option;
    Writer* writers[50];
    int writerCount=0;
    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1. Create writer\n";
        cout << "2. Add/update book\n";
        cout << "3. Sell book\n";
        cout << "4. Remove out-of-stock books\n";
        cout << "5. Display writer info\n";
        cout << "6. Merge two writers\n";
        cout << "7. Show statistics\n";
        cout << "8. Exit\n";
        cout << "Choose: ";
        cin >> option;
        cin.ignore();

        if(option==1)
        {
            string name;
            cout <<"Writer name: ";
            getline(cin,name);

            int cap;
            cout << "İnitial Capacity: ";
            cin >>cap;
            cin.ignore();

            writers[writerCount++] = new Writer(name,cap);
        }
        else if (option == 2) 
        {
            string name;
            cout << "Writer name: ";
            getline(cin, name);

            int idx = -1;
            for (int i = 0; i < writerCount; i++)
                if (writers[i]->getName() == name)
                    idx = i;

            if (idx == -1) {
                cout << "Writer not found\n";
                continue;
            }

            string title, isbn;
            double price;
            int stock;

            cout << "Book title: ";
            getline(cin, title);
            cout << "ISBN: ";
            getline(cin, isbn);
            cout << "Price: ";
            cin >> price;
            cout << "Stock: ";
            cin >> stock;
            cin.ignore();

            Book b(title, isbn, price, stock);
            *writers[idx] += b;
        }

        else if (option == 3) {
            string name, isbn;
            cout << "Writer name: ";
            getline(cin, name);

            int idx = -1;
            for (int i = 0; i < writerCount; i++)
                if (writers[i]->getName() == name)
                    idx = i;

            if (idx == -1) { cout << "Writer not found\n"; continue; }

            cout << "ISBN: ";
            getline(cin, isbn);

            int qty;
            cout << "Quantity: ";
            cin >> qty;
            cin.ignore();

            int sold = writers[idx]->sell(isbn, qty);
            cout << "Sold: " << sold << "\n";
        }

        else if (option == 4) {
            string name;
            cout << "Writer name: ";
            getline(cin, name);

            int idx = -1;
            for (int i = 0; i < writerCount; i++)
                if (writers[i]->getName() == name)
                    idx = i;

            if (idx == -1) { cout << "Writer not found\n"; continue; }

            writers[idx]->purgeEmpty();
        }

        else if (option == 5) {
            string name;
            cout << "Writer name: ";
            getline(cin, name);

            int idx = -1;
            for (int i = 0; i < writerCount; i++)
                if (writers[i]->getName() == name)
                    idx = i;

            if (idx == -1) { cout << "Writer not found\n"; continue; }

            cout << *writers[idx];
        }

        else if (option == 6) {
            string n1, n2;
            cout << "First writer: ";
            getline(cin, n1);
            cout << "Second writer: ";
            getline(cin, n2);

            int i1 = -1, i2 = -1;
            for (int i = 0; i < writerCount; i++) {
                if (writers[i]->getName() == n1) i1 = i;
                if (writers[i]->getName() == n2) i2 = i;
            }

            if (i1 == -1 || i2 == -1) {
                cout << "Writer not found\n";
                continue;
            }

            Writer merged = *writers[i1] + *writers[i2];
            writers[writerCount++] = new Writer(merged);
            cout << "Merged writer:\n" << merged;
        }

        else if (option == 7) {
            cout << "Total revenue: " << Writer::getTotalRevenue() << "\n";

            // writer with most books
            if (writerCount > 0) {
                int best = 0;
                for (int i = 1; i < writerCount; i++)
                    if (writers[i]->getSize() > writers[best]->getSize())
                        best = i;

                cout << "Writer with most books: " << writers[best]->getName() << "\n";
            }

            // highest priced book
            double maxPrice = -1;
            string bestWriter, bestISBN;
            for (int i = 0; i < writerCount; i++) {
                for (int j = 0; j < writers[i]->getSize(); j++) {
                    Book& b = (*writers[i])[j];
                    if (b.getPrice() > maxPrice) {
                        maxPrice = b.getPrice();
                        bestWriter = writers[i]->getName();
                        bestISBN = b.getIsbn();
                    }
                }
            }

            if (maxPrice >= 0)
                cout << "Highest priced book is ISBN " << bestISBN << " by " << bestWriter
                     << " (Price: " << maxPrice << ")\n";
        }

        else if (option == 8) {
            cout << "Exiting...\n";
            break;
        }
    }

    return 0;
}