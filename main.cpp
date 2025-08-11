// compiler 2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Scanner.h"
#include "Debug.h"
#include "Node.h"
#include "Parser.h"
#include "Symbol.h"

int main()


{
	MSG("Initializing ScannerClassobject");
	ScannerClass scanner("/Users/bridgerhall/Documents/compilers/parser nooutput/new_code.txt");
	TokenType tt;
	//tests for Node
	SymbolTableClass symbolTable;
	ParserClass parser_class(&scanner, &symbolTable);

	StartNode* startNode = parser_class.Start();
	startNode->Interpret();

	// Clean up the parse tree (important to prevent memory leaks)
	delete startNode;

	// int new_num = 9;
	//
	// ExpressionNode* left = new IntegerNode(9);
	// ExpressionNode* right = new IntegerNode(7);
	// ExpressionNode* sum = new PlusNode(left, right);
	//
	// IdentifierNode* id1 = new IdentifierNode("sum", &symbolTable);
	//
	// StatementNode* as = new AssignmentStatementNode(id1, sum);
	//
	// StatementGroupNode* sgn = new StatementGroupNode();
	// sgn->AddStatement(as);
	//
	// BlockNode* block = new BlockNode(sgn);
	//
	// ProgramNode* program = new ProgramNode(block);
	//
	// StartNode* start = new StartNode(program);
	//
	// delete start;

	// do {
	// 	MSG("Running get token");
	// 	TokenClass tc = scanner.GetNextToken();
	// 	std::cout << tc << std::endl;
	// 	tt = tc.GetTokenType();
	// } while (tt != EOF_TOKEN);
	return 0;
}













// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started:
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
