//
// Created by Bridger Hall on 2/14/25.
//

#include "Node.h"

#include <iostream>
#include <ostream>

#include "Debug.h"

Node::~Node() = default;

//start node construction
StartNode::StartNode(ProgramNode* programNode) : program(programNode) {
    MSG("making StartNode");
}

StartNode::~StartNode() {
    MSG("deleting startNode");
    delete program;
}

void StartNode::Interpret() {
    program->Interpret();
}

//program node
BlockNode::BlockNode(StatementGroupNode* statementGroup) : statementGroup(statementGroup) {
    MSG("making BlockNode");
}
BlockNode::~BlockNode() {
    MSG("deleting BlockNode");
    delete statementGroup;
}

void BlockNode::Interpret() {
    statementGroup->Interpret();
}



ProgramNode::ProgramNode(BlockNode *block) : block(block) {
    MSG("making ProgramNode");
}
ProgramNode::~ProgramNode() {
    MSG("deleting ProgramNode");
    delete block;
} //free the block

void ProgramNode::Interpret() {
    block->Interpret();
}


StatementGroupNode::StatementGroupNode() {
    MSG("making declerationstatttementnode");
};

void StatementGroupNode::AddStatement(StatementNode *statement) {
    statementGroups.push_back(statement);
}

StatementGroupNode::~StatementGroupNode() {
    for (int i = 0; i < statementGroups.size(); i++) {
        MSG("deleting Statementgroup nodes ie identifier decleartion etc");
        delete statementGroups[i]; //need to use StatementNodes destructor?
    };
}

void StatementGroupNode::Interpret() {
    for (size_t i = 0; i < statementGroups.size(); i++) {
        statementGroups[i]->Interpret();
    }
}


StatementNode::StatementNode() {
    MSG("making StatementNode");
}
;
StatementNode::~StatementNode() = default;



CoutStatementNode::CoutStatementNode(ExpressionNode* Expression) : Expression(Expression) {}

void CoutStatementNode::Interpret() {
    int exp = Expression->Evaluate();
    std::cout << exp << " " << std::endl; //if need to not do newlines
}

CoutStatementNode::~CoutStatementNode() = default;

IfStatementNode::IfStatementNode(ExpressionNode* expression, BlockNode* block) : mExpression(expression), mBlock(block) {}

void IfStatementNode::Interpret() {
    if (mExpression->Evaluate() != 0) {
        mBlock->Interpret();
    }
}
IfStatementNode::~IfStatementNode() = default;

WhileStatementNode::WhileStatementNode(ExpressionNode* expression, BlockNode* body) : mExpression(expression), mBody(body) {}

void WhileStatementNode::Interpret() {
    while (mExpression->Evaluate() != 0) {
        mBody->Interpret();
    }
}

WhileStatementNode::~WhileStatementNode() = default;

RepeatStatementNode::RepeatStatementNode(ExpressionNode* expression, BlockNode* body) : mExpression(expression), mBody(body) {}

void RepeatStatementNode::Interpret() {
    for (int i = 0; i < mExpression->Evaluate(); i++) {
        mBody->Interpret();
    }
}

RepeatStatementNode::~RepeatStatementNode() = default;


DeclarationStatementNode::DeclarationStatementNode(IdentifierNode *Identifier) : Identifier(Identifier) {
    MSG("making declerationstatttementnode");
}
DeclarationStatementNode::~DeclarationStatementNode() {
    MSG("deleting DeclerationStatementNode");
    delete Identifier;
}

void DeclarationStatementNode::Interpret() {

    mScanner getnext token if ===:
    declear varible
    assignment staetment
    else;
    Identifier->DeclareVariable();
}


AssignmentStatementNode::AssignmentStatementNode(IdentifierNode* Identifier, ExpressionNode* Expression)
    : Identifier(Identifier), Expression(Expression) {
    MSG("making assignemntstatementnode");

}

AssignmentStatementNode::~AssignmentStatementNode() {
    MSG("deleting AssignmentStatementNode");
    delete Identifier;
    delete Expression;
}

void AssignmentStatementNode::Interpret() {
    Identifier->SetValue(Expression->Evaluate());
}


ExpressionNode::~ExpressionNode() = default;

IntegerNode::IntegerNode(int val) {
    value = val;
}

int IntegerNode::Evaluate() const{
    return value;
}

IntegerNode::~IntegerNode() = default;



// need help
IdentifierNode::IdentifierNode(const std::string label, SymbolTableClass *symbolTable) : mLabel(label), mSymbolTable(symbolTable) {
    MSG("making IdentifierNode");
}

void IdentifierNode::DeclareVariable() {
    mSymbolTable->AddEntry(mLabel); //arrow is . for pointers to objects
}

void IdentifierNode::SetValue(int val) {
    mSymbolTable->SetValue(mLabel, val);
}

int IdentifierNode::GetIndex() {
    return mSymbolTable->GetIndex(mLabel);
}

