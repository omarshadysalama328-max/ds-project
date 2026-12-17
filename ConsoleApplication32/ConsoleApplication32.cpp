// Member 1: Product Management
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

class Product {
public:
    int id, stock;
    float price;
    char name[50], color[50], size[50];
    Product* next;
};

Product* head = NULL;
int nextId = 4301;

char toLowerSimple(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

bool sameTextIgnoreCase(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (toLowerSimple(a[i]) != toLowerSimple(b[i])) {
            return false;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void readText(const char message[], char text[]) {
    cout << message;
    cin >> ws;                 
    cin.getline(text, 50);      
    if (!cin) {                 
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

float readNumber(const char message[]) {
    float number;
    cout << message;
    while (!(cin >> number) || number < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input, try again: ";
    }
    return number;
}

void show(Product* p) {
    cout << p->id << " | " << p->name << " | " << p->color << " | " << p->size
        << " | Price: " << p->price << " | Stock: " << p->stock << endl;
}

void addToEnd(Product* p) {
    p->next = NULL;
    if (head == NULL) {
        head = p;
        return;
    }
    Product* last = head;
    while (last->next != NULL) last = last->next;
    last->next = p;
}

void readDetails(Product* p) {
    readText("Name: ", p->name);
    readText("Color: ", p->color);
    readText("Package size: ", p->size);
    p->price = readNumber("Price: ");
    p->stock = (int)readNumber("Stock: ");
}

void addProduct() {
    Product* p = new Product;
    readDetails(p);
    p->id = nextId++;
    addToEnd(p);
    cout << "Added with ID " << p->id << endl;
}

void displayProducts(bool onlyAvailable) {
    bool any = false;
    for (Product* p = head; p != NULL; p = p->next) {
        if (!onlyAvailable || p->stock > 0) {
            show(p);
            any = true;
        }
    }
    if (!any) cout << "No products to display\n";
}

Product* search(int id) {
    for (Product* p = head; p != NULL; p = p->next)
        if (p->id == id) return p;
    return NULL;
}

void searchByColor(const char targetColor[]) {
    bool found = false;
    for (Product* p = head; p != NULL; p = p->next) {
        if (sameTextIgnoreCase(p->color, targetColor)) {
            show(p);
            cout << "   Available package sizes: " << p->size << endl;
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
    while (p != NULL && p->id != id) {
        previous = p;
        p = p->next;
    }
    if (p == NULL) {
        cout << "Not found\n";
        return;
    }
    if (previous == NULL) head = p->next;
    else previous->next = p->next;
    delete p;
    cout << "Deleted\n";
}

void lowStock(int limit) {
    bool any = false;
    for (Product* p = head; p != NULL; p = p->next) {
        if (p->stock < limit) {
            show(p);
            any = true;
        }
    }
    if (!any) cout << "No products below stock " << limit << endl;
}

void addItem(int id, const char n[], const char col[], const char sz[], float pr, int st) {
    Product* p = new Product;
    p->id = id;
    strcpy(p->name, n);
    strcpy(p->color, col);
    strcpy(p->size, sz);
    p->price = pr;
    p->stock = st;
    addToEnd(p);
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

void saveProducts(const char filename[]) {
    ofstream out(filename);
    if (!out) return;
    out << nextId << endl;
    for (Product* p = head; p != NULL; p = p->next) {
        out << p->id << "|" << p->name << "|" << p->color << "|"
            << p->size << "|" << p->price << "|" << p->stock << endl;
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
            Product* p = new Product;
            p->id = 0;
            for (int i = 0; parts[0][i] >= '0' && parts[0][i] <= '9'; i++)
                p->id = p->id * 10 + (parts[0][i] - '0');

            strcpy(p->name, parts[1]);
            strcpy(p->color, parts[2]);
            strcpy(p->size, parts[3]);

            p->price = 0;
            int i = 0;
            while (parts[4][i] >= '0' && parts[4][i] <= '9') {
                p->price = p->price * 10 + (parts[4][i] - '0');
                i++;
            }
            if (parts[4][i] == '.') {
                i++;
                float place = 0.1f;
                while (parts[4][i] >= '0' && parts[4][i] <= '9') {
                    p->price += (parts[4][i] - '0') * place;
                    place *= 0.1f;
                    i++;
                }
            }

            p->stock = 0;
            for (int j = 0; parts[5][j] >= '0' && parts[5][j] <= '9'; j++)
                p->stock = p->stock * 10 + (parts[5][j] - '0');

            addToEnd(p);
        }
    }
    nextId = savedNextId;
    in.close();
}
int main() {
    const char fileName[] = "products.txt";
    loadProducts(fileName);
    if (head == NULL) {
        seedInitialProducts();
        saveProducts(fileName);
    }

    while (true) {
        cout << "\n1.Add\n2.Show all\n3.Show available\n4.Search ID\n"
            "5.Search color\n6.Modify\n7.Delete\n8.Low stock\n0.Exit\n";
        int choice = (int)readNumber("Choice: ");

        if (choice == 0) {
            saveProducts(fileName);
            break;
        }
        if (choice == 1) {
            addProduct();
            saveProducts(fileName);
        }
        if (choice == 2) displayProducts(false);
        if (choice == 3) displayProducts(true);
        if (choice == 4) {
            Product* p = search((int)readNumber("ID: "));
            if (p != NULL) show(p);
            else cout << "Not found\n";
        }
        if (choice == 5) {
            char col[50];
            readText("Color: ", col);
            searchByColor(col);
        }
        if (choice == 6) {
            modifyProduct((int)readNumber("ID: "));
            saveProducts(fileName);
        }
        if (choice == 7) {
            deleteProduct((int)readNumber("ID: "));
            saveProducts(fileName);
        }
        if (choice == 8) lowStock((int)readNumber("Show stock below: "));
    }
    return 0;
}
