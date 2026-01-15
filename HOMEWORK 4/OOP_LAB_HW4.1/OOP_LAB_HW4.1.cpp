#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Product {
private:
    string name;
    double price;
    bool onPromotion;

public:
    Product(string name, double price, bool onPromotion = false){
        this->name = name;
        this->price = price;
        this->onPromotion = onPromotion;
    }

    string getName() const { 
        return name; 
    }
    double getPrice() const { 
        return price; 
    }
    bool isOnPromotion() const { 
        return onPromotion; 
    }

    void setName(string n) { 
        name = n; 
    }
    void setPrice(double p) { 
        price = p; 
    }
    void setPromotion(bool promo) { 
        onPromotion = promo; 
    }

    void display() const {
        cout << "- " << name << " ($" << price << ")";
        if (onPromotion) cout << " [PROMO]";
        cout << endl;
    }
};

class Category {
private:
    string name;
    vector<Product> products;

public:
    Category(string name){
        this->name = name;
    }

    string getName() const { 
        return name; 
    }

    void addProduct(const Product& p) {
        products.push_back(p);
    }

    void removeProduct(const string& productName) {
        auto it = remove_if(products.begin(), products.end(),
            [&](const Product& p) { return p.getName() == productName; });
        if (it != products.end()) {
            products.erase(it, products.end());
            cout << "Product '" << productName << "' removed from category " << name << endl;
        }
        else {
            cout << "Product not found.\n";
        }
    }

    void updateProduct(const string& productName, double newPrice, bool newPromo) {
        for (auto& p : products) {
            if (p.getName() == productName) {
                p.setPrice(newPrice);
                p.setPromotion(newPromo);
                cout << "Product updated.\n";
                return;
            }
        }
        cout << "Product not found.\n";
    }

    const vector<Product>& getProducts() const {
        return products;
    }

    void displayProducts() const {
        cout << "\nCategory: " << name << endl;
        for (const auto& p : products)
            p.display();
    }
};

class OnlineShop {
private:
    string name;
    vector<Category> categories;

public:
    OnlineShop(string n) : name(n) {}

    void addCategory(const Category& c) {
        categories.push_back(c);
    }

    void removeCategory(const string& catName) {
        auto it = remove_if(categories.begin(), categories.end(),
            [&](const Category& c) { return c.getName() == catName; });
        if (it != categories.end()) {
            categories.erase(it, categories.end());
            cout << "Category '" << catName << "' removed.\n";
        }
        else {
            cout << "Category not found.\n";
        }
    }

    void displayAllProducts() const {
        cout << "\n=== All Products in " << name << " ===\n";
        for (const auto& c : categories)
            c.displayProducts();
    }

    void displayPromotions() const {
        cout << "\n=== Products on Promotion ===\n";
        for (const auto& c : categories) {
            for (const auto& p : c.getProducts()) {
                if (p.isOnPromotion())
                    cout << p.getName() << " ($" << p.getPrice() << ") in " << c.getName() << endl;
            }
        }
    }

    void search(string keyword = "", double maxPrice = -1, string catFilter = "") const {
        cout << "\n=== Search Results ===\n";
        for (const auto& c : categories) {
            if (!catFilter.empty() && c.getName() != catFilter) continue;
            for (const auto& p : c.getProducts()) {
                bool matchName = keyword.empty() || p.getName().find(keyword) != string::npos;
                bool matchPrice = (maxPrice < 0) || p.getPrice() <= maxPrice;
                if (matchName && matchPrice)
                    cout << p.getName() << " ($" << p.getPrice() << ") in " << c.getName() << endl;
            }
        }
    }
};

int main() {
    Product p1("Laptop", 1200.0, true);
    Product p2("Mouse", 25.0);
    Product p3("Keyboard", 45.0, true);
    Product p4("Monitor", 300.0);

    Category electronics("Electronics");
    electronics.addProduct(p1);
    electronics.addProduct(p2);
    electronics.addProduct(p3);
    electronics.addProduct(p4);

    Category clothing("Clothing");
    clothing.addProduct(Product("T-Shirt", 15.0));
    clothing.addProduct(Product("Jacket", 75.0, true));

    OnlineShop shop("TechStore");
    shop.addCategory(electronics);
    shop.addCategory(clothing);

    shop.displayAllProducts();

    shop.displayPromotions();

    shop.search("Mouse");
    shop.search("", 50);
    shop.search("", -1, "Clothing");

    return 0;
}
