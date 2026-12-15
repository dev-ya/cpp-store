
#include <iostream>
#include <string>
#include <cctype>

#include "front-end/lexer.hpp"
#include "front-end/token.hpp"

std::string trim(const std::string& input) {
    std::size_t start = 0;
    std::size_t end = input.length();

    while (
        start < end &&
        std::isspace(static_cast<unsigned char>(input[start]))
    ) {
        start++;
    }

    while (
        end > start &&
        std::isspace(static_cast<unsigned char>(input[end - 1]))
    ) {
        end--;
    }

    return input.substr(start, end - start);
}

void printTokens(const std::vector<cppstore::Token>& tokens) {
    std::cout << "\n--- Lexer Output ---\n";

    for (const auto& token : tokens) {
        std::cout
            << token.line << ":"
            << token.column << "  "
            << cppstore::token_type_to_string(token.type)
            << "  ";

        if (token.lexeme.empty()) {
            std::cout << "(empty)";
        } else {
            std::cout << "'" << token.lexeme << "'";
        }

        std::cout << '\n';
    }

    std::cout << "--------------------\n\n";
}

int main() {
    std::string line;
    std::string query;

    std::cout << "cppstore v0.0.1\n";
    std::cout << "Type CREATE DATABASE name; to begin.\n";
    std::cout << "Type exit or quit to close.\n\n";

    while (true) {
        if (query.empty()) {
            std::cout << "cppstore> ";
        } else {
            std::cout << "       > ";
        }

        if (!std::getline(std::cin, line)) {
            break;
        }

        // Exit only when no SQL statement is being entered.
        if (query.empty()) {
            std::string command = trim(line);

            if (command == "exit" || command == "quit") {
                break;
            }
        }

        query += line;
        query += '\n';

        // Wait until the user enters a semicolon.
        std::size_t semicolon = query.find(';');

        if (semicolon == std::string::npos) {
            continue;
        }

        // Only one statement is supported in v0.0.1.
        std::string trailing = query.substr(semicolon + 1);

        if (!trim(trailing).empty()) {
            std::cout
                << "Error: Only one SQL statement is allowed.\n\n";

            query.clear();
            continue;
        }

        // Send the completed statement to the lexer.
        cppstore::Lexer lexer(query);

        std::vector<cppstore::Token> tokens = lexer.tokenize();

        printTokens(tokens);

        query.clear();
    }

    std::cout << "\nGoodbye!\n";

    return 0;
}
