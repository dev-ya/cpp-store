#include "front-end/token.hpp"

namespace cppstore
{
    std::string token_type_to_string(TokenType type)
    {
        switch (type)
        {
            case TokenType::CREATE: return "CREATE";
            
            case TokenType::DATABASE: return "DATABASE";
                
            case TokenType::IDENTIFIER: return "IDENTIFIER";

            case TokenType::SEMICOLON: return "SEMICOLON";

            case TokenType::END_OF_FILE: return "END_OF_FILE";
            
            case TokenType::INVALID: return "INVALID";
        }

        return "UNKNOWN";

    }

} //namespace cppstore