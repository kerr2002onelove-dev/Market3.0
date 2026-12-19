#include <iostream>
#include <string>
#include "Demos.h"
#include "InputChain.h"
#include "ShopFacade.h"

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--demo") {
        RunAllDemos();
        return 0;
    }

    ShopFacade facade(50, 10);
    InputPipeline pipeline(facade);

    std::cout << "Online shop (lab 3). Type 'help' for commands, 'demo' for demonstrations, 'exit' to quit.\n";
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break;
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
