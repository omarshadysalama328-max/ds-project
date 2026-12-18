// Member 1: Product Management (Final OOP Version)
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

class Product {
private:
    int id;
    int stock;
    float price;
    char name[50];
    char color[50];
    char size[50];
    Product* next;

public:
    Product() : id(0), stock(0), price(0.0f), next(NULL) {
        name[0] = '\0';
        color[0] = '\0';
        size[0] = '\0';
    }

    Product(int id, const char n[], const char col[], const char sz[], float pr, int st)
        : id(id), stock(st), price(pr), next(NULL) {
        strncpy(name, n, 49);  name[49] = '\0';
        strncpy(color, col, 49); color[49] = '\0';
        strncpy(size, sz, 49);   size[49] = '\0';
    }

    // Getters
    int getId() const { return id; }
    int getStock() const { return stock; }
    float getPrice() const { return price; }
    const char* getName() const { return name; }
    const char* getColor() const { return color; }
    const char* getSize() const { return size; }
    Product* getNext() const { return next; }

    // Setters
    void setId(int newId) { id = newId; }
    void setStock(int newStock) { stock = newStock; }
    void setPrice(float newPrice) { price = newPrice; }
    void setName(const char n[]) { strncpy(name, n, 49); name[49] = '\0'; }
    void setColor(const char c[]) { strncpy(color, c, 49); color[49] = '\0'; }
    void setSize(const char s[]) { strncpy(size, s, 49); size[49] = '\0'; }
    void setNext(Product* n) { next = n; }

    void show() const {
        cout << id << " | " << name << " | " << color << " | " << size
             << " | Price: " << price << " | Stock: " << stock << endl;
    }
};

class ProductManager {
private:
    Product* head;
    int nextId;

    static char toLowerSimple(char c) {
        if (c >= 'A' && c <= 'Z') {
            return c + ('a' - 'A');
        }
        return c;
    }

    static bool sameTextIgnoreCase(const char a[], const char b[]) {
        int i = 0;
        while (a[i] != '\0' && b[i] != '\0') {
            if (toLowerSimple(a[i]) != toLowerSimple(b[i])) {
                return false;
            }
            i++;
        }
        return a[i] == '\0' && b[i] == '\0';
    }

    void addToEnd(Product* p) {
        p->setNext(NULL);
        if (head == NULL) {
            head = p;
            return;
        }
        Product* last = head;
        while (last->getNext() != NULL) {
            last = last->getNext();
        }
        last->setNext(p);
    }

    void addItem(int id, const char n[], const char col[], const char sz[], float pr, int st) {
        Product* p = new Product(id, n, col, sz, pr, st);
        addToEnd(p);
    }

    void readDetails(Product* p) {
        char buf[50];
        readText("Name: ", buf);
        p->setName(buf);
        readText("Color: ", buf);
        p->setColor(buf);
        readText("Package size: ", buf);
        p->setSize(buf);
        p->setPrice(readNumber("Price: "));
        p->setStock((int)readNumber("Stock: "));
    }

public:
    ProductManager() : head(NULL), nextId(4301) {}

    ProductManager(const ProductManager&) = delete;
    ProductManager& operator=(const ProductManager&) = delete;

    ~ProductManager() {
        Product* current = head;
        while (current != NULL) {
            Product* toDelete = current;
            current = current->getNext();
            delete toDelete;
        }
        head = NULL;
    }

    bool isEmpty() const {
        return head == NULL;
    }

