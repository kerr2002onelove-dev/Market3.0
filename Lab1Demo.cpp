#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include "Lab1Demo.h"
#include "ProductFactory.h"
#include "Warehouse.h"

// Вывод всего склада через итератор (range-for)
static void PrintWarehouse(const std::string& title, const Warehouse& warehouse) {
    std::cout << title << " (size " << warehouse.Size() << " of " << warehouse.MaxItems() << "):\n";
    if (warehouse.Size() == 0) {
        std::cout << "  <empty>\n";
    }
    for (const Product& product : warehouse) {
        std::cout << "  " << product.Describe() << "\n";
    }
}

static void PrintSection(const std::string& text) {
    std::cout << "\n===== " << text << " =====\n";
}

// Удобная функция: создать цену из рублей
static Price Rub(int rubles) {
    return Price::FromKopecks(static_cast<std::int64_t>(rubles) * 100);
}

void RunLab1Scenarios() {
    // Все шесть фабрик. Клиентский код работает только через ProductFactory.
    SmartphoneFactory smartphoneFactory;
    LaptopFactory laptopFactory;
    TShirtFactory tshirtFactory;
    JacketFactory jacketFactory;
    MilkFactory milkFactory;
    BreadFactory breadFactory;

    // ---------------------------------------------------------------
    PrintSection("1. Six products through factories, output through iterator");
    Warehouse warehouse(6);

    warehouse.AddProduct(smartphoneFactory.Create({1, "Phone X", Rub(50000), Quantity(10), Weight(180)}));
    warehouse.AddProduct(laptopFactory.Create({2, "Laptop Pro", Rub(90000), Quantity(5), Weight(1500)}));
    warehouse.AddProduct(tshirtFactory.Create({3, "Basic T-Shirt", Rub(800), Quantity(40), Weight(200)}));
    warehouse.AddProduct(jacketFactory.Create({4, "Winter Jacket", Rub(7000), Quantity(12), Weight(1100)}));
    warehouse.AddProduct(milkFactory.Create({5, "Milk 1L", Rub(90), Quantity(100), Weight(1000)}));
    warehouse.AddProduct(breadFactory.Create({6, "Rye Bread", Rub(55), Quantity(60), Weight(400)}));
    PrintWarehouse("Main warehouse", warehouse);

    // ---------------------------------------------------------------
    PrintSection("2. Validation: errors must not damage the state");

    // 2.1 Лимит склада
    try {
        warehouse.AddProduct(milkFactory.Create({7, "Extra milk", Rub(90), Quantity(1), Weight(1000)}));
        std::cout << "ERROR: product was added over the limit\n";
    } catch (const std::exception& e) {
        std::cout << "Limit check: " << e.what() << ", size is still " << warehouse.Size() << "\n";
    }

    // 2.2 Дубликат ID (на другом складе, где есть место)
    Warehouse small(3);
    small.AddProduct(breadFactory.Create({10, "White Bread", Rub(45), Quantity(20), Weight(450)}));
    try {
        small.AddProduct(milkFactory.Create({10, "Milk with same ID", Rub(90), Quantity(1), Weight(1000)}));
        std::cout << "ERROR: duplicate ID was added\n";
    } catch (const std::exception& e) {
        std::cout << "Duplicate ID check: " << e.what() << ", size is still " << small.Size() << "\n";
    }

    // 2.3 Лимит склада равный нулю
    try {
        Warehouse bad(0);
        std::cout << "ERROR: warehouse with zero limit was created\n";
    } catch (const std::exception& e) {
        std::cout << "Zero limit check: " << e.what() << "\n";
    }

    // 2.4 Отрицательная цена и масса
    try {
        Price p = Price::FromKopecks(-100);
        std::cout << "ERROR: negative price created " << p.ToString() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Negative price check: " << e.what() << "\n";
    }
    try {
        Weight w(-5);
        std::cout << "ERROR: negative weight created " << w.Grams() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Negative weight check: " << e.what() << "\n";
    }

    // 2.5 Недостаточный остаток
    Product* phone = warehouse.FindById(1);
    try {
        phone->ChangeQuantity(-1000);
        std::cout << "ERROR: quantity became negative\n";
    } catch (const std::exception& e) {
        std::cout << "Quantity check: " << e.what() << ", quantity is still "
                  << phone->GetQuantity().Value() << "\n";
    }

    // 2.6 Допустимое изменение остатка и цены
    phone->ChangeQuantity(-3);
    phone->SetPrice(Rub(48000));
    std::cout << "After sale of 3 and new price: " << phone->Describe() << "\n";

    // 2.7 Недопустимый индекс
    try {
        warehouse.At(100);
        std::cout << "ERROR: index 100 was accepted\n";
    } catch (const std::exception& e) {
        std::cout << "Index check: " << e.what() << "\n";
    }

    // 2.8 Поиск и удаление, в том числе отсутствие товара
    std::cout << "Find id=2: " << (warehouse.FindById(2) != nullptr ? "found" : "not found") << "\n";
    std::cout << "Find id=99: " << (warehouse.FindById(99) != nullptr ? "found" : "not found") << "\n";
    std::cout << "Remove id=6: " << (warehouse.RemoveById(6) ? "removed" : "not found") << "\n";
    std::cout << "Remove id=6 again: " << (warehouse.RemoveById(6) ? "removed" : "not found") << "\n";
    PrintWarehouse("Main warehouse after removing", warehouse);

    // ---------------------------------------------------------------
    PrintSection("3. Deep copy of the warehouse");
    Warehouse copy(warehouse);               // копирующий конструктор
    copy.FindById(1)->SetPrice(Rub(1));      // меняем товар В КОПИИ
    copy.FindById(1)->ChangeQuantity(-2);
    PrintWarehouse("Original", warehouse);
    PrintWarehouse("Copy (price and quantity of id=1 changed)", copy);

    Warehouse assigned(1);
    assigned = warehouse;                    // копирующее присваивание
    assigned.FindById(2)->SetPrice(Rub(2));
    std::cout << "Original id=2 price after changing the assigned copy: "
              << warehouse.FindById(2)->GetPrice().ToString() << "\n";

    Warehouse moved(std::move(copy));        // перемещение
    std::cout << "After move: new warehouse size " << moved.Size()
              << ", old warehouse size " << copy.Size() << "\n";

    // ---------------------------------------------------------------
    PrintSection("4. Transfer between warehouses");
    Warehouse target(1);
    std::cout << "Transfer id=3: " << (Warehouse::TransferProduct(warehouse, target, 3) ? "success" : "refused") << "\n";
    std::cout << "Transfer id=4 (target is full): "
              << (Warehouse::TransferProduct(warehouse, target, 4) ? "success" : "refused") << "\n";
    std::cout << "Transfer id=99 (no such product): "
              << (Warehouse::TransferProduct(warehouse, target, 99) ? "success" : "refused") << "\n";
    PrintWarehouse("Source", warehouse);
    PrintWarehouse("Target", target);

    // ---------------------------------------------------------------
    PrintSection("5. Empty warehouse and two independent iterators");
    Warehouse empty(5);
    PrintWarehouse("Empty warehouse", empty);

    WarehouseIterator it1 = warehouse.begin();
    WarehouseIterator it2 = warehouse.begin();
    ++it1;                                   // двигаем только первый итератор
    std::cout << "it1 points to: " << (*it1).Name() << "\n";
    std::cout << "it2 points to: " << (*it2).Name() << "\n";

}
