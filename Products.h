#pragma once
#include "Product.h"

// Шесть конкретных товаров: по два на каждую категорию.
// У каждого класса одинаковый набор параметров конструктора.

// ---------- Электроника ----------
class Smartphone : public Product {
public:
    Smartphone(int id, const std::string& name, const Price& price,
               const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> Clone() const override;
    std::string TypeName() const override;
};

class Laptop : public Product {
public:
    Laptop(int id, const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> Clone() const override;
    std::string TypeName() const override;
};

// ---------- Одежда ----------
class TShirt : public Product {
public:
    TShirt(int id, const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> Clone() const override;
    std::string TypeName() const override;
};

class Jacket : public Product {
public:
    Jacket(int id, const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> Clone() const override;
    std::string TypeName() const override;
};

// ---------- Продукты ----------
class Milk : public Product {
public:
    Milk(int id, const std::string& name, const Price& price,
         const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> Clone() const override;
    std::string TypeName() const override;
};

class Bread : public Product {
public:
    Bread(int id, const std::string& name, const Price& price,
          const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> Clone() const override;
    std::string TypeName() const override;
};
