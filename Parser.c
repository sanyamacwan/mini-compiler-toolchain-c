/*
************************************************************
* File name: Parser.c
* Purpose:   Implementation of the Parser component.
* Author:    Tracy Chesu
* Date:      April 08, 2025
************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#ifndef COMPILERS_H_
#include "Compilers.h"
#endif

#ifndef PARSER_H_
#include "Parser.h"
#endif

/* Global definitions */
ParserData psData;
TS_num syntaxErrorNumber = 0;
TS_num numParserErrors = 0;

/* External dependencies */
extern Token tokenizer(void);
extern TS_alpha keywordTable[KWT_SIZE];

/* Define BNFStrTable */
TS_alpha BNFStrTable[NUM_BNF_RULES] = {
    "BNF_program",
    "BNF_dataSession",
    "BNF_optVarListDeclarations",
    "BNF_codeSession",
    "BNF_optionalStatements",
    "BNF_statements",
    "BNF_statementsPrime",
    "BNF_statement",
    "BNF_outputStatement",
    "BNF_inputStatement",
    "BNF_outputVariableList",
    "BNF_comment"
};

/* Rest of parser.c remains unchanged */
TS_void startParser() {
    TS_num i;
    for (i = 0; i < NUM_BNF_RULES; i++) {
        psData.parsHistogram[i] = 0;
    }
    lookahead = tokenizer();
    while (lookahead.code == ID_T && strncmp(lookahead.attribute.idLexeme, "||", 2) == 0) {
        comment();
        lookahead = tokenizer();
    }
    if (lookahead.code != SEOF_T) {
        program();
    }
    while (lookahead.code == ID_T && strncmp(lookahead.attribute.idLexeme, "||", 2) == 0) {
        comment();
        lookahead = tokenizer();
    }
    matchToken(SEOF_T, NO_ATTR);
    printf("%s: Source file parsed\n", STR_LANGNAME);
}

TS_void matchToken(TS_num tokenCode, TS_num tokenAttribute) {
    TS_num matchFlag = 1;
    while (lookahead.code == ID_T && strncmp(lookahead.attribute.idLexeme, "||", 2) == 0) {
        comment();
        lookahead = tokenizer();
    }
    switch (lookahead.code) {
    case KW_T:
        if (lookahead.attribute.codeType != tokenAttribute)
            matchFlag = 0;
        break;
    default:
        if (lookahead.code != tokenCode)
            matchFlag = 0;
    }
    if (matchFlag) {
        if (lookahead.code == SEOF_T)
            return;
        lookahead = tokenizer();
        if (lookahead.code == ERR_T) {
            printError();
            numParserErrors++;
            lookahead = tokenizer();
            syntaxErrorNumber++;
        }
    }
    else {
        syncErrorHandler(tokenCode);
        numParserErrors++;
    }
}

TS_void syncErrorHandler(TS_num syncTokenCode) {
    printError();
    syntaxErrorNumber++;
    while (lookahead.code != syncTokenCode && lookahead.code != SEOF_T) {
        if (lookahead.code == ID_T && strncmp(lookahead.attribute.idLexeme, "||", 2) == 0) {
            comment();
        }
        lookahead = tokenizer();
    }
    if (lookahead.code == syncTokenCode && lookahead.code != SEOF_T) {
        lookahead = tokenizer();
    }
}

TS_void printError() {
    Token t = lookahead;
    printf("%s: Syntax error:  Line: %3d\n", STR_LANGNAME, line);
    printf("*****  Token code: %3d Attribute: ", t.code);
    switch (t.code) {
    case ERR_T:
        printf("*ERROR*: %s\n", t.attribute.errLexeme);
        break;
    case SEOF_T:
        printf("SEOF_T\n");
        break;
    case MNID_T:
        printf("MNID_T: %s\n", t.attribute.idLexeme);
        break;
    case STR_T:
        printf("STR_T: %s\n", readerGetContent(stringLiteralTable, t.attribute.contentString));
        break;
    case KW_T:
        printf("KW_T: %s\n", keywordTable[t.attribute.codeType]);
        break;
    case INL_T:
        printf("INL_T: %d\n", t.attribute.intValue);
        break;
    case FPL_T:
        printf("FPL_T: %f\n", t.attribute.floatValue);
        break;
    case LPR_T:
        printf("LPR_T\n");
        break;
    case RPR_T:
        printf("RPR_T\n");
        break;
    case LBR_T:
        printf("LBR_T\n");
        break;
    case RBR_T:
        printf("RBR_T\n");
        break;
    case EOS_T:
        printf("EOS_T\n");
        break;
    case ID_T:
        printf("ID_T: %s\n", t.attribute.idLexeme);
        break;
    default:
        printf("%s: Scanner error: invalid token code: %d\n", STR_LANGNAME, t.code);
    }
}

TS_void comment() {
    psData.parsHistogram[BNF_comment]++;
    if (lookahead.code == ID_T && strncmp(lookahead.attribute.idLexeme, "||", 2) == 0) {
        printf("%s: Comment parsed: %s\n", STR_LANGNAME, lookahead.attribute.idLexeme);
    }
}

TS_void program() {
    psData.parsHistogram[BNF_program]++;
    matchToken(KW_T, KW_main);
    matchToken(LPR_T, NO_ATTR);
    matchToken(RPR_T, NO_ATTR);
    matchToken(LBR_T, NO_ATTR);
    dataSession();
    codeSession();
    matchToken(RBR_T, NO_ATTR);
    printf("%s: Program parsed\n", STR_LANGNAME);
}

