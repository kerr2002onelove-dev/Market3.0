#pragma once
#include <cstddef>
#include "Product.h"

class Warehouse;

// Собственный итератор склада.
// У каждого итератора свой индекс (курсор), поэтому два обхода
// одного склада не мешают друг другу.
// Обход только чтение: менять товары через итератор нельзя.
// Склад хранит только занятые позиции, поэтому пустых мест при обходе нет.
class WarehouseIterator {
public:
    WarehouseIterator(const Warehouse* warehouse, std::size_t index);

    const Product& operator*() const;      // текущий товар
    WarehouseIterator& operator++();       // перейти к следующему
    bool operator!=(const WarehouseIterator& other) const;
    bool operator==(const WarehouseIterator& other) const;

private:
    const Warehouse* warehouse_;
    std::size_t index_;
};
