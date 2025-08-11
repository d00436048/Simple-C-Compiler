//
// Created by Bridger Hall on 2/25/25.
//

#include "Parser.h"
#include <iostream>
//
// Created by Bridger Hall on 2/25/25.
//

#include "Parser.h"
#include <iostream>

#include "Node.h"
#include "Scanner.h"
#include "Debug.h"

ParserClass::ParserClass(ScannerClass *scanner, SymbolTableClass *symbolTable) : mScanner(scanner), mSymbolTable(symbolTable){}

ParserClass::~ParserClass() {}


StartNode* ParserClass::Start() {
    MSG("1\n");
    ProgramNode *pn = Program();
    StartNode *sn = new StartNode(pn);
    // MSG("start node created: " << sn);
    // MSG("matched EOF TOKEN");
    Match(EOF_TOKEN);
    return sn;
}

TokenClass ParserClass::Match(TokenType expectedType) {
    TokenClass currentToken = mScanner->GetNextToken();
    if (currentToken.GetTokenType() != expectedType) {
        MSG("oh no someone done matched the wrong token type");
        MSG("Curr token: " << currentToken.GetTokenType() << " expected: " << expectedType);
        exit(1);
    }
    return currentToken;
}


ProgramNode *ParserClass::Program() {
    MSG("matched void TOKEN");
    Match(VOID_TOKEN);
    MSG("matched main TOKEN");
    Match(MAIN_TOKEN);
    MSG("matched lparen TOKEN");
    Match(LPAREN_TOKEN);
    MSG("matched rparen TOKEN");
    Match(RPAREN_TOKEN);
    BlockNode * block = Block();
    ProgramNode* pn = new ProgramNode(block);
    MSG("program node created: " << pn);
    return pn;
}

BlockNode* ParserClass::Block() {
    Match(LCURLY_TOKEN);
    MSG("matched LCURLY token");
    StatementGroupNode *statementGroup = StatementGroup();
    Match(RCURLY_TOKEN);
    MSG("matched RCURLY token");
    BlockNode * bn = new BlockNode(statementGroup);
    MSG("block node created: " << bn);
    return bn;
}

StatementGroupNode* ParserClass::StatementGroup() {
    StatementGroupNode *sgn = new StatementGroupNode();
    while (mScanner->PeekNextToken().GetTokenType() != RCURLY_TOKEN) {
        StatementNode *statement = Statement();
        if (statement) {
            sgn->AddStatement(statement);
        } else {
            break;
        }
    }
    return sgn;
}


StatementNode* ParserClass::Statement() {
    TokenType nt = mScanner->PeekNextToken().GetTokenType();

    switch (nt) {
        case INT_TOKEN:
            return DeclarationStatement();
        case IDENTIFIER_TOKEN:
            return AssignmentStatement();
        case COUT_TOKEN:
            return CoutStatement();
        case IF_TOKEN:
            return IfStatement();
        case WHILE_TOKEN:
            return WhileStatement();
        case REPEAT_TOKEN:
            return RepeatStatement();

        default:
            MSG("stmntnode can probably be default for peek = none");
        return nullptr;
    }
}
DeclarationStatementNode *ParserClass::DeclarationStatement() {
    Match(INT_TOKEN);
    IdentifierNode* idn = Identifier();
    Match(SEMICOLON_TOKEN);
    DeclarationStatementNode* dsn = new DeclarationStatementNode(idn);
    MSG("decleration statement node created: " << dsn);
    return dsn;
}

AssignmentStatementNode* ParserClass::AssignmentStatement() {
    IdentifierNode* idn = Identifier();
    MSG("matched assignment TOKEN");
    Match(ASSIGNMENT_TOKEN);
    ExpressionNode * exp_no = Expression();
    MSG("matched semicolon TOKEN");
    Match(SEMICOLON_TOKEN);
    AssignmentStatementNode* asn = new AssignmentStatementNode(idn, exp_no);
    MSG("assignment statement node created: " << asn);
    return asn;
}

CoutStatementNode* ParserClass::CoutStatement() {
    MSG("matched cout TOKEN");
    Match(COUT_TOKEN);
    MSG("matched insertion TOKEN");
    Match(INSERTION_TOKEN);
    ExpressionNode * exp_no = Expression();
    MSG("matched semicolon TOKEN");
    Match(SEMICOLON_TOKEN);
    CoutStatementNode* csn = new CoutStatementNode(exp_no);
    MSG("Cout statment node created: ");
    return csn;
}

StatementNode *ParserClass::IfStatement() {
    Match(IF_TOKEN);
    Match(LPAREN_TOKEN);
    ExpressionNode* condition = Expression();
    Match(RPAREN_TOKEN);
    BlockNode* block = Block();
    return new IfStatementNode(condition, block);
}

StatementNode *ParserClass::WhileStatement() {
    Match(WHILE_TOKEN);
    Match(LPAREN_TOKEN);
    ExpressionNode* condition = Expression();
    Match(RPAREN_TOKEN);
    BlockNode* body = Block();
    return new WhileStatementNode(condition, body);
}

