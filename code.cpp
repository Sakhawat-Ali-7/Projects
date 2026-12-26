#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

const int MAX_PRODUCTS = 100;
const int LOW_STOCK = 5;

struct Product {
    int id;
    string name;
    double price;
    int quantity;
};

Product products[MAX_PRODUCTS];
int productCount = 0;
int nextID = 1001;
int nextBillNumber = 1;
string currentDate;

string readLine(string prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInt(string prompt, int low, int high) {
    while (true) {
        stringstream ss(readLine(prompt));
        int value;
        char extra;

        if (ss >> value && !(ss >> extra) && value >= low && value <= high)
            return value;

        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
}

double readDouble(string prompt, double low, double high) {
    while (true) {
        stringstream ss(readLine(prompt));
        double value;
        char extra;

        if (ss >> value && !(ss >> extra) && value >= low && value <= high)
            return value;

        cout << "Enter a value from " << low << " to " << high << ".\n";
    }
}

string readName(string prompt) {
    while (true) {
        string name = readLine(prompt);

        if (name.find_first_not_of(" \t") != string::npos &&
            name.length() <= 25 && name.find('|') == string::npos)
            return name;

        cout << "Name must be 1-25 characters and cannot contain |.\n";
    }
}

string trim(string value) {
    size_t first = value.find_first_not_of(" \t");

    if (first == string::npos)
        return "";

    size_t last = value.find_last_not_of(" \t");
    return value.substr(first, last - first + 1);
}

double numberFrom(string value) {
    stringstream ss(value);
    double number = 0;
    ss >> number;
    return number;
}

void line() {
    cout << "============================================================\n";
}

void header() {
    cout << "\n";
    line();
    cout << "          SMART INVENTORY & BILLING MANAGEMENT SYSTEM\n";
    line();
}

void createFileHeadings() {
    ifstream p("products.txt");

    if (!p) {
        ofstream file("products.txt");

        file << "SMART INVENTORY SYSTEM - PRODUCT RECORDS\n";
        file << string(68, '=') << '\n';

        file << left << setw(10) << "ID"
             << setw(28) << "PRODUCT NAME"
             << right << setw(18) << "PRICE (RS)"
             << setw(12) << "QUANTITY" << '\n';

        file << string(68, '-') << '\n';
    }

    p.close();

    ifstream b("bills.txt");

    if (!b) {
        ofstream file("bills.txt");

        file << "SMART INVENTORY SYSTEM - BILL SUMMARY RECORDS\n";
        file << string(82, '=') << '\n';

        file << left << setw(12) << "DATE"
             << right << setw(10) << "BILL NO"
             << setw(15) << "SUBTOTAL"
             << setw(15) << "DISCOUNT"
             << setw(15) << "TAX"
             << setw(15) << "TOTAL" << '\n';

        file << string(82, '-') << '\n';
    }

    b.close();

    ifstream s("sales.txt");

    if (!s) {
        ofstream file("sales.txt");

        file << "SMART INVENTORY SYSTEM - SOLD ITEM RECORDS\n";
        file << string(84, '=') << '\n';

        file << left << setw(12) << "DATE"
             << right << setw(10) << "BILL NO"
             << setw(12) << "PRODUCT ID"
             << left << setw(27) << "PRODUCT NAME"
             << right << setw(8) << "QTY"
             << setw(15) << "AMOUNT" << '\n';

        file << string(84, '-') << '\n';
    }

    s.close();
}

void loadProducts() {
    ifstream file("products.txt");
    string row;

    while (getline(file, row) && productCount < MAX_PRODUCTS) {
        if (row.empty() ||
            row.find("SMART INVENTORY") != string::npos ||
            row.find("====") != string::npos ||
            row.find("----") != string::npos ||
            row.find("PRODUCT NAME") != string::npos)
            continue;

        string id, name, price, quantity;

        if (row.find('|') != string::npos) {
            stringstream ss(row);

            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, price, '|');
            getline(ss, quantity);
        }
        else {
            if (row.length() < 68 ||
                row[0] < '0' || row[0] > '9')
                continue;

            id = trim(row.substr(0, 10));
            name = trim(row.substr(10, 28));
            price = trim(row.substr(38, 18));
            quantity = trim(row.substr(56));
        }

        if (id.empty() || name.empty())
            continue;

        products[productCount].id = (int)numberFrom(id);
        products[productCount].name = trim(name);
        products[productCount].price = numberFrom(price);
        products[productCount].quantity = (int)numberFrom(quantity);

        if (products[productCount].id >= nextID)
            nextID = products[productCount].id + 1;

        productCount++;
    }
}

void loadNextBillNumber() {
    ifstream file("bills.txt");
    string row;

    while (getline(file, row)) {
        if (row.length() < 22 ||
            row[0] < '0' || row[0] > '9')
            continue;

        int bill = (int)numberFrom(trim(row.substr(12, 10)));

        if (bill >= nextBillNumber)
            nextBillNumber = bill + 1;
    }
}

void saveProducts() {
    ofstream file("products.txt");

    file << "SMART INVENTORY SYSTEM - PRODUCT RECORDS\n";
    file << string(68, '=') << '\n';

    file << left << setw(10) << "ID"
         << setw(28) << "PRODUCT NAME"
         << right << setw(18) << "PRICE (RS)"
         << setw(12) << "QUANTITY" << '\n';

    file << string(68, '-') << '\n';
    file << fixed << setprecision(2);

    for (int i = 0; i < productCount; i++) {
        file << left << setw(10) << products[i].id
             << setw(28) << products[i].name
             << right << setw(18) << products[i].price
             << setw(12) << products[i].quantity << '\n';
    }
}

int findProduct(int id) {
    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id)
            return i;
    }

    return -1;
}