TS_void dataSession() {
    psData.parsHistogram[BNF_dataSession]++;
    matchToken(KW_T, KW_alpha);
    matchToken(LBR_T, NO_ATTR);
    optVarListDeclarations();
    matchToken(RBR_T, NO_ATTR);
    printf("%s: Data Session parsed\n", STR_LANGNAME);
}

TS_void optVarListDeclarations() {
    psData.parsHistogram[BNF_optVarListDeclarations]++;
    while (lookahead.code == KW_T &&
        (lookahead.attribute.codeType == KW_num || lookahead.attribute.codeType == KW_Lnum)) {
        matchToken(KW_T, lookahead.attribute.codeType); /* num or Lnum */
        matchToken(ID_T, NO_ATTR); /* Variable name */
        matchToken(ASS_OP_T, NO_ATTR); /* = */
        if (lookahead.code == INL_T || lookahead.code == FPL_T) {
            lookahead = tokenizer(); /* Consume number */
        }
        else {
            printError();
            syncErrorHandler(EOS_T);
        }
        matchToken(EOS_T, NO_ATTR); /* ; */
    }
    printf("%s: Optional Variable List Declarations parsed\n", STR_LANGNAME);
}

TS_void codeSession() {
    psData.parsHistogram[BNF_codeSession]++;
    matchToken(KW_T, KW_public);
    matchToken(LBR_T, NO_ATTR);
    optionalStatements();
    matchToken(RBR_T, NO_ATTR);
    printf("%s: Code Session parsed\n", STR_LANGNAME);
}

TS_void optionalStatements() {
    psData.parsHistogram[BNF_optionalStatements]++;
    statements();
    printf("%s: Optional statements parsed\n", STR_LANGNAME);
}

TS_void statements() {
    psData.parsHistogram[BNF_statements]++;
    if (lookahead.code != RBR_T && lookahead.code != SEOF_T) {
        statement();
        statementsPrime();
    }
    printf("%s: Statements parsed\n", STR_LANGNAME);
}

TS_void statementsPrime() {
    psData.parsHistogram[BNF_statementsPrime]++;
    if (lookahead.code != RBR_T && lookahead.code != SEOF_T) {
        statement();
        if (lookahead.code != RBR_T && lookahead.code != SEOF_T) {
            statementsPrime(); // Only recurse if there are more statements
        }
    }
}

TS_void statement() {
    psData.parsHistogram[BNF_statement]++;
    switch (lookahead.code) {
    case KW_T:
        switch (lookahead.attribute.codeType) {
        case KW_outln:
            outputStatement();
            break;
        case KW_userin:
            inputStatement();
            break;
        case KW_num:
        case KW_Lnum:
            /* Handle variable declaration in code session */
            matchToken(KW_T, lookahead.attribute.codeType); /* num or Lnum */
            matchToken(ID_T, NO_ATTR); /* Variable name */
            matchToken(ASS_OP_T, NO_ATTR); /* = */
            if (lookahead.code == INL_T || lookahead.code == FPL_T) {
                lookahead = tokenizer(); /* Consume number */
            }
            else {
                printError();
                syncErrorHandler(EOS_T);
            }
            matchToken(EOS_T, NO_ATTR); /* ; */
            printf("%s: Variable declaration parsed\n", STR_LANGNAME);
            break;
        case KW_if:
        case KW_while:
        case KW_return:
            /* Placeholder for future statement types */
            printError();
            syncErrorHandler(EOS_T);
            break;
        default:
            printError();
            syncErrorHandler(EOS_T);
            break;
        }
        break;
    case ID_T:
        if (strncmp(lookahead.attribute.idLexeme, "||", 2) == 0) {
            comment();
            lookahead = tokenizer();
        }
        else {
            printError();
            syncErrorHandler(EOS_T);
        }
        break;
    default:
        printError();
        syncErrorHandler(EOS_T);
        break;
    }
    printf("%s: Statement parsed\n", STR_LANGNAME);
}

TS_void outputStatement() {
    psData.parsHistogram[BNF_outputStatement]++;
    matchToken(KW_T, KW_outln);
    matchToken(LPR_T, NO_ATTR);
    outputVariableList();
    matchToken(RPR_T, NO_ATTR);
    matchToken(EOS_T, NO_ATTR);
    printf("%s: Output statement parsed\n", STR_LANGNAME);
}

TS_void inputStatement() {
    psData.parsHistogram[BNF_inputStatement]++;
    matchToken(KW_T, KW_userin);
    matchToken(LPR_T, NO_ATTR);
    matchToken(RPR_T, NO_ATTR);
    matchToken(EOS_T, NO_ATTR);
    printf("%s: Input statement parsed\n", STR_LANGNAME);
}

TS_void outputVariableList() {
    psData.parsHistogram[BNF_outputVariableList]++;
    matchToken(STR_T, NO_ATTR);
    printf("%s: Output variable list parsed\n", STR_LANGNAME);
}

TS_void printBNFData(ParserData psData) {
    int cont, totalRules = 0;
    printf("\nParser Statistics:\n");
    printf("----------------------------------------\n");
    printf("%-30s %s\n", "BNF Rule", "Count");
    printf("----------------------------------------\n");
    for (cont = 0; cont < NUM_BNF_RULES; cont++) {
        if (psData.parsHistogram[cont] > 0) {
            printf("%-30s %d\n", BNFStrTable[cont], psData.parsHistogram[cont]);
            totalRules += psData.parsHistogram[cont];
        }
    }
    printf("----------------------------------------\n");
    printf("Total BNF Rules Applied: %d\n", totalRules);
}