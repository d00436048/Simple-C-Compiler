#include "StateMachine.h"
#include "Debug.h"

StateMachineClass::StateMachineClass() {
	mCurrentState = START_STATE;


	// First, initialize all the mLegalMoves to CANTMOVE_STATE
	for (int i = 0; i < LAST_STATE; i++)
	{
		for (int j = 0; j < LAST_CHAR; j++)
		{
			mLegalMoves[i][j] = CANTMOVE_STATE;

		}
	}
	MSG("setting all moves to cant move state");


	// Then, reset the mLegalMoves that are legitimate

	//START TO ...
	mLegalMoves[START_STATE][DIGIT_CHAR] = INTEGER_STATE;
	mLegalMoves[START_STATE][PLUS_CHAR] = PLUS_STATE;  //SHOULD THIS BE INTEGER STATE
	mLegalMoves[START_STATE][EQUAL_CHAR] = ASSIGNMENT_STATE;
	mLegalMoves[START_STATE][LESS_CHAR] = LESS_STATE;
	mLegalMoves[START_STATE][EOF_CHAR] = EOF_STATE;
	mLegalMoves[START_STATE][SEMICOLON_CHAR] = SEMICOLON_STATE;
	mLegalMoves[START_STATE][LETTER_CHAR] = IDENTIFIER_STATE;
	mLegalMoves[START_STATE][LCURLY_CHAR] = LCURLY_STATE;
	mLegalMoves[START_STATE][RCURLY_CHAR] =	RCURLY_STATE;
	mLegalMoves[START_STATE][LPAREN_CHAR] = LPAREN_STATE;
	mLegalMoves[START_STATE][RPAREN_CHAR] = RPAREN_STATE;
	mLegalMoves[START_STATE][WHITESPACE_CHAR] = START_STATE;
	mLegalMoves[START_STATE][RETURN_CHAR] = START_STATE;
	mLegalMoves[START_STATE][FWDSLASH_CHAR] = DIVIDE_STATE; //COMMENT STATE
	mLegalMoves[START_STATE][STAR_CHAR] = TIMES_STATE;
	mLegalMoves[START_STATE][AND_CHAR] = INTERMEDIATE_AND_STATE;
	mLegalMoves[START_STATE][OR_CHAR] = INTERMEDIATE_OR_STATE;
	mLegalMoves[START_STATE][NOT_EQUAL_CHAR] = INTERMEDIATE_NOT_EQUAL_STATE;
	mLegalMoves[START_STATE][GREATER_CHAR] = GREATER_STATE;


	//NONSTART TO ...
	mLegalMoves[INTEGER_STATE][DIGIT_CHAR] = INTEGER_STATE;
	mLegalMoves[LESS_STATE][LESS_CHAR] = INSERTION_STATE;
	mLegalMoves[LESS_STATE][EQUAL_CHAR] = LESSEQUAL_STATE;
	mLegalMoves[IDENTIFIER_STATE][LETTER_CHAR] = IDENTIFIER_STATE;
	mLegalMoves[IDENTIFIER_STATE][DIGIT_CHAR] = IDENTIFIER_STATE;
	mLegalMoves[INTERMEDIATE_AND_STATE][AND_CHAR] = AND_STATE;
	mLegalMoves[INTERMEDIATE_OR_STATE][OR_CHAR] = OR_STATE;
	mLegalMoves[ASSIGNMENT_STATE][EQUAL_CHAR] = EQUAL_STATE;
	mLegalMoves[INTERMEDIATE_NOT_EQUAL_STATE][EQUAL_CHAR] = NOT_EQUAL_STATE;
	mLegalMoves[GREATER_STATE][EQUAL_CHAR] = GREATER_EQUAL_STATE;


	//MLCOMMENT
	mLegalMoves[DIVIDE_STATE][STAR_CHAR] = MLCOMMENT_STATE; //COMMENT STATE
	mLegalMoves[DIVIDE_STATE][FWDSLASH_CHAR] = SLCOMMENT_STATE;
	mLegalMoves[MLCOMMENT_STATE][STAR_CHAR] = TIMES_STATE;
	// mLegalMoves[MLCOMMENT_STATE][LETTER_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][DIGIT_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][SEMICOLON_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][LESS_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][RPAREN_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][LPAREN_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][RCURLY_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][LCURLY_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][RETURN_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][PLUS_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][WHITESPACE_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[MLCOMMENT_STATE][EQUAL_CHAR] = MLCOMMENT_STATE;
	mLegalMoves[MLCOMMENT_STATE][STAR_CHAR] = TIMES_STATE;
	// mLegalMoves[SLCOMMENT_STATE][LETTER_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][DIGIT_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][SEMICOLON_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][LESS_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][RPAREN_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][LPAREN_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][RCURLY_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][LCURLY_CHAR] = SLCOMMENT_STATE;
	mLegalMoves[SLCOMMENT_STATE][RETURN_CHAR] = START_STATE;
	// mLegalMoves[SLCOMMENT_STATE][PLUS_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][WHITESPACE_CHAR] = SLCOMMENT_STATE;
	// mLegalMoves[SLCOMMENT_STATE][EQUAL_CHAR] = SLCOMMENT_STATE;
	mLegalMoves[TIMES_STATE][FWDSLASH_CHAR] = START_STATE;
	// mLegalMoves[TIMES_STATE][LETTER_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][DIGIT_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][SEMICOLON_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][LESS_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][RPAREN_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][LPAREN_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][RETURN_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][RCURLY_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][LCURLY_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][PLUS_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][WHITESPACE_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][STAR_CHAR] = STAR_STATE; //support powers
	// mLegalMoves[TIMES_STATE][EQUAL_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][AND_CHAR] = MLCOMMENT_STATE;
	// mLegalMoves[TIMES_STATE][OR_CHAR] = MLCOMMENT_STATE;
	mLegalMoves[MLCOMMENT_STATE][EOF_CHAR] = EOF_STATE;
	mLegalMoves[SLCOMMENT_STATE][EOF_CHAR] = EOF_STATE;

	MSG("Looping through states in line_comment_state so that any char is allowed");
	for (int i = 0; i < LAST_CHAR; i++) {
		if (i != RETURN_CHAR) {
			mLegalMoves[SLCOMMENT_STATE][i] = SLCOMMENT_STATE;
		}

	}
	mLegalMoves[SLCOMMENT_STATE][RETURN_CHAR] = START_STATE;
	mLegalMoves[SLCOMMENT_STATE][EOF_CHAR] = START_STATE;
	MSG("Looping through states in block_comment_state so that any char is allowed")
	for (int i=0; i < LAST_CHAR; i++) {
		mLegalMoves[MLCOMMENT_STATE][i] = MLCOMMENT_STATE;
	}

	//change commments to allow multiplication

//might need to add more return and EOF char states



	//INIT ALL VALL OF MCORROSPONSINDTOKENTYPES
	for (int i = 0; i < LAST_STATE; i++) {
		mCorrespondingTokenTypes[i] = BAD_TOKEN;
	}
	//INIT McORROSOPONDINGTOKENTPES
	mCorrespondingTokenTypes[IDENTIFIER_STATE] = IDENTIFIER_TOKEN;
	mCorrespondingTokenTypes[INTEGER_STATE] = INTEGER_TOKEN;
	mCorrespondingTokenTypes[LPAREN_STATE] = LPAREN_TOKEN;
	mCorrespondingTokenTypes[RPAREN_STATE] = RPAREN_TOKEN;
	mCorrespondingTokenTypes[LCURLY_STATE] = LCURLY_TOKEN;
	mCorrespondingTokenTypes[RCURLY_STATE] = RCURLY_TOKEN;
	mCorrespondingTokenTypes[ASSIGNMENT_STATE] = ASSIGNMENT_TOKEN;
	mCorrespondingTokenTypes[SEMICOLON_STATE] = SEMICOLON_TOKEN;
	mCorrespondingTokenTypes[LESS_STATE] = LESS_TOKEN;
	mCorrespondingTokenTypes[LESSEQUAL_STATE] = LESSEQUAL_TOKEN;
	mCorrespondingTokenTypes[INSERTION_STATE] = INSERTION_TOKEN;
	mCorrespondingTokenTypes[PLUS_STATE] = PLUS_TOKEN;
	mCorrespondingTokenTypes[AND_STATE] = AND_TOKEN;
	mCorrespondingTokenTypes[TIMES_STATE] = TIMES_TOKEN;
	mCorrespondingTokenTypes[DIVIDE_STATE] = DIVIDE_TOKEN;
	mCorrespondingTokenTypes[OR_STATE] = OR_TOKEN;
	mCorrespondingTokenTypes[EQUAL_STATE] = EQUAL_TOKEN;
	mCorrespondingTokenTypes[NOT_EQUAL_STATE] = NOT_EQUAL_TOKEN;
	mCorrespondingTokenTypes[GREATER_STATE] = GREATER_TOKEN;
	mCorrespondingTokenTypes[GREATER_EQUAL_STATE] = GREATEREQUAL_TOKEN;
	mCorrespondingTokenTypes[EOF_STATE] = EOF_TOKEN;
}


