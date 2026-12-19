#pragma once
#include <memory>
#include <string>
#include "Product.h"

struct ProductSpec {
    int id;
    std::string name;
    Price price;
    Quantity quantity;
    Weight weight;
};

class ProductFactory {
public:
    virtual ~ProductFactory();
    virtual std::unique_ptr<Product> Create(const ProductSpec& spec) const = 0;
};

class SmartphoneFactory : public ProductFactory {
public:
    std::unique_ptr<Product> Create(const ProductSpec& spec) const override;
};

class LaptopFactory : public ProductFactory {
public:
    std::unique_ptr<Product> Create(const ProductSpec& spec) const override;
};

class TShirtFactory : public ProductFactory {
public:
    std::unique_ptr<Product> Create(const ProductSpec& spec) const override;
};

class JacketFactory : public ProductFactory {
public:
    std::unique_ptr<Product> Create(const ProductSpec& spec) const override;
};

class MilkFactory : public ProductFactory {
public:
    std::unique_ptr<Product> Create(const ProductSpec& spec) const override;
};

class BreadFactory : public ProductFactory {
public:
    std::unique_ptr<Product> Create(const ProductSpec& spec) const override;
};
