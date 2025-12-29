/*
************************************************************
* File name: scanner.h
* Purpose:   Header file for the Scanner component.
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
#define SCANNER_H_

#ifndef NULL
#include <_null.h>
#endif

/* Constants */
#define VID_LEN  50
#define ERR_LEN  40
#define NUM_LEN   5
#define RTE_CODE  1

#define NUM_TOKENS 33



enum TOKENS {
    ERR_T, MNID_T, INL_T, STR_T, LPR_T, RPR_T, LBR_T, RBR_T,
    KW_T, EOS_T, RTE_T, SEOF_T, CMT_T, GTT_T, LST_T, ASS_OP_T,
    ADD_OP_T, SUB_OP_T, MUL_OP_T, DIV_OP_T, COM_T, COL_T, EXL_T,
    UPP_T, LSB_T, RSB_T, BAR_T, UNK_T, CMT2_T, DUMMY_T, ID_T,
    PIPE_T, FPL_T  /* New token for floating-point literals */
};

/* Token name table */
extern TS_alpha tokenStrTable[NUM_TOKENS];

typedef enum ArithmeticOperators { OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_POW } AriOperator;
typedef enum RelationalOperators { OP_EQ, OP_NE, OP_GT, OP_LT, OP_GE, OP_LE } RelOperator;
typedef enum LogicalOperators { OP_AND, OP_OR, OP_NOT, OP_XOR, OP_NOR } LogOperator;
typedef enum SourceEndOfFile { SEOF_0, SEOF_255 } EofOperator;

typedef union TokenAttribute {
    TS_num codeType;
    AriOperator arithmeticOperator;
    RelOperator relationalOperator;
    LogOperator logicalOperator;
    EofOperator seofType;
    TS_num intValue;
    TS_num keywordIndex;
    TS_num contentString;
    TS_float floatValue; /* Used for FPL_T */
    TS_char idLexeme[VID_LEN + 1];
    TS_char errLexeme[ERR_LEN + 1];
} TokenAttribute;

typedef struct Token {
    TS_num code;
    TokenAttribute attribute;
} Token;

typedef struct scannerData {
    TS_num scanHistogram[NUM_TOKENS];
} ScannerData, * pScanData;

/* Fixed lexeme classes */
#define EOS_CHR '\0'
#define EOF_CHR 0xFF
#define UND_CHR '_'
#define AMP_CHR '&'
#define QUT_CHR '"'
#define TAB_CHR '\t'
#define SPC_CHR ' '
#define NWL_CHR '\n'
#define SCL_CHR ';'
#define LPR_CHR '('
#define RPR_CHR ')'
#define LBR_CHR '{'
#define RBR_CHR '}'
#define GTT_CHR '>'
#define LST_CHR '<'
#define BAR_CHR '-'
#define UPP_CHR '^'
#define EXL_CHR '!'
#define CME_CHR ','
#define ASS_CHR '='
#define ADD_CHR '+'
#define SUB_CHR '-'
#define MUL_CHR '*'
#define DIV_CHR '/'
#define COL_CHR ':'
#define PIPE_CHR '|'
#define LSB_CHR '['
#define RSB_CHR ']'
#define DOT_CHR '.' /* For floating-point numbers */

#define ESNR 8
#define ESWR 9
#define FS 10

#define NUM_STATES 12
#define CHAR_CLASSES 9

//static TS_num transitionTable[NUM_STATES][CHAR_CLASSES] = {
  //  { 1, 2, ESNR, ESNR, 4, ESWR, 6, ESNR, 8 }, /* Start: added DOT_CHR */
  //  { 1, 1, 1, 2, 3, 3, 3, 3, 3 },           /* Identifier */
  //  { FS, FS, FS, FS, FS, FS, FS, FS, 9 },    /* Integer -> decimal */
  //  { FS, FS, FS, FS, FS, FS, FS, FS, FS },   /* Identifier final */
  //  { 4, 4, 4, 4, 5, ESWR, 4, 4, 4 },       /* String */
  //  { FS, FS, FS, FS, FS, FS, FS, FS, FS },   /* String final */
  //  { 6, 6, 6, 6, 6, ESWR, 7, 6, 6 },       /* Comment */
  //  { FS, FS, FS, FS, FS, FS, FS, FS, FS },   /* Comment final */
  //  { ESNR, 9, ESNR, ESNR, ESNR, ESNR, ESNR, ESNR, ESNR }, /* Decimal point */
  //  { FS, 10, FS, FS, FS, FS, FS, FS, FS },  /* Float digits */
  //  { FS, FS, FS, FS, FS, FS, FS, FS, FS }   /* Float final */