//enum CharacterType {
//	, , WHITESPACE_CHAR, , BAD_CHAR, ,
//	 LAST_CHAR
//};

MachineState StateMachineClass::UpdateState(char currentCharacter, TokenType & previousTokenType) {
	// convert the input character into an input character type
	CharacterType charType = BAD_CHAR;

	if (isdigit(currentCharacter))
		charType = DIGIT_CHAR;
	else if (isalpha(currentCharacter))
		charType = LETTER_CHAR;
	else if (currentCharacter == '\n')
		charType = RETURN_CHAR;
	else if (isspace(currentCharacter))
		charType = WHITESPACE_CHAR;
	else if (currentCharacter == '+')
		charType = PLUS_CHAR;
	else if (currentCharacter == EOF)
		charType = EOF_CHAR;
	else if (currentCharacter == '<')
		charType = LESS_CHAR;
	else if (currentCharacter == '=')
		charType = EQUAL_CHAR;
	else if (currentCharacter == '&')
		charType = AND_CHAR;
	else if (currentCharacter == '|')
		charType = OR_CHAR;
	else if (currentCharacter == '(')
		charType = LPAREN_CHAR;
	else if (currentCharacter == ')')
		charType = RPAREN_CHAR;
	else if (currentCharacter == '{')
		charType = LCURLY_CHAR;
	else if (currentCharacter == '}')
		charType = RCURLY_CHAR;
	else if (currentCharacter == ';')
		charType = SEMICOLON_CHAR;
	else if (currentCharacter == '/')
		charType = FWDSLASH_CHAR;
	else if (currentCharacter == '*')
		charType = STAR_CHAR;
	else if (currentCharacter == '!')
		charType = NOT_EQUAL_CHAR;
	else if (currentCharacter == '>')
		charType = GREATER_CHAR;

	// Set previousTokenType before updating the current state
	previousTokenType = mCorrespondingTokenTypes[mCurrentState]; //need more code?
	mCurrentState = mLegalMoves[mCurrentState][charType];
	MSG("end of statemachine, current state = " << mCurrentState << "current char = " << currentCharacter);


	// Return the new state
	return mCurrentState;
}