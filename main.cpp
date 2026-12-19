#include <iostream>
#include <string>
#include "Demos.h"
#include "InputChain.h"
#include "ShopFacade.h"

// Интерактивный магазин. Запуск без аргументов: цикл ввода команд.
// Запуск с аргументом --demo: показать все демонстрационные сценарии работ №1, №2 и №3.
int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--demo") {
        RunAllDemos();
        return 0;
    }

    ShopFacade facade(50, 10);          // вместимость каждого склада 50 позиций, лимит активных заказов 10
    InputPipeline pipeline(facade);

    std::cout << "Online shop (lab 3). Type 'help' for commands, 'demo' for demonstrations, 'exit' to quit.\n";
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break;   // конец ввода
        }
        if (line == "exit" || line == "quit") {
            break;
        }
        if (line == "demo") {
            RunAllDemos();
            continue;
        }
        CommandResult result = pipeline.Process(line);
        if (!result.text.empty()) {
            std::cout << (result.ok ? "" : "! ") << result.text << "\n";
        }
    }
    return 0;
}