//};

//new

static TS_num transitionTable[NUM_STATES][CHAR_CLASSES] = {
    { 1, 2, ESNR, ESNR, 4, ESWR, 6, ESNR, 8 }, /* Start */
    { 1, 1, 1, 2, 3, 3, 3, 3, 3 },           /* Identifier */
    { 11, 2, 11, 11, 11, 11, 11, 11, 9 },    /* Integer: Changed FS to 11 */
    { FS, FS, FS, FS, FS, FS, FS, FS, FS },   /* Identifier final */
    { 4, 4, 4, 4, 5, ESWR, 4, 4, 4 },       /* String */
    { FS, FS, FS, FS, FS, FS, FS, FS, FS },   /* String final */
    { 6, 6, 6, 6, 6, ESWR, 7, 6, 6 },       /* Comment */
    { FS, FS, FS, FS, FS, FS, FS, FS, FS },   /* Comment final */
    { ESNR, 9, ESNR, ESNR, ESNR, ESNR, ESNR, ESNR, ESNR }, /* Decimal point */
    { FS, 10, FS, FS, FS, FS, FS, FS, FS },  /* Float digits */
    { FS, FS, FS, FS, FS, FS, FS, FS, FS },  /* Float final */
    { FS, FS, FS, FS, FS, FS, FS, FS, FS }   /* Integer final (new state 11) */
};

#define NOFS 0
#define FSNR 1
#define FSWR 2

//static TS_num stateType[NUM_STATES] = { NOFS, NOFS, FSNR, FSWR, NOFS, FSNR, NOFS, FSNR, NOFS, NOFS, FSNR };
static TS_num stateType[NUM_STATES] = { NOFS, NOFS, NOFS, FSWR, NOFS, FSNR, NOFS, FSNR, NOFS, NOFS, FSNR, FSWR };
typedef Token(*PTR_ACCFUN)(TS_alpha lexeme);

Token funcSL(TS_alpha lexeme);
Token funcIL(TS_alpha lexeme);
Token funcID(TS_alpha lexeme);
Token funcCMT(TS_alpha lexeme);
Token funcKEY(TS_alpha lexeme);
Token funcErr(TS_alpha lexeme);
Token funcFPL(TS_alpha lexeme); /* New for floats */

/*static PTR_ACCFUN finalStateTable[NUM_STATES] = {
    NULL, NULL, funcIL, funcKEY, NULL, funcSL, NULL, funcCMT, funcErr, funcFPL, funcFPL
};*/

//new
static PTR_ACCFUN finalStateTable[NUM_STATES] = {
    NULL, NULL, funcIL, funcKEY, NULL, funcSL, NULL, funcCMT, funcErr, funcFPL, funcFPL, funcIL
};

#define KWT_SIZE 14

static TS_alpha keywordTable[KWT_SIZE] = {
    "alpha", "public", "main", "Outln", "Userin",
    "class", "int", "num", "if", "else", "while", "return", "end", "Lnum"
};

#define INDENT TAB_CHR

typedef struct languageAttributes {
    TS_char indentationCharType;
    TS_num indentationCurrentPos;
} LanguageAttributes;

TS_num numScannerErrors;
ScannerData scData;

Token tokenizer(TS_void);
TS_num startScanner(BufferPointer psc_buf);
TS_num nextState(TS_num state, TS_char c);
TS_num nextClass(TS_char c);

TS_void printToken(Token t);
TS_void printScannerData(ScannerData scData);

#endif