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

// Общий (абстрактный) контракт товара.
// Все шесть конкретных товаров наследуются от него.
class Product {
public:
    Product(int id, const std::string& name, Category category,
            const Price& price, const Quantity& quantity, const Weight& weight);

    // Виртуальный деструктор нужен, потому что товары удаляются через указатель на Product
    virtual ~Product();

    // Создаёт НЕЗАВИСИМУЮ копию товара (паттерн Prototype)
    virtual std::unique_ptr<Product> Clone() const = 0;

    // Название конкретного типа ("Smartphone", "Milk", ...)
    virtual std::string TypeName() const = 0;

    int Id() const;
    const std::string& Name() const;
    Category GetCategory() const;
    const Price& GetPrice() const;
    const Quantity& GetQuantity() const;
    const Weight& GetWeight() const;

    // Заменить цену. Меняется только цена, остальное не трогаем.
    void SetPrice(const Price& newPrice);

    // Изменить остаток на delta. При ошибке бросает исключение, остаток не меняется.
    // Остаток не может стать меньше резерва (резерв держат активные заказы).
    void ChangeQuantity(int delta);

    // ----- Резерв под активные заказы (добавлено в работе №3) -----
    // Остаток физически лежит на складе, но часть его уже обещана заказам.
    int Reserved() const;
    // Доступно для новых заказов = остаток - резерв
    int Available() const;
    // Зарезервировать count штук. count должен быть больше 0 и не больше Available(),
    // иначе std::invalid_argument, резерв не меняется.
    void Reserve(int count);
    // Снять резерв на count штук. count должен быть больше 0 и не больше Reserved().
    void Release(int count);

    // Текстовое описание товара одной строкой
    std::string Describe() const;

protected:
    // Копирующий конструктор доступен только наследникам (его вызывает Clone).
    // Копия НЕ наследует резерв: резервы принадлежат заказам, а не копии товара.
    Product(const Product& other);

private:
    // Присваивание товаров запрещено, копировать нужно через Clone()
    Product& operator=(const Product& other) = delete;

    int id_;
    std::string name_;
    Category category_;
    Price price_;
    Quantity quantity_;
    Weight weight_;
    int reserved_;
};
