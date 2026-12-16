#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "lexer.h"
#include "parser.h"
#include "compiler.h"
#include "vm.h"

namespace {

void runProg(const std::string& src, bool debug) {
    auto toks = lexSrc(src);
    Parser p(toks);
    auto ast = p.parse();

    if (debug) {
        std::cout << "[DEBUG] Statements: " << ast->stmts.size() << "\n";
    }

    Compiler comp;
    auto code = comp.compile(ast.get());

    if (debug) {
        std::cout << "[DEBUG] Instructions: " << code.insts.size() << "\n";
        std::cout << "[DEBUG] Vars: ";
        for (size_t i = 0; i < code.varNames.size(); i++) {
            std::cout << code.varNames[i] << " ";
        }
        std::cout << "\n";
    }

    VM vm;
    vm.execute(code);
}

} // namespace

int main(int argc, char* argv[]) {
    bool debug = false;
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--debug") {
            debug = true;
        }
    }

    int filesRun = 0;
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--debug") continue;
        filesRun++;

        std::ifstream fin(argv[i]);
        if (!fin.is_open()) {
            std::cerr << "Error: cannot open '" << argv[i] << "'\n";
            continue;
        }

        std::stringstream buf;
        buf << fin.rdbuf();

        try {
            runProg(buf.str(), debug);
        } catch (const std::exception& ex) {
            std::cerr << "Error in '" << argv[i] << "': " << ex.what() << "\n";
        }
    }

    if (filesRun == 0) {
        std::cout << "==============================\n";
        std::cout << "  CVM++ Interactive REPL\n";
        std::cout << "  Type 'exit' to quit\n";
        std::cout << "==============================\n";

        std::string lineBuf;
        while (true) {
            std::cout << ">> ";
            std::string line;
            if (!std::getline(std::cin, line)) break;
            if (line == "exit") break;
            if (line.empty()) continue;

            lineBuf += line + "\n";
            char lastCh = line.back();
            if (lastCh == ';' || lastCh == '}') {
                try {
                    runProg(lineBuf, debug);
                } catch (const std::exception& ex) {
                    std::cerr << "Error: " << ex.what() << "\n";
                }
                lineBuf.clear();
            }
        }
    }

    return 0;
}
