#include "Token.h"
#include "Debug.h"


TokenClass::TokenClass(TokenType type, const std::string& lexeme)
    : mType(type), mLexeme(lexeme) {
    MSG("TokenClass being called");

   
    // Check for reserved words:
    if (lexeme == "void")
        mType = VOID_TOKEN;
    else if (lexeme == "main")
        mType = MAIN_TOKEN;
    else if (lexeme == "int")
        mType = INT_TOKEN;
    else if (lexeme == "cout")
        mType = COUT_TOKEN;
    else if (lexeme == "if")
        mType = IF_TOKEN;
    else if (lexeme == "while")
        mType = WHILE_TOKEN;
    else if (lexeme == "or")
        mType = OR_TOKEN;
    else if (lexeme == "repeat")
         mType = REPEAT_TOKEN;
    // else if (lexeme == "for")
    //     mType = FOR_TOKEN;
}


std::ostream& operator<<(std::ostream& out, const TokenClass& tc)
{
    out << "[" << tc.GetTokenTypeName() << ": " << tc.GetLexeme() << "]";
    return out;
}