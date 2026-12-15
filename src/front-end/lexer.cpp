#include "front-end/lexer.hpp"

#include <cctype>
#include <algorithm>


/*
    How it works?
    >CREATE DATABASE my_db;

    1. `tokenize()` starts at position 0.
    2. it calls `skip_white_space()` to ignore spaces and newlines
    3. it sees `C`, which is a letter, so it calls `scan_identifier()`
    4. `scan_identifier()` reads `CREATE`
    5. it converts the word to uppercase for keyword comparison
    6. it recognizes `CREATE` and returns a `CREATE` token
    7. The lexer repeats this process for `DATABASE`
    8. it reads `my_db` and returns an `IDENTIFIER`
    9. it sees `;` and returns a `SEMICOLON`
    it reaches the end and appends END_OF_FILE.
*/

namespace cppstore
{
    Lexer::Lexer(const std::string &source)
        : source(source),
          position(0),
          line(1),
          column(1) {}

    char Lexer::peek() const
    {
        if (position >= source.length())
            return '\0';
        return source[position];
    }

    char Lexer::advance()
    {
        if (position >= source.length()) return '\0';

        char current = source[position++];

        if(current == '\n')
        {
            line++;
            column = 1;
        }
        else
        {
            column++;
        }

        return current;
    }

    void Lexer::skip_white_space()
    {
        while (std::isspace(static_cast<unsigned char> (peek())))
        {
            advance();
        }
        
    }

    Token Lexer::scan_identifier()
    {
        std::size_t start_position = position;
        std::size_t start_line = line;
        std::size_t start_column = column;

        while
        (
            std::isalnum(static_cast<unsigned char>(peek())) ||
            peek() == '_'
        )
        {
            advance();
        }

        std::string lexeme = source.substr(start_position, position - start_position);

        std::string uppercase = lexeme;

        std::transform(
            uppercase.begin(),
            uppercase.end(),
            uppercase.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(std::toupper(c));
            }
        );

        TokenType type = TokenType::IDENTIFIER;

        if(uppercase == "CREATE")
        {
            type = TokenType::CREATE;
        }
        else if(uppercase == "DATABASE")
        {
            type = TokenType::DATABASE;
        }

        return
        {
            type,
            lexeme,
            start_line,
            start_column
        };
        
    }

    std::vector<Token> Lexer::tokenize()
    {
        std::vector<Token> tokens;

        while (position < source.length())
        {
            skip_white_space();

            if(position >= source.length()) break;

            std::size_t start_line = line;
            std::size_t start_column = column;

            char current = peek();

            // Identifier or keyword
            if(std::isalpha(static_cast<unsigned char>(current)) || current == '_')
            {
                tokens.push_back(scan_identifier());
            }

            // Semicolon
            else if (current == ';')
            {
                advance();

                tokens.push_back({
                    TokenType::SEMICOLON,
                    ";",
                    start_line,
                    start_column
                });
            }

            //Invalid character
            else
            {
                std::string invalid(1, advance());
                tokens.push_back({
                    TokenType::INVALID,
                    invalid,
                    start_line,
                    start_column
                });
            }
        }

        tokens.push_back({
            TokenType::END_OF_FILE,
            "",
            line,
            column
        });
        
        return tokens;
    }

} // namespace cppstore