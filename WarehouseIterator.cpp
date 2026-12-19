#include "WarehouseIterator.h"
#include "Warehouse.h"

WarehouseIterator::WarehouseIterator(const Warehouse* warehouse, std::size_t index)
    : warehouse_(warehouse), index_(index) {
}

const Product& WarehouseIterator::operator*() const {
    return warehouse_->At(index_);
}

WarehouseIterator& WarehouseIterator::operator++() {
    ++index_;
    return *this;
}

bool WarehouseIterator::operator!=(const WarehouseIterator& other) const {
    return !(*this == other);
}

bool WarehouseIterator::operator==(const WarehouseIterator& other) const {
    return warehouse_ == other.warehouse_ && index_ == other.index_;
}