void printProductHead() {
    cout << left << setw(10) << "ID"
         << setw(28) << "PRODUCT NAME"
         << right << setw(15) << "PRICE"
         << setw(10) << "QUANTITY" << '\n';

    cout << string(63, '-') << '\n';
}

void printProduct(int i) {
    cout << left << setw(10) << products[i].id
         << setw(28) << products[i].name
         << right << setw(15) << products[i].price
         << setw(10) << products[i].quantity;

    if (products[i].quantity <= LOW_STOCK)
        cout << "  LOW STOCK";

    cout << '\n';
}

void lowStockAlert(int i) {
    if (products[i].quantity <= LOW_STOCK) {
        cout << "LOW STOCK: " << products[i].name
             << " has only " << products[i].quantity
             << " unit(s) left.\n";
    }
}

void viewProducts() {
    if (productCount == 0) {
        cout << "No products available.\n";
        return;
    }

    printProductHead();

    for (int i = 0; i < productCount; i++)
        printProduct(i);
}

void addProduct() {
    if (productCount == MAX_PRODUCTS) {
        cout << "Inventory is full.\n";
        return;
    }

    products[productCount].id = nextID++;

    cout << "Generated Product ID: "
         << products[productCount].id << '\n';

    products[productCount].name = readName("Product name: ");
    products[productCount].price =
        readDouble("Price (Rs): ", 0.01, 10000000);

    products[productCount].quantity =
        readInt("Quantity: ", 0, 100000);

    productCount++;
    saveProducts();

    cout << "Product added successfully.\n";
    lowStockAlert(productCount - 1);
}

void updateProduct() {
    int id = readInt("Enter product ID: ", 1, 999999999);
    int i = findProduct(id);

    if (i == -1) {
        cout << "Product not found.\n";
        return;
    }

    printProductHead();
    printProduct(i);

    cout << "\n1. Update name\n";
    cout << "2. Update price\n";
    cout << "3. Update quantity\n";
    cout << "0. Cancel\n";

    int choice = readInt("Choose: ", 0, 3);

    if (choice == 1)
        products[i].name = readName("New name: ");

    else if (choice == 2)
        products[i].price =
            readDouble("New price: ", 0.01, 10000000);

    else if (choice == 3)
        products[i].quantity =
            readInt("New quantity: ", 0, 100000);

    else
        return;

    saveProducts();

    cout << "Product updated.\n";
    lowStockAlert(i);
}

