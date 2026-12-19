#pragma once
#include <cstddef>
#include <memory>
#include <vector>
#include "Product.h"
#include "WarehouseIterator.h"

class Warehouse {
public:
    explicit Warehouse(std::size_t maxItems);

    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);

    Warehouse(Warehouse&& other) noexcept;
    Warehouse& operator=(Warehouse&& other) noexcept;

    ~Warehouse();

    void AddProduct(std::unique_ptr<Product> product);

    bool CanAdd(int id) const;

    bool RemoveById(int id);

    Product* FindById(int id);
    const Product* FindById(int id) const;

    std::size_t Size() const;
    std::size_t MaxItems() const;

    const Product& At(std::size_t index) const;

    WarehouseIterator begin() const;
    WarehouseIterator end() const;

    static bool TransferProduct(Warehouse& from, Warehouse& to, int id);

private:
    std::size_t IndexOf(int id) const;

    std::vector<std::unique_ptr<Product>> items_;
    std::size_t maxItems_;
};
