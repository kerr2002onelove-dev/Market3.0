#include "Products.h"

Smartphone::Smartphone(int id, const std::string& name, const Price& price,
                        const Quantity& quantity, const Weight& weight)
    : Product(id, name, Category::Electronics, price, quantity, weight) {
}

std::unique_ptr<Product> Smartphone::Clone() const {
    // Копирующий конструктор создаёт новый объект с теми же значениями.
    // Price, Quantity и Weight хранят только числа, поэтому общего состояния нет.
    return std::unique_ptr<Product>(new Smartphone(*this));
}

std::string Smartphone::TypeName() const {
    return "Smartphone";
}

Laptop::Laptop(int id, const std::string& name, const Price& price,
                const Quantity& quantity, const Weight& weight)
    : Product(id, name, Category::Electronics, price, quantity, weight) {
}

std::unique_ptr<Product> Laptop::Clone() const {
    // Копирующий конструктор создаёт новый объект с теми же значениями.
    // Price, Quantity и Weight хранят только числа, поэтому общего состояния нет.
    return std::unique_ptr<Product>(new Laptop(*this));
}

std::string Laptop::TypeName() const {
    return "Laptop";
}

TShirt::TShirt(int id, const std::string& name, const Price& price,
                const Quantity& quantity, const Weight& weight)
    : Product(id, name, Category::Clothing, price, quantity, weight) {
}

std::unique_ptr<Product> TShirt::Clone() const {
    // Копирующий конструктор создаёт новый объект с теми же значениями.
    // Price, Quantity и Weight хранят только числа, поэтому общего состояния нет.
    return std::unique_ptr<Product>(new TShirt(*this));
}

std::string TShirt::TypeName() const {
    return "TShirt";
}

Jacket::Jacket(int id, const std::string& name, const Price& price,
                const Quantity& quantity, const Weight& weight)
    : Product(id, name, Category::Clothing, price, quantity, weight) {
}

std::unique_ptr<Product> Jacket::Clone() const {
    // Копирующий конструктор создаёт новый объект с теми же значениями.
    // Price, Quantity и Weight хранят только числа, поэтому общего состояния нет.
    return std::unique_ptr<Product>(new Jacket(*this));
}

std::string Jacket::TypeName() const {
    return "Jacket";
}

Milk::Milk(int id, const std::string& name, const Price& price,
            const Quantity& quantity, const Weight& weight)
    : Product(id, name, Category::Food, price, quantity, weight) {
}

std::unique_ptr<Product> Milk::Clone() const {
    // Копирующий конструктор создаёт новый объект с теми же значениями.
    // Price, Quantity и Weight хранят только числа, поэтому общего состояния нет.
    return std::unique_ptr<Product>(new Milk(*this));
}

std::string Milk::TypeName() const {
    return "Milk";
}

Bread::Bread(int id, const std::string& name, const Price& price,
              const Quantity& quantity, const Weight& weight)
    : Product(id, name, Category::Food, price, quantity, weight) {
}

std::unique_ptr<Product> Bread::Clone() const {
    // Копирующий конструктор создаёт новый объект с теми же значениями.
    // Price, Quantity и Weight хранят только числа, поэтому общего состояния нет.
    return std::unique_ptr<Product>(new Bread(*this));
}

std::string Bread::TypeName() const {
    return "Bread";
}

