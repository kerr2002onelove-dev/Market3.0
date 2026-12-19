#pragma once
#include <memory>
#include <string>
#include "Product.h"

// Параметры для создания товара.
// ID передаётся в фабрику параметром (единый способ выдачи ID в проекте).
struct ProductSpec {
    int id;
    std::string name;
    Price price;
    Quantity quantity;
    Weight weight;
};

// Абстрактный создатель (паттерн "Фабричный метод").
// Клиентский код знает только ProductFactory и Product,
// а какой именно товар получится, решает конкретная фабрика.
class ProductFactory {
public:
    virtual ~ProductFactory();
    virtual std::unique_ptr<Product> Create(const ProductSpec& spec) const = 0;
};

// Шесть конкретных фабрик: по одной на каждый тип товара.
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