    static void readText(const char message[], char text[]) {
        cout << message;
        cin >> ws;
        cin.getline(text, 50);
        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    static float readNumber(const char message[]) {
        float number;
        cout << message;
        while (!(cin >> number) || number < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Wrong input, try again: ";
        }
        return number;
    }

    void addProduct() {
        Product* p = new Product();
        readDetails(p);
        p->setId(nextId++);
        addToEnd(p);
        cout << "Added with ID " << p->getId() << endl;
    }

    void displayProducts(bool onlyAvailable) const {
        bool any = false;
        for (Product* p = head; p != NULL; p = p->getNext()) {
            if (!onlyAvailable || p->getStock() > 0) {
                p->show();
                any = true;
            }
        }
        if (!any) cout << "No products to display\n";
    }

    Product* search(int id) const {
        for (Product* p = head; p != NULL; p = p->getNext()) {
            if (p->getId() == id) return p;
        }
        return NULL;
    }

    bool hasStock(int id, int quantity) const {
        if (quantity <= 0) return false;
        Product* p = search(id);
        return p != NULL && p->getStock() >= quantity;
    }

    bool reduceStock(int id, int quantity) {
        if (!hasStock(id, quantity)) return false;
        Product* p = search(id);
        p->setStock(p->getStock() - quantity);
        return true;
    }

    void searchByColor(const char targetColor[]) const {
        bool found = false;
        for (Product* p = head; p != NULL; p = p->getNext()) {
            if (sameTextIgnoreCase(p->getColor(), targetColor)) {
                p->show();
                cout << "   Available package sizes: " << p->getSize() << endl;
                found = true;
            }
        }
        if (!found) cout << "No products found with color: " << targetColor << endl;
    }

    void modifyProduct(int id) {
        Product* p = search(id);
        if (p == NULL) {
            cout << "Not found\n";
            return;
        }
        readDetails(p);
        cout << "Updated\n";
    }

    void deleteProduct(int id) {
        Product* p = head;
        Product* previous = NULL;
        while (p != NULL && p->getId() != id) {
            previous = p;
            p = p->getNext();
        }
        if (p == NULL) {
            cout << "Not found\n";
            return;
        }
        if (previous == NULL) head = p->getNext();
        else previous->setNext(p->getNext());
        delete p;
        cout << "Deleted\n";
    }

    void lowStock(int limit) const {
        bool any = false;
        for (Product* p = head; p != NULL; p = p->getNext()) {
            if (p->getStock() < limit) {
                p->show();
                any = true;
            }
        }
        if (!any) cout << "No products below stock " << limit << endl;
    }

    void seedInitialProducts() {
        if (head != NULL) return;
        addItem(4301, "White paint", "White", "1L, 4L", 13, 12);
        addItem(4302, "Black paint", "Black", "1L, 4L", 16, 19);
        addItem(4303, "Blue paint", "Blue", "1L, 4L, 18L", 19, 26);
        addItem(4304, "Red paint", "Red", "1L, 4L", 22, 9);
        addItem(4305, "Green paint", "Green", "1L, 4L, 18L", 25, 16);
        addItem(4306, "Primer", "Off-White", "4L, 18L", 28, 23);
        addItem(4307, "Varnish", "Clear", "1L, 4L", 31, 6);
        addItem(4308, "Wood stain", "Walnut", "1L, 4L", 34, 13);
        addItem(4309, "Paint thinner", "Transparent", "1L, 5L", 37, 20);
        addItem(4310, "Brush set", "Multi-Color", "3-Piece Set", 40, 27);
        addItem(4311, "Paint roller", "White/Blue", "9-Inch Roller", 43, 10);
        addItem(4312, "Protective sheet", "Clear/Blue", "4m x 5m Roll", 46, 17);
        nextId = 4313;
    }

    void saveProducts(const char filename[]) const {
        ofstream out(filename);
        if (!out) return;
        out << nextId << endl;
        for (Product* p = head; p != NULL; p = p->getNext()) {
            out << p->getId() << "|" << p->getName() << "|" << p->getColor() << "|"
                << p->getSize() << "|" << p->getPrice() << "|" << p->getStock() << endl;
        }
        out.close();
    }

    void loadProducts(const char filename[]) {
        ifstream in(filename);
        if (!in) return;

        int savedNextId;
        if (!(in >> savedNextId)) {
            in.close();
            return;
        }
        in.ignore(1000, '\n');

        char line[300];
        while (in.getline(line, 300)) {
            if (line[0] == '\0') continue;

            char parts[6][50];
            int field = 0, pos = 0;
            for (int i = 0; line[i] != '\0' && field < 6; i++) {
                if (line[i] == '|') {
                    parts[field][pos] = '\0';
                    field++;
                    pos = 0;
                }
                else if (pos < 49) {
                    parts[field][pos++] = line[i];
                }
            }
            if (field < 6) parts[field][pos] = '\0';

            if (field == 5) {
                int id = 0;
                for (int i = 0; parts[0][i] >= '0' && parts[0][i] <= '9'; i++)
                    id = id * 10 + (parts[0][i] - '0');

                float price = 0;
                int i = 0;
                while (parts[4][i] >= '0' && parts[4][i] <= '9') {
                    price = price * 10 + (parts[4][i] - '0');
                    i++;
                }
                if (parts[4][i] == '.') {
                    i++;
                    float place = 0.1f;
                    while (parts[4][i] >= '0' && parts[4][i] <= '9') {
                        price += (parts[4][i] - '0') * place;
                        place *= 0.1f;
                        i++;
                    }
                }

                int stock = 0;
                for (int j = 0; parts[5][j] >= '0' && parts[5][j] <= '9'; j++)
                    stock = stock * 10 + (parts[5][j] - '0');

                addItem(id, parts[1], parts[2], parts[3], price, stock);
            }
        }
        nextId = savedNextId;
        in.close();
    }
};

int main() {
    const char fileName[] = "products.txt";
    ProductManager manager;

    manager.loadProducts(fileName);
    if (manager.isEmpty()) {
        manager.seedInitialProducts();
        manager.saveProducts(fileName);
    }

    while (true) {
        cout << "\n1.Add\n2.Show all\n3.Show available\n4.Search ID\n"
                "5.Search color\n6.Modify\n7.Delete\n8.Low stock\n0.Exit\n";
        int choice = (int)ProductManager::readNumber("Choice: ");

        if (choice == 0) {
            manager.saveProducts(fileName);
            break;
        }
        if (choice == 1) {
            manager.addProduct();
            manager.saveProducts(fileName);
        }
        if (choice == 2) manager.displayProducts(false);
        if (choice == 3) manager.displayProducts(true);
        if (choice == 4) {
            Product* p = manager.search((int)ProductManager::readNumber("ID: "));
            if (p != NULL) p->show();
            else cout << "Not found\n";
        }
        if (choice == 5) {
            char col[50];
            ProductManager::readText("Color: ", col);
            manager.searchByColor(col);
        }
        if (choice == 6) {
            manager.modifyProduct((int)ProductManager::readNumber("ID: "));
            manager.saveProducts(fileName);
        }
        if (choice == 7) {
            manager.deleteProduct((int)ProductManager::readNumber("ID: "));
            manager.saveProducts(fileName);
        }
        if (choice == 8) manager.lowStock((int)ProductManager::readNumber("Show stock below: "));
    }
    return 0;
}
