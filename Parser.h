/*
************************************************************
* File name: Parser.h
* Purpose:   Header file for the Parser component.
* Author:    Tracy Chesu
* Date:      April 08, 2025
************************************************************
*/

#ifndef COMPILERS_H_
#include "Compilers.h"
#endif

#ifndef READER_H_
#include "Reader.h"
#endif

#ifndef SCANNER_H_
#include "Scanner.h"
#endif

#ifndef PARSER_H_
#define PARSER_H_

/* Language-specific constants */
#define STR_LANGNAME "TS_CODE"
#define LANG_WRTE "Outln"
#define LANG_READ "Userin"
#define LANG_MAIN "main"

/* Global variables and prototypes */
static Token lookahead;
extern BufferPointer stringLiteralTable;
extern TS_num line;
extern Token tokenizer(void);
extern TS_alpha keywordTable[KWT_SIZE];

/* Keyword attribute constants */
enum KEYWORDS {
    NO_ATTR = -1,
    KW_alpha,   /* "alpha" */
    KW_public,  /* "public" */
    KW_main,    /* "main" */
    KW_outln,   /* "Outln" */
    KW_userin,  /* "Userin" */
    KW_class,   /* "class" */
    KW_int,     /* "int" */
    KW_num,     /* "num" */
    KW_if,      /* "if" */
    KW_else,    /* "else" */
    KW_while,   /* "while" */
    KW_return,  /* "return" */
    KW_end,     /* "end" */
    KW_Lnum     /* "Lnum" */
};

/* Number of BNF rules */
#define NUM_BNF_RULES 12

typedef struct parserData {
    TS_num parsHistogram[NUM_BNF_RULES];
} ParserData, * pParsData;

extern TS_num numParserErrors;
extern TS_num syntaxErrorNumber;
extern ParserData psData;

/* Declare BNFStrTable as extern */
extern TS_alpha BNFStrTable[NUM_BNF_RULES];

/* Function prototypes */
TS_void startParser();
TS_void matchToken(TS_num, TS_num);
TS_void syncErrorHandler(TS_num);
TS_void printError();
TS_void printBNFData(ParserData psData);

/* Extern declaration for mainParser */
extern TS_num mainParser(TS_num, TS_alpha*);

enum BNF_RULES {
    BNF_program,
    BNF_dataSession,
    BNF_optVarListDeclarations,
    BNF_codeSession,
    BNF_optionalStatements,
    BNF_statements,
    BNF_statementsPrime,
    BNF_statement,
    BNF_outputStatement,
    BNF_inputStatement,
    BNF_outputVariableList,
    BNF_comment
};

/* Non-terminal function declarations */
TS_void program();
TS_void comment();
TS_void dataSession();
TS_void optVarListDeclarations();
TS_void codeSession();
TS_void optionalStatements();
TS_void statements();
TS_void statementsPrime();
TS_void statement();
TS_void outputStatement();
TS_void outputVariableList();
TS_void inputStatement();

#endif