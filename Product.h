#pragma once
#include <memory>
#include <string>
#include "Price.h"
#include "Quantity.h"
#include "Weight.h"

enum class Category {
    Electronics,
    Clothing,
    Food
};

std::string CategoryName(Category category);

class Product {
public:
    Product(int id, const std::string& name, Category category,
            const Price& price, const Quantity& quantity, const Weight& weight);

    virtual ~Product();

    virtual std::unique_ptr<Product> Clone() const = 0;

    virtual std::string TypeName() const = 0;

    int Id() const;
    const std::string& Name() const;
    Category GetCategory() const;
    const Price& GetPrice() const;
    const Quantity& GetQuantity() const;
    const Weight& GetWeight() const;

    void SetPrice(const Price& newPrice);

    void ChangeQuantity(int delta);

    int Reserved() const;
    int Available() const;
    void Reserve(int count);
    void Release(int count);

    std::string Describe() const;

protected:
    Product(const Product& other);

private:
    Product& operator=(const Product& other) = delete;

    int id_;
    std::string name_;
    Category category_;
    Price price_;
    Quantity quantity_;
    Weight weight_;
    int reserved_;
};