void deleteProduct() {
    int id = readInt("Enter product ID: ", 1, 999999999);
    int i = findProduct(id);

    if (i == -1) {
        cout << "Product not found.\n";
        return;
    }

    printProductHead();
    printProduct(i);

    string confirm = readLine("Delete this product? (y/n): ");

    if (confirm != "y" && confirm != "Y") {
        cout << "Deletion cancelled.\n";
        return;
    }

    for (int j = i; j < productCount - 1; j++)
        products[j] = products[j + 1];

    productCount--;
    saveProducts();

    cout << "Product deleted.\n";
}

void searchProduct() {
    cout << "1. Search by ID\n";
    cout << "2. Search by name\n";

    int choice = readInt("Choose: ", 1, 2);

    if (choice == 1) {
        int id = readInt("Enter product ID: ", 1, 999999999);
        int i = findProduct(id);

        if (i == -1)
            cout << "Product not found.\n";
        else {
            printProductHead();
            printProduct(i);
        }
    }
    else {
        string key = readName("Enter product name: ");
        bool found = false;

        for (int i = 0; i < productCount; i++) {
            if (products[i].name.find(key) != string::npos) {
                if (!found)
                    printProductHead();

                printProduct(i);
                found = true;
            }
        }

        if (!found)
            cout << "Product not found.\n";
    }
}

void generateBill() {
    if (productCount == 0) {
        cout << "No products available.\n";
        return;
    }

    int cart[MAX_PRODUCTS] = {0};
    double subtotal = 0;

    viewProducts();

    while (true) {
        int id = readInt("\nEnter product ID (0 to finish): ",
                         0, 999999999);

        if (id == 0)
            break;

        int i = findProduct(id);

        if (i == -1) {
            cout << "Product not found.\n";
            continue;
        }

        int available = products[i].quantity - cart[i];

        if (available <= 0) {
            cout << "No more stock available.\n";
            continue;
        }

        cout << "Available quantity: " << available << '\n';

        int qty = readInt("Enter quantity: ", 1, available);

        cart[i] += qty;
        subtotal += qty * products[i].price;
    }

    if (subtotal == 0) {
        cout << "No items selected. Bill cancelled.\n";
        return;
    }

    double discountRate =
        readDouble("Enter discount percentage: ", 0, 100);

    double taxRate =
        readDouble("Enter tax percentage: ", 0, 100);

    double discount = subtotal * discountRate / 100.0;
    double taxableAmount = subtotal - discount;
    double tax = taxableAmount * taxRate / 100.0;
    double total = taxableAmount + tax;

    cout << "\n";
    line();
    cout << "                     CUSTOMER BILL\n";
    line();

    cout << "Date: " << currentDate
         << "        Bill Number: " << nextBillNumber << "\n\n";

    cout << left << setw(28) << "PRODUCT"
         << right << setw(8) << "QTY"
         << setw(14) << "PRICE"
         << setw(14) << "AMOUNT" << '\n';

    cout << string(64, '-') << '\n';

    for (int i = 0; i < productCount; i++) {
        if (cart[i] > 0) {
            cout << left << setw(28) << products[i].name
                 << right << setw(8) << cart[i]
                 << setw(14) << products[i].price
                 << setw(14) << cart[i] * products[i].price << '\n';
        }
    }

    cout << string(64, '-') << '\n';

    cout << left << setw(50) << "Subtotal"
         << right << setw(14) << subtotal << '\n';

    cout << left << setw(50) << "Discount"
         << right << setw(14) << discount << '\n';

    cout << left << setw(50) << "Tax"
         << right << setw(14) << tax << '\n';

    cout << left << setw(50) << "TOTAL"
         << right << setw(14) << total << '\n';

    line();

    string confirm = readLine("Confirm sale? (y/n): ");

    if (confirm != "y" && confirm != "Y") {
        cout << "Sale cancelled. Stock unchanged.\n";
        return;
    }

    ofstream bills("bills.txt", ios::app);
    ofstream sales("sales.txt", ios::app);

    if (!bills || !sales) {
        cout << "Could not open sales files.\n";
        return;
    }

    bills << fixed << setprecision(2);
    sales << fixed << setprecision(2);

    bills << left << setw(12) << currentDate
          << right << setw(10) << nextBillNumber
          << setw(15) << subtotal
          << setw(15) << discount
          << setw(15) << tax
          << setw(15) << total << '\n';

    for (int i = 0; i < productCount; i++) {
        if (cart[i] > 0) {
            sales << left << setw(12) << currentDate
                  << right << setw(10) << nextBillNumber
                  << setw(12) << products[i].id
                  << left << setw(27) << products[i].name
                  << right << setw(8) << cart[i]
                  << setw(15) << cart[i] * products[i].price << '\n';

            products[i].quantity -= cart[i];
            lowStockAlert(i);
        }
    }

    bills.close();
    sales.close();

    saveProducts();
    nextBillNumber++;

    cout << "Bill saved successfully.\n";
}

