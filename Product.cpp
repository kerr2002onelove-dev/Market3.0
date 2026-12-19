#include "Product.h"
#include <stdexcept>

std::string CategoryName(Category category) {
    if (category == Category::Electronics) {
        return "Electronics";
    }
    if (category == Category::Clothing) {
        return "Clothing";
    }
    return "Food";
}

Product::Product(int id, const std::string& name, Category category,
                 const Price& price, const Quantity& quantity, const Weight& weight)
    : id_(id), name_(name), category_(category),
      price_(price), quantity_(quantity), weight_(weight), reserved_(0) {
    if (name.empty()) {
        throw std::invalid_argument("Product name must not be empty");
    }
}

Product::Product(const Product& other)
    : id_(other.id_), name_(other.name_), category_(other.category_),
      price_(other.price_), quantity_(other.quantity_), weight_(other.weight_), reserved_(0) {
}

Product::~Product() {
}

int Product::Id() const {
    return id_;
}

const std::string& Product::Name() const {
    return name_;
}

Category Product::GetCategory() const {
    return category_;
}

const Price& Product::GetPrice() const {
    return price_;
}

const Quantity& Product::GetQuantity() const {
    return quantity_;
}

const Weight& Product::GetWeight() const {
    return weight_;
}

void Product::SetPrice(const Price& newPrice) {
    price_ = newPrice;
}

void Product::ChangeQuantity(int delta) {
    // Остаток не может опуститься ниже резерва: иначе активный заказ "потеряет" товар.
    // Проверяем только при ненулевом резерве, а обычная проверка (остаток не меньше нуля)
    // остаётся в Quantity::Change.
    long long newValue = static_cast<long long>(quantity_.Value()) + delta;
    if (reserved_ > 0 && newValue < reserved_) {
        throw std::invalid_argument("Quantity cannot become lower than reserved by active orders (reserved "
                                    + std::to_string(reserved_) + ")");
    }
    quantity_.Change(delta);
}

int Product::Reserved() const {
    return reserved_;
}

int Product::Available() const {
    return quantity_.Value() - reserved_;
}

void Product::Reserve(int count) {
    if (count <= 0) {
        throw std::invalid_argument("Reserve count must be positive");
    }
    if (count > Available()) {
        throw std::invalid_argument("Cannot reserve more than is available");
    }
    reserved_ += count;
}

void Product::Release(int count) {
    if (count <= 0) {
        throw std::invalid_argument("Release count must be positive");
    }
    if (count > reserved_) {
        throw std::invalid_argument("Cannot release more than is reserved");
    }
    reserved_ -= count;
}

std::string Product::Describe() const {
    std::string text = "[" + TypeName() + "] ";
    text += "id=" + std::to_string(id_);
    text += ", name=" + name_;
    text += ", category=" + CategoryName(category_);
    text += ", price=" + price_.ToString();
    text += ", quantity=" + std::to_string(quantity_.Value());
    text += ", weight=" + std::to_string(weight_.Grams()) + " g";
    return text;
}