int IdentifierNode::Evaluate() const{
    return mSymbolTable->GetValue(mLabel);
}

IdentifierNode::~IdentifierNode() {
    MSG("deleting IdentifierNode");
}

BinaryOperationNode::BinaryOperationNode(ExpressionNode* left, ExpressionNode* right)  : left(left), right(right) {
    MSG("making binaryoperationnode");
}

BinaryOperationNode::~BinaryOperationNode() {
    MSG("deleting BinaryOperation Node");
    delete left;
    delete right;
}

PlusNode::PlusNode(ExpressionNode* left, ExpressionNode* right) : BinaryOperationNode(left, right) {}

int PlusNode::Evaluate() const{
    return left->Evaluate() + right->Evaluate(); //correct?
}

PlusNode::~PlusNode() = default;

void PlusNode::Interpret() {
    Evaluate();
}


MinusNode::MinusNode(ExpressionNode* left, ExpressionNode* right) : BinaryOperationNode(left, right) {}

int MinusNode::Evaluate() const{
    return left->Evaluate() - right->Evaluate(); //correct?
}

MinusNode::~MinusNode() = default;

void MinusNode::Interpret() {
    Evaluate();
}


TimesNode::TimesNode(ExpressionNode* left, ExpressionNode* right) : BinaryOperationNode(left, right) {}

int TimesNode::Evaluate() const{
    return left->Evaluate() * right->Evaluate(); //correct?
}

TimesNode::~TimesNode() = default;

void TimesNode::Interpret() {
    Evaluate();
}


DivideNode::DivideNode(ExpressionNode* left, ExpressionNode* right) : BinaryOperationNode(left, right) {
}

int DivideNode::Evaluate() const{
    if (right->Evaluate() == 0){
        MSG("dividenode: divisor == 0\n");
        MSG("divide node: divisor == 0\n");
        return 0;
    };
    return left->Evaluate() / right->Evaluate(); //correct?
}

DivideNode::~DivideNode() = default;

void DivideNode::Interpret() {
    Evaluate();
}

LessNode::LessNode(ExpressionNode *left, ExpressionNode *right) : BinaryOperationNode(left, right){}

int LessNode::Evaluate() const{
    return left->Evaluate() < right->Evaluate() ? 1 : 0;
}

LessNode::~LessNode() = default;

void LessNode::Interpret() {
    Evaluate();
}

LessEqualNode::LessEqualNode(ExpressionNode *left, ExpressionNode *right) : BinaryOperationNode(left, right){}

int LessEqualNode::Evaluate() const{
    return left->Evaluate() <= right->Evaluate() ? 1 : 0;
}

LessEqualNode::~LessEqualNode() = default;

void LessEqualNode::Interpret() {
    Evaluate();
}

GreaterNode::GreaterNode(ExpressionNode *left, ExpressionNode *right) : BinaryOperationNode(left, right){}

int GreaterNode::Evaluate() const{
    return left->Evaluate() > right->Evaluate() ? 1 : 0;
}

GreaterNode::~GreaterNode() = default;

void GreaterNode::Interpret() {
    Evaluate();
}


GreaterEqualNode::GreaterEqualNode(ExpressionNode *left, ExpressionNode *right) : BinaryOperationNode(left, right){}

int GreaterEqualNode::Evaluate() const{
    return left->Evaluate() >= right->Evaluate() ? 1 : 0;
}

GreaterEqualNode::~GreaterEqualNode() = default;

void GreaterEqualNode::Interpret() {
    Evaluate();
}

EqualNode::EqualNode(ExpressionNode *left, ExpressionNode *right) : BinaryOperationNode(left, right){}

int EqualNode::Evaluate() const{
    return left->Evaluate() == right->Evaluate() ? 1 : 0;
}

EqualNode::~EqualNode() = default;

void EqualNode::Interpret() {
    Evaluate();
}


NotEqualNode::NotEqualNode(ExpressionNode *left, ExpressionNode *right) : BinaryOperationNode(left, right){}

int NotEqualNode::Evaluate() const{
    return left->Evaluate() != right->Evaluate() ? 1 : 0;
}

NotEqualNode::~NotEqualNode() = default;

void NotEqualNode::Interpret() {
    Evaluate();
}

AndNode::AndNode(ExpressionNode *left, ExpressionNode *right) : BinaryOperationNode(left, right){}

int AndNode::Evaluate() const{
    if (left->Evaluate() != false && right->Evaluate() != false) {
        return 1;
    } else {
        return 0;
    }
}

AndNode::~AndNode() = default;

void AndNode::Interpret() {
    Evaluate();
}

OrNode::OrNode(ExpressionNode *left, ExpressionNode *right) : BinaryOperationNode(left, right){}

int OrNode::Evaluate() const{
    if (left->Evaluate() != false || right->Evaluate() != false) {
        return 1;
    } else {
        return 0;
    }
}

OrNode::~OrNode() = default;

void OrNode::Interpret() {
    Evaluate();
}





