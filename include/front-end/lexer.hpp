#ifndef CPPSTORE_LEXER_HPP
#define CPPSTORE_LEXER_HPP

#include <string>
#include <vector>
#include <cstddef>

#include "include/front-end/token.hpp"

namespace cppstore
{
    class Lexer
    {
        private:
        std::string source; // stores SQL cmd


        /*
        CREATE DATABASE
        my_db;
        position:
        C   R   E   A   T   E
        0   1   2   3   4   5

        line:
        CREATE DATABASE -> 1
        my_db; -> 2

        column: tracks column number
        */
        std::size_t position;
        std::size_t line;
        std::size_t column;
        
        char peek() const; // looks at the current character without moving the position forward.

        char advance(); // reads the current character and movers the postiton forward.

        void skip_white_space(); // skips spaces, tabs, and newlines

        Token scan_identifier(); // reads a word and determines whether it is a keyword or identifier.

        public:
        explicit Lexer(const std::string& source);
        std::vector<Token> tokenize(); // // is to process the entire SQL i/p and return a collection of tokens.
    };
} // namespace cppstore

#endif