StatementNode *ParserClass::RepeatStatement() {
    Match(REPEAT_TOKEN);
    Match(LPAREN_TOKEN);
    ExpressionNode* condition = Expression();
    Match(RPAREN_TOKEN);
    BlockNode* body = Block();
    return new RepeatStatementNode(condition, body);
}


ExpressionNode* ParserClass::Expression() {
    ExpressionNode* current = Or();
    return current;
}

ExpressionNode *ParserClass::Or() {
    ExpressionNode* left = And();
    while (mScanner->PeekNextToken().GetTokenType() == OR_TOKEN) {
        Match(OR_TOKEN);
        ExpressionNode* right = And();
        left = new OrNode(left, right);
    }
    return left;
}

ExpressionNode *ParserClass::And() {
    ExpressionNode* left = Relational();
    while (mScanner->PeekNextToken().GetTokenType() == AND_TOKEN) {
        Match(AND_TOKEN);
        ExpressionNode* right = Relational();
        left = new AndNode(left, right);
    }
    return left;
}


ExpressionNode* ParserClass::Relational() {
    ExpressionNode* current = PlusMinus();
    current = RelationalTail(current);
    return current;
}

ExpressionNode* ParserClass::RelationalTail(ExpressionNode* current) {
    TokenType nt = mScanner->PeekNextToken().GetTokenType();
    switch (nt) {
        case LESS_TOKEN:
            MSG("matched less TOKEN");
            Match(LESS_TOKEN);
            current = new LessNode(current, Relational());
            MSG("less node created: " << current);
            return current;
            //stuff
        case LESSEQUAL_TOKEN:
            MSG("matched less equal TOKEN");

            Match(LESSEQUAL_TOKEN);
            current = new LessEqualNode(current, Relational());
        MSG("less equal node created: " << current);
            return current;
        case GREATER_TOKEN:
            MSG("matched greater TOKEN");
            Match(GREATER_TOKEN);
            current = new GreaterNode(current, Relational());
            MSG("greater node created: " << current);
            return current;
        case GREATEREQUAL_TOKEN:
            MSG("matched greater equal TOKEN");
            Match(GREATEREQUAL_TOKEN);
            current = new GreaterEqualNode(current, Relational());
            MSG("greater equal node created: " << current);
            return current;
        case EQUAL_TOKEN:
            MSG("matched equal TOKEN");
            Match(EQUAL_TOKEN);
            current = new EqualNode(current, Relational());
            MSG("equal node created: " << current);
            return current;
        case NOT_EQUAL_TOKEN:
            MSG("matched not equal TOKEN");
            Match(NOT_EQUAL_TOKEN);
            current = new NotEqualNode(current, Relational());
            MSG("not equal node created: " << current);
            return current;
        default:
            return current;
    }
}


ExpressionNode* ParserClass::PlusMinus() {
    ExpressionNode * left = TimesDivide();

    while (true) {
        TokenType nt = mScanner->PeekNextToken().GetTokenType();
        if (nt == PLUS_TOKEN) {
            MSG("matched plus TOKEN");
            Match(PLUS_TOKEN);
            left = new PlusNode(left, TimesDivide());
            MSG("plus node created: " << current);
        }
        else if (nt == MINUS_TOKEN) {
            MSG("matched minus TOKEN");
            Match(MINUS_TOKEN);
            left = new MinusNode(left, TimesDivide());
            MSG("minus node created: " << current);
        } else {
            break;
        }
    }
    return left;
}

ExpressionNode* ParserClass::TimesDivide() {
    ExpressionNode* left = Factor();
    while (true) {
        TokenType nt = mScanner->PeekNextToken().GetTokenType();
        if (nt == TIMES_TOKEN) {
            MSG("matched times TOKEN");
            Match(TIMES_TOKEN);
            left = new TimesNode(left, Factor());
            MSG("times node created: " << left);
        } else if (nt == DIVIDE_TOKEN) {
            MSG("matched divide TOKEN");
            Match(DIVIDE_TOKEN);
            left = new DivideNode(left, Factor());
            MSG("divide node created: " << left);
        } else {
            break;
        }
    }
    return left;
}


ExpressionNode* ParserClass::Factor() {
    TokenType nt = mScanner->PeekNextToken().GetTokenType();
    switch (nt) {
        case IDENTIFIER_TOKEN: {
            IdentifierNode* id = Identifier();
            return id;
        }
        case INTEGER_TOKEN: {
            IntegerNode* in = Integer();
            return in;
        }
        case LPAREN_TOKEN: {
            MSG("matched lparen TOKEN");
            Match(LPAREN_TOKEN);
            MSG("matched rparen TOKEN");
            Match(RPAREN_TOKEN);
            ExpressionNode* en = Expression();
            return en;
        }
        default:
            MSG("unexpected token in Factor");
            return nullptr;
    }
}

IdentifierNode* ParserClass::Identifier() {
    MSG("matched identifier TOKEN");
    TokenClass token = Match(IDENTIFIER_TOKEN);
    IdentifierNode* id = new IdentifierNode(token.GetLexeme(), mSymbolTable);
    return id;
}

IntegerNode* ParserClass::Integer() {
    MSG("matched integer TOKEN");
    TokenClass token = Match(INTEGER_TOKEN);
    IntegerNode* inn = new IntegerNode(atoi(token.GetLexeme().c_str()));
    return inn;
}


