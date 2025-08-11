#pragma once

#include <fstream>
#include <string>
#include "Token.h"
#include "StateMachine.h"
#include <vector>


class ScannerClass {
private:
	std::ifstream mFin;
	int mLineNumber;
	int prntln1 = 0;

	bool peeking = false;

	std::vector<int> printed_lines;

public:
	ScannerClass(const std::string& inputFileName);

	~ScannerClass();

	TokenClass GetNextToken();

	int GetLineNumber();

	TokenClass PeekNextToken();

	void set_peeking();

};