void dailySalesReport() {
    ifstream file("bills.txt");
    string row;

    int count = 0;
    double subtotal = 0;
    double discount = 0;
    double tax = 0;
    double total = 0;

    while (getline(file, row)) {
        if (row.length() < 82 ||
            row[0] < '0' || row[0] > '9')
            continue;

        string date = trim(row.substr(0, 12));

        if (date == currentDate) {
            count++;
            subtotal += numberFrom(row.substr(22, 15));
            discount += numberFrom(row.substr(37, 15));
            tax += numberFrom(row.substr(52, 15));
            total += numberFrom(row.substr(67, 15));
        }
    }

    cout << "\n";
    line();
    cout << "                 DAILY SALES REPORT\n";
    line();

    cout << "Date: " << currentDate << "\n\n";
    cout << "Number of Bills : " << count << '\n';

    cout << fixed << setprecision(2);

    cout << "Subtotal        : Rs " << subtotal << '\n';
    cout << "Discount        : Rs " << discount << '\n';
    cout << "Tax             : Rs " << tax << '\n';
    cout << "Net Sales       : Rs " << total << '\n';

    line();

    string fileName = "report_" + currentDate + ".txt";
    ofstream report(fileName.c_str());

    if (report) {
        report << "SMART INVENTORY SYSTEM - DAILY SALES REPORT\n";
        report << string(55, '=') << '\n';
        report << "DATE: " << currentDate << "\n\n";
        report << "NUMBER OF BILLS : " << count << '\n';

        report << fixed << setprecision(2);
        report << "SUBTOTAL        : Rs " << subtotal << '\n';
        report << "DISCOUNT        : Rs " << discount << '\n';
        report << "TAX             : Rs " << tax << '\n';
        report << "NET SALES       : Rs " << total << '\n';

        cout << "Report saved in " << fileName << '\n';
    }
}

void lowStockReport() {
    bool found = false;

    printProductHead();

    for (int i = 0; i < productCount; i++) {
        if (products[i].quantity <= LOW_STOCK) {
            printProduct(i);
            found = true;
        }
    }

    if (!found)
        cout << "No low-stock products.\n";
}

int main() {
    cout << fixed << setprecision(2);

    cout << "Enter date (YYYY-MM-DD): ";
    getline(cin, currentDate);

    createFileHeadings();
    loadProducts();
    loadNextBillNumber();

    for (int i = 0; i < productCount; i++) {
        if (products[i].quantity <= LOW_STOCK)
            lowStockAlert(i);
    }

    int choice;

    do {
        header();

        cout << "  [1] Add Product          [2] View Products\n";
        cout << "  [3] Update Product       [4] Delete Product\n";
        cout << "  [5] Search Product       [6] Generate Bill\n";
        cout << "  [7] Daily Sales Report   [8] Low Stock Report\n";
        cout << "  [0] Exit\n";

        line();

        choice = readInt("Select option: ", 0, 8);

        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: updateProduct(); break;
            case 4: deleteProduct(); break;
            case 5: searchProduct(); break;
            case 6: generateBill(); break;
            case 7: dailySalesReport(); break;
            case 8: lowStockReport(); break;
            case 0: cout << "Thank you for using the system.\n"; break;
        }

        if (choice != 0)
            readLine("\nPress Enter to return to menu...");

    } while (choice != 0);

    return 0;
}
