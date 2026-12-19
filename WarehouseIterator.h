#pragma once
#include <cstddef>
#include "Product.h"

class Warehouse;

class WarehouseIterator {
public:
    WarehouseIterator(const Warehouse* warehouse, std::size_t index);

    const Product& operator*() const;
    WarehouseIterator& operator++();
    bool operator!=(const WarehouseIterator& other) const;
    bool operator==(const WarehouseIterator& other) const;

private:
    const Warehouse* warehouse_;
    std::size_t index_;
};
