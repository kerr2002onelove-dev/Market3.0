#include "ProductFactory.h"
#include "Products.h"

ProductFactory::~ProductFactory() {
}

std::unique_ptr<Product> SmartphoneFactory::Create(const ProductSpec& spec) const {
    return std::unique_ptr<Product>(
        new Smartphone(spec.id, spec.name, spec.price, spec.quantity, spec.weight));
}

std::unique_ptr<Product> LaptopFactory::Create(const ProductSpec& spec) const {
    return std::unique_ptr<Product>(
        new Laptop(spec.id, spec.name, spec.price, spec.quantity, spec.weight));
}

std::unique_ptr<Product> TShirtFactory::Create(const ProductSpec& spec) const {
    return std::unique_ptr<Product>(
        new TShirt(spec.id, spec.name, spec.price, spec.quantity, spec.weight));
}

std::unique_ptr<Product> JacketFactory::Create(const ProductSpec& spec) const {
    return std::unique_ptr<Product>(
        new Jacket(spec.id, spec.name, spec.price, spec.quantity, spec.weight));
}

std::unique_ptr<Product> MilkFactory::Create(const ProductSpec& spec) const {
    return std::unique_ptr<Product>(
        new Milk(spec.id, spec.name, spec.price, spec.quantity, spec.weight));
}

std::unique_ptr<Product> BreadFactory::Create(const ProductSpec& spec) const {
    return std::unique_ptr<Product>(
        new Bread(spec.id, spec.name, spec.price, spec.quantity, spec.weight));
}

