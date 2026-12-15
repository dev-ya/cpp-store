/* header guards
    - prevent the same header file from being included multiple times
*/

#ifndef CPPSTORE_TOKEN_HPP
#define CPPSTORE_TOKEN_HPP

#include <string>
#include <cstddef> // provides definations for fundamental types (size_t)

/* namespace for cppstore
    - cppstore::Token
    - cppstore::TokenType
*/
namespace cppstore
{
    enum class TokenType
    {
        CREATE,
        DATABASE,
        IDENTIFIER,
        SEMICOLON,
        END_OF_FILE,
        INVALID
    };

    struct Token
    {
        TokenType type; // stores category of the token.
        std::string lexeme; // stores the actual text extracted from the SQL query.
        
        /*
        line - stores the line number where the token appears.
        column - stores the column position where the token begins.
        userful for reporting syntax errors - to help debugginh
        */
        std::size_t line; 
        std::size_t column;
    };
    

    /* function
    accept: TokenType
    return: string
    */
    std::string token_type_to_string(TokenType type);
} // namespace cppstore


#endif