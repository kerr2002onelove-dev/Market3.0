#pragma once
#include <cstddef>
#include <memory>
#include <vector>
#include "Product.h"
#include "WarehouseIterator.h"

// Склад. Владеет товарами (хранит unique_ptr<Product>).
// Лимит считается в ТОВАРНЫХ ПОЗИЦИЯХ (сколько разных товаров может лежать на складе).
class Warehouse {
public:
    // Лимит должен быть не меньше 1, иначе std::invalid_argument.
    explicit Warehouse(std::size_t maxItems);

    // Глубокое копирование: каждый товар копируется через Clone().
    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);

    // Перемещение: содержимое переходит к новому складу, старый остаётся пустым.
    Warehouse(Warehouse&& other) noexcept;
    Warehouse& operator=(Warehouse&& other) noexcept;

    // Освобождение памяти делает сам unique_ptr, поэтому деструктор пустой.
    ~Warehouse();

    // Добавить товар (склад становится владельцем).
    // Бросает std::invalid_argument для пустого указателя
    // и std::runtime_error при превышении лимита или повторном ID.
    // При ошибке содержимое склада не меняется.
    void AddProduct(std::unique_ptr<Product> product);

    // true, если на складе есть место и такого ID ещё нет
    bool CanAdd(int id) const;

    // Удалить товар по ID. true - удалили, false - такого товара нет.
    bool RemoveById(int id);

    // Найти товар по ID. Возвращает nullptr, если товара нет.
    // Указатель НЕ владеет товаром и не должен жить дольше склада.
    Product* FindById(int id);
    const Product* FindById(int id) const;

    std::size_t Size() const;
    std::size_t MaxItems() const;

    // Товар по индексу. При неверном индексе бросает std::out_of_range.
    const Product& At(std::size_t index) const;

    // Обход (работает range-for)
    WarehouseIterator begin() const;
    WarehouseIterator end() const;

    // Перенос товара с одного склада на другой.
    // true - перенесли. false - товара нет или на целевом складе нет места / ID занят.
    // При false оба склада остаются без изменений.
    static bool TransferProduct(Warehouse& from, Warehouse& to, int id);

private:
    // Найти позицию товара в векторе. Возвращает Size(), если не найден.
    std::size_t IndexOf(int id) const;

    std::vector<std::unique_ptr<Product>> items_;
    std::size_t maxItems_;
};
