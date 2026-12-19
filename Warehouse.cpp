#include "Warehouse.h"
#include <cstddef>
#include <stdexcept>
#include <utility>

Warehouse::Warehouse(std::size_t maxItems) : maxItems_(maxItems) {
    if (maxItems == 0) {
        throw std::invalid_argument("Warehouse limit must be at least 1");
    }
}

// Глубокое копирование: для каждого товара вызываем Clone()
Warehouse::Warehouse(const Warehouse& other) : maxItems_(other.maxItems_) {
    for (std::size_t i = 0; i < other.items_.size(); ++i) {
        items_.push_back(other.items_[i]->Clone());
    }
}

Warehouse& Warehouse::operator=(const Warehouse& other) {
    if (this != &other) {
        // Сначала делаем полную копию во временный склад.
        // Если при копировании что-то пойдёт не так, наш склад останется прежним.
        Warehouse temp(other);
        std::swap(items_, temp.items_);
        std::swap(maxItems_, temp.maxItems_);
    }
    return *this;
}

Warehouse::Warehouse(Warehouse&& other) noexcept
    : items_(std::move(other.items_)), maxItems_(other.maxItems_) {
    other.items_.clear();   // старый склад гарантированно пустой
}

Warehouse& Warehouse::operator=(Warehouse&& other) noexcept {
    if (this != &other) {
        items_ = std::move(other.items_);
        maxItems_ = other.maxItems_;
        other.items_.clear();
    }
    return *this;
}

Warehouse::~Warehouse() {
}

std::size_t Warehouse::IndexOf(int id) const {
    for (std::size_t i = 0; i < items_.size(); ++i) {
        if (items_[i]->Id() == id) {
            return i;
        }
    }
    return items_.size();
}

void Warehouse::AddProduct(std::unique_ptr<Product> product) {
    if (!product) {
        throw std::invalid_argument("Cannot add an empty product");
    }
    if (items_.size() >= maxItems_) {
        throw std::runtime_error("Warehouse is full");
    }
    if (IndexOf(product->Id()) != items_.size()) {
        throw std::runtime_error("Product with this ID already exists");
    }
    items_.push_back(std::move(product));
}

bool Warehouse::CanAdd(int id) const {
    if (items_.size() >= maxItems_) {
        return false;
    }
    return IndexOf(id) == items_.size();
}

bool Warehouse::RemoveById(int id) {
    std::size_t index = IndexOf(id);
    if (index == items_.size()) {
        return false;
    }
    items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

Product* Warehouse::FindById(int id) {
    std::size_t index = IndexOf(id);
    if (index == items_.size()) {
        return nullptr;
    }
    return items_[index].get();
}

const Product* Warehouse::FindById(int id) const {
    std::size_t index = IndexOf(id);
    if (index == items_.size()) {
        return nullptr;
    }
    return items_[index].get();
}

std::size_t Warehouse::Size() const {
    return items_.size();
}

std::size_t Warehouse::MaxItems() const {
    return maxItems_;
}

const Product& Warehouse::At(std::size_t index) const {
    if (index >= items_.size()) {
        throw std::out_of_range("Product index is out of range");
    }
    return *items_[index];
}

WarehouseIterator Warehouse::begin() const {
    return WarehouseIterator(this, 0);
}

WarehouseIterator Warehouse::end() const {
    return WarehouseIterator(this, items_.size());
}

bool Warehouse::TransferProduct(Warehouse& from, Warehouse& to, int id) {
    if (&from == &to) {
        return false;                       // перенос в тот же склад не имеет смысла
    }
    std::size_t index = from.IndexOf(id);
    if (index == from.items_.size()) {
        return false;                       // на исходном складе такого товара нет
    }
    if (!to.CanAdd(id)) {
        return false;                       // нет места или такой ID уже есть
    }
    // Все проверки пройдены, теперь вынимаем товар и кладём на другой склад.
    // AddProduct уже не должен выбросить исключение, потому что CanAdd вернул true.
    std::unique_ptr<Product> product = std::move(from.items_[index]);
    from.items_.erase(from.items_.begin() + static_cast<std::ptrdiff_t>(index));
    to.AddProduct(std::move(product));
    return true;
}
