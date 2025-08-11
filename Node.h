//
// Created by Bridger Hall on 2/14/25.
//

#ifndef NODE_H
#define NODE_H
#include <vector>
#include "Symbol.h"

class BlockNode;

//abstract base classes
class Node{
public:
    virtual ~Node();
    virtual void Interpret() = 0; //pure virtual
};

class ExpressionNode {
public:
    virtual int Evaluate() const = 0; //check if correct
    virtual ~ExpressionNode();
};

class IntegerNode : public ExpressionNode {
private:
    int value;
public:
    explicit IntegerNode(int val);
    virtual ~IntegerNode();
    virtual int Evaluate() const override;

};

class IdentifierNode : public ExpressionNode {
private:
    std::string mLabel;
    SymbolTableClass* mSymbolTable; //pointer to symbol table
public:
    IdentifierNode(std::string label, SymbolTableClass* symbolTable);
    void DeclareVariable();
    void SetValue(int val);
    int GetIndex();
    virtual int Evaluate() const override;
    virtual ~IdentifierNode();
};

class BinaryOperationNode : public ExpressionNode {
    protected:
    ExpressionNode* left;
    ExpressionNode* right;
public:
    BinaryOperationNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~BinaryOperationNode();
    virtual int Evaluate() const = 0; //not implemented?
};

class PlusNode : public BinaryOperationNode {
    public:
    //contruct and pull values from parent
    PlusNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~PlusNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class MinusNode : public BinaryOperationNode {
public:
    //contruct and pull values from parent
    MinusNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~MinusNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class TimesNode : public BinaryOperationNode {
public:
    //contruct and pull values from parent
    TimesNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~TimesNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class DivideNode : public BinaryOperationNode {
public:
    //contruct and pull values from parent
    DivideNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~DivideNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class LessNode : public BinaryOperationNode {
    public:
    LessNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~LessNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class LessEqualNode : public BinaryOperationNode {
public:
    LessEqualNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~LessEqualNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class GreaterNode : public BinaryOperationNode {
public:
    GreaterNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~GreaterNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class GreaterEqualNode : public BinaryOperationNode {
public:
    GreaterEqualNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~GreaterEqualNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class EqualNode : public BinaryOperationNode {
public:
    EqualNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~EqualNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class NotEqualNode : public BinaryOperationNode {
public:
    NotEqualNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~NotEqualNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class AndNode : public BinaryOperationNode {
public:
    AndNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~AndNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};

class OrNode : public BinaryOperationNode {
public:
    OrNode(ExpressionNode* left, ExpressionNode* right);
    virtual ~OrNode();
    virtual int Evaluate() const override;
    virtual void Interpret();
};



class StatementNode : public Node {
public:
    StatementNode();
    virtual ~StatementNode();
    // virtual void Interpret();
};

class DeclarationStatementNode : public StatementNode {
private:
    IdentifierNode* Identifier;
    
public:
    explicit DeclarationStatementNode(IdentifierNode* Identifier);
    virtual ~DeclarationStatementNode();
    virtual void Interpret();
};

class AssignmentStatementNode : public StatementNode {
private:
    IdentifierNode* Identifier;
    ExpressionNode* Expression;
public:
    AssignmentStatementNode(IdentifierNode* Identifier, ExpressionNode* Expression);
    virtual ~AssignmentStatementNode();
    virtual void Interpret();
};

class CoutStatementNode : public StatementNode {
private:
    ExpressionNode* Expression;
public:
    explicit CoutStatementNode(ExpressionNode* Expression);
    virtual ~CoutStatementNode();
    virtual void Interpret();
};

class IfStatementNode : public StatementNode {
private:
    ExpressionNode* mExpression;
    BlockNode* mBlock;
public:
    explicit IfStatementNode(ExpressionNode* expression, BlockNode* block);
    virtual ~IfStatementNode();
    virtual void Interpret();
};

class WhileStatementNode : public StatementNode {
private:
    ExpressionNode* mExpression;
    BlockNode* mBody;
public:
    explicit WhileStatementNode(ExpressionNode* expression, BlockNode* body);
    virtual ~WhileStatementNode();
    virtual void Interpret();
};

class RepeatStatementNode : public StatementNode {
private:
    ExpressionNode* mExpression;
    BlockNode* mBody;
public:
    explicit RepeatStatementNode(ExpressionNode* expression, BlockNode* body);
    virtual ~RepeatStatementNode();
    virtual void Interpret();
};

class StatementGroupNode : public Node {
private:
    std::vector<StatementNode*> statementGroups;
public:
    StatementGroupNode();
    void AddStatement(StatementNode* statement);
    virtual ~StatementGroupNode();
    virtual void Interpret();
};

class BlockNode : public Node {
    private:
    StatementGroupNode* statementGroup;
    public:
    BlockNode(StatementGroupNode* statementGroup);
    virtual ~BlockNode();
    virtual void Interpret();
};

//declare program node
class ProgramNode : public Node {
private:
    BlockNode* block;
public:
    explicit ProgramNode(BlockNode* block);
    virtual ~ProgramNode();
    virtual void Interpret();
};

//derived startnode
class StartNode : public Node {
private:
    ProgramNode* program; //pointer to a program node
public:
    explicit StartNode(ProgramNode* program);
    virtual ~StartNode();
    virtual void Interpret();

};



#endif //NODE_H
