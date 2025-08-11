//
// Created by Bridger Hall on 2/25/25.
//

#ifndef PARSER_H
#define PARSER_H
#include "Node.h"
#include "Symbol.h"
#include "Scanner.h"

class ParserClass {
public:
    ParserClass(ScannerClass * sc, SymbolTableClass * stc);
    ~ParserClass();
    StartNode* Start();
    // void va_start()

private:
    ScannerClass * mScanner;
    SymbolTableClass * mSymbolTable;

    TokenClass Match(TokenType expectedType);

    ProgramNode *Program();
    BlockNode* Block();

    StatementGroupNode* StatementGroup();
    StatementNode* Statement(); //returns false?
    DeclarationStatementNode* DeclarationStatement(); //node category that they are
    AssignmentStatementNode* AssignmentStatement();
    CoutStatementNode* CoutStatement();
    ExpressionNode* Expression();
    ExpressionNode* Or();
    ExpressionNode* And();
    StatementNode* IfStatement();
    StatementNode* WhileStatement();
    StatementNode* RepeatStatement();

    ExpressionNode* Relational();
    ExpressionNode* RelationalTail(ExpressionNode* current);
    ExpressionNode* PlusMinus();
    ExpressionNode* TimesDivide();
    ExpressionNode* Factor();
    IdentifierNode* Identifier();
    IntegerNode* Integer();

};

#endif //PARSER_H
