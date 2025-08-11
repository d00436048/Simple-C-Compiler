#include "Scanner.h"
#include <iostream>
#include "Debug.h"

ScannerClass::ScannerClass(const std::string& inputFileName) {
	mFin.open(inputFileName.c_str(), std::ios::binary);
	mLineNumber = 1;
	// std::cout << mLineNumber << std::endl;
	MSG(mLineNumber);
	// mLineNumber++;

	if (!mFin) {
		std::cerr << "Error: unable to open file" << inputFileName << std::endl;
	}
}

ScannerClass::~ScannerClass() {
	if (mFin) {
		mFin.close();
	}
}

TokenClass ScannerClass::GetNextToken() {
	StateMachineClass stateMachine;
	std::string lexeme;
	MachineState currentState = START_STATE;
	TokenType previousTokenType = BAD_TOKEN;

	//read char from file
	char currentChar;

	do {
		currentChar = mFin.get();

		if (currentChar == '\n' && peeking == false) {
			MSG(mLineNumber);
			mLineNumber++;
		}

		lexeme += currentChar;

		currentState = stateMachine.UpdateState(currentChar, previousTokenType);
		if (currentChar == '\n' && lexeme != "") {
			// Check if the lexeme is a valid token before clearing it
			if (previousTokenType != BAD_TOKEN) {
				lexeme.pop_back();  // Remove the '\n'
				mFin.unget();  // Put back the newline for future processing
				TokenClass tc(previousTokenType, lexeme);
				return tc;
			}
			lexeme = "";  // Reset after handling the token
		}
		if (currentState == START_STATE || currentState == EOF_STATE || currentState == MLCOMMENT_STATE || currentState == SLCOMMENT_STATE) {
			lexeme = "";
		}
		MSG("lexeme: " << lexeme);

		if (currentState == CANTMOVE_STATE && currentChar == '\n') {
			mLineNumber --;
		}

	} while (currentState != CANTMOVE_STATE);

	if (previousTokenType == BAD_TOKEN and (currentState != SLCOMMENT_STATE || currentState != MLCOMMENT_STATE)) {
		std::cerr << "Error bad token from lexeme " << lexeme;
		std::exit(1);
	}

	lexeme.pop_back();
	mFin.unget();

	TokenClass tc(previousTokenType, lexeme);
	return tc;
}

int ScannerClass::GetLineNumber() {
	return mLineNumber;
}

TokenClass ScannerClass::PeekNextToken() {
	set_peeking();
	const std::streampos filepos = mFin.tellg();
	const int lineNum = GetLineNumber();
	TokenClass tc = GetNextToken();
	if (!mFin) {
		mFin.clear();
	}
	mFin.seekg(filepos);
	mLineNumber = lineNum;
	set_peeking();
	return tc;
}

void ScannerClass::set_peeking() {
	if (peeking == false) {
		peeking = true;
	} else {
		peeking = false;
	}

}
