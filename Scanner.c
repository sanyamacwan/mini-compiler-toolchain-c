/*
************************************************************
* File name: scanner.c
* Purpose:   Implementation of the Scanner component.
* Author:    Tracy Chesu
* Date:      April 08, 2025
************************************************************
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <assert.h>

#ifndef COMPILERS_H_
#include "Compilers.h"
#endif

#ifndef READER_H_
#include "Reader.h"
#endif

#ifndef SCANNER_H_
#include "Scanner.h"
#endif

/* External/global objects */
extern BufferPointer stringLiteralTable;
extern TS_num stateType[NUM_STATES];
extern TS_alpha keywordTable[KWT_SIZE];
extern PTR_ACCFUN finalStateTable[NUM_STATES];
extern TS_num transitionTable[NUM_STATES][CHAR_CLASSES];

/* Global variables */
TS_num line;
extern TS_num errorNumber;
ScannerData scData;

/* Local buffers */
BufferPointer lexemeBuffer;
BufferPointer sourceBuffer;

/* Token name table */
TS_alpha tokenStrTable[NUM_TOKENS] = {
    "ERR_T", "MNID_T", "INL_T", "STR_T", "LPR_T", "RPR_T", "LBR_T", "RBR_T",
    "KW_T", "EOS_T", "RTE_T", "SEOF_T", "CMT_T", "GTT_T", "LST_T", "ASS_OP_T",
    "ADD_OP_T", "SUB_OP_T", "MUL_OP_T", "DIV_OP_T", "COM_T", "COL_T", "EXL_T",
    "UPP_T", "LSB_T", "RSB_T", "BAR_T", "UNK_T", "CMT2_T", "DUMMY_T", "ID_T",
    "PIPE_T", "FPL_T"
};

/* Initializes the scanner */
TS_num startScanner(BufferPointer psc_buf) {
    TS_num i;
    for (i = 0; i < NUM_TOKENS; i++) {
        scData.scanHistogram[i] = 0;
    }
    readerRecover(psc_buf);
    readerClear(stringLiteralTable);
    line = 1;
    sourceBuffer = psc_buf;
    return EXIT_SUCCESS;
}

/* The core tokenizer function */
Token tokenizer(void) {
    Token currentToken = { 0 };
    TS_char c;
    TS_num state = 0;
    TS_num lexStart, lexEnd, lexLength, i;
    TS_alpha lexeme;

    while (1) {
        c = readerGetChar(sourceBuffer);
        if (c == TS_ERROR || c == EOF_CHR || c == EOS_CHR) {
            currentToken.code = SEOF_T;
            currentToken.attribute.seofType = (c == EOS_CHR) ? SEOF_0 : SEOF_255;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        }

        switch (c) {
        case SPC_CHR:
        case TAB_CHR:
            break;
        case NWL_CHR:
            line++;
            break;
        case SCL_CHR:
            currentToken.code = EOS_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case LPR_CHR:
            currentToken.code = LPR_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case RPR_CHR:
            currentToken.code = RPR_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case LBR_CHR:
            currentToken.code = LBR_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case RBR_CHR:
            currentToken.code = RBR_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case ASS_CHR:
            currentToken.code = ASS_OP_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case ADD_CHR:
            currentToken.code = ADD_OP_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case SUB_CHR:
            currentToken.code = SUB_OP_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case MUL_CHR:
            currentToken.code = MUL_OP_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case DIV_CHR:
            currentToken.code = DIV_OP_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case CME_CHR:
            currentToken.code = COM_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case COL_CHR:
            currentToken.code = COL_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case GTT_CHR:
            currentToken.code = GTT_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case LST_CHR:
            currentToken.code = LST_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case EXL_CHR:
            currentToken.code = EXL_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case UPP_CHR:
            currentToken.code = UPP_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case LSB_CHR:
            currentToken.code = LSB_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case RSB_CHR:
            currentToken.code = RSB_T;
            scData.scanHistogram[currentToken.code]++;
            return currentToken;
        case PIPE_CHR: {
            TS_char nextCh = readerGetChar(sourceBuffer);
            if (nextCh == PIPE_CHR) {
                currentToken.code = ID_T;
                strcpy(currentToken.attribute.idLexeme, "||");
                scData.scanHistogram[currentToken.code]++;
                lexemeBuffer = readerCreate(256, 0, MODE_FIXED);
                readerAddChar(lexemeBuffer, '|');
                readerAddChar(lexemeBuffer, '|');
                while ((c = readerGetChar(sourceBuffer)) != NWL_CHR && c != EOS_CHR && c != EOF_CHR && c != TS_ERROR) {
                    readerAddChar(lexemeBuffer, c);
                }
                readerAddChar(lexemeBuffer, READER_TERMINATOR);
                strncpy(currentToken.attribute.idLexeme, readerGetContent(lexemeBuffer, 0), VID_LEN);
                currentToken.attribute.idLexeme[VID_LEN] = EOS_CHR;
                readerDestroy(lexemeBuffer);
                return currentToken;
            }
            else {
                readerRetract(sourceBuffer);
                currentToken.code = BAR_T;
                scData.scanHistogram[currentToken.code]++;
                return currentToken;
            }
        }
        default:
            state = nextState(0, c);
            lexStart = readerGetPosRead(sourceBuffer) - 1;
            readerSetMark(sourceBuffer, lexStart);
            while (stateType[state] == NOFS && state >= 0) {
                c = readerGetChar(sourceBuffer);
                if (c == TS_ERROR || c == EOF_CHR || c == EOS_CHR) {
                    currentToken.code = SEOF_T;
                    currentToken.attribute.seofType = (c == EOS_CHR) ? SEOF_0 : SEOF_255;
                    scData.scanHistogram[currentToken.code]++;
                    return currentToken;
                }
                state = nextState(state, c);
            }
            if (state < 0) {
                currentToken.code = ERR_T;
                strcpy(currentToken.attribute.errLexeme, "InvalidCharacter");
                return currentToken;
            }
            if (stateType[state] == FSWR) {
                readerRetract(sourceBuffer);
            }
            lexEnd = readerGetPosRead(sourceBuffer);
            lexLength = lexEnd - lexStart;
            if (lexLength <= 0 || lexLength > 256) {
                currentToken.code = ERR_T;
                strcpy(currentToken.attribute.errLexeme, "InvalidLexemeLength");
                return currentToken;
            }
            lexemeBuffer = readerCreate((short)(lexLength + 2), 0, MODE_FIXED);
            if (!lexemeBuffer) {
                currentToken.code = ERR_T;
                strcpy(currentToken.attribute.errLexeme, "BufferError");
                return currentToken;
            }
            readerRestore(sourceBuffer);
            for (i = 0; i < lexLength; i++) {
                readerAddChar(lexemeBuffer, readerGetChar(sourceBuffer));
            }
            readerAddChar(lexemeBuffer, READER_TERMINATOR);
            lexeme = readerGetContent(lexemeBuffer, 0);
            currentToken = (*finalStateTable[state])(lexeme);
            readerSetMark(sourceBuffer, lexEnd);
            readerDestroy(lexemeBuffer);
            return currentToken;
        }
    }
}

TS_num nextState(TS_num state, TS_char c) {
    TS_num col = nextClass(c);
    TS_num next = transitionTable[state][col];
    return next;
}

TS_num nextClass(TS_char c) {
    if (isalpha((unsigned char)c)) return 0;
    if (isdigit((unsigned char)c)) return 1;
    switch (c) {
    case UND_CHR: return 2;
    case AMP_CHR: return 3;
    case QUT_CHR: return 4;
    case EOS_CHR:
    case EOF_CHR: return 5;
    case PIPE_CHR: return 6;
    case DOT_CHR: return 8; /* Decimal point */
    default:
        return 7;
    }
}

Token funcCMT(TS_alpha lexeme) {
    Token currentToken = { 0 };
    currentToken.code = CMT_T;
    scData.scanHistogram[currentToken.code]++;
    return currentToken;
}

Token funcIL(TS_alpha lexeme) {
    Token currentToken = { 0 };
    TS_Lnum tlong;
    if (!lexeme || strlen(lexeme) > NUM_LEN) {
        currentToken = funcErr(lexeme);
        return currentToken;
    }
    if (sscanf(lexeme, "%ld", &tlong) != 1) {
        currentToken = funcErr(lexeme);
        return currentToken;
    }
    if (tlong >= 0 && tlong <= SHRT_MAX) {
        currentToken.code = INL_T;
        scData.scanHistogram[currentToken.code]++;
        currentToken.attribute.intValue = (TS_num)tlong;
    }
    else {
        currentToken = funcErr(lexeme);
    }
    return currentToken;
}

Token funcFPL(TS_alpha lexeme) {
    Token currentToken = { 0 };
    TS_float tfloat = (TS_float)atof(lexeme);
    if (tfloat >= -FLT_MAX && tfloat <= FLT_MAX) {
        currentToken.code = FPL_T;
        scData.scanHistogram[currentToken.code]++;
        currentToken.attribute.floatValue = tfloat;
    }
    else {
        currentToken = funcErr(lexeme);
    }
    return currentToken;
}

Token funcID(TS_alpha lexeme) {
    Token currentToken = { 0 };
    size_t length = strlen(lexeme);
    TS_char lastch = lexeme[length - 1];
    if (lastch == AMP_CHR) {
        currentToken.code = MNID_T;
        scData.scanHistogram[currentToken.code]++;
        strncpy(currentToken.attribute.idLexeme, lexeme, VID_LEN);
        currentToken.attribute.idLexeme[VID_LEN] = EOS_CHR;
    }
    else {
        currentToken = funcKEY(lexeme);
    }
    return currentToken;
}

Token funcSL(TS_alpha lexeme) {
    Token currentToken = { 0 };
    TS_num i, len = (TS_num)strlen(lexeme);
    if (len < 2 || lexeme[0] != QUT_CHR || lexeme[len - 1] != QUT_CHR) {
        currentToken.code = ERR_T;
        strcpy(currentToken.attribute.errLexeme, "Invalid string literal");
        scData.scanHistogram[currentToken.code]++;
        return currentToken;
    }
    currentToken.attribute.contentString = readerGetPosWrte(stringLiteralTable);
    for (i = 1; i < len - 1; i++) {
        if (lexeme[i] == NWL_CHR)
            line++;
        if (!readerAddChar(stringLiteralTable, lexeme[i])) {
            currentToken.code = RTE_T;
            strcpy(currentToken.attribute.errLexeme, "Run Time Error: string literal buffer full");
            errorNumber = RTE_CODE;
            return currentToken;
        }
    }
    if (!readerAddChar(stringLiteralTable, EOS_CHR)) {
        currentToken.code = RTE_T;
        strcpy(currentToken.attribute.errLexeme, "Run Time Error: string literal buffer full");
        errorNumber = RTE_CODE;
        return currentToken;
    }
    currentToken.code = STR_T;
    scData.scanHistogram[currentToken.code]++;
    return currentToken;
}

Token funcKEY(TS_alpha lexeme) {
    Token currentToken = { 0 };
    TS_num kwindex = -1;
    for (TS_num j = 0; j < KWT_SIZE; j++) {
        if (!strcmp(lexeme, keywordTable[j])) {
            kwindex = j;
            break;
        }
    }
    if (kwindex != -1) {
        currentToken.code = KW_T;
        scData.scanHistogram[currentToken.code]++;
        currentToken.attribute.codeType = kwindex;
    }
    else {
        currentToken.code = ID_T;
        scData.scanHistogram[currentToken.code]++;
        strncpy(currentToken.attribute.idLexeme, lexeme, VID_LEN);
        currentToken.attribute.idLexeme[VID_LEN] = EOS_CHR;
    }
    return currentToken;
}

Token funcErr(TS_alpha lexeme) {
    Token currentToken = { 0 };
    TS_num len = (TS_num)strlen(lexeme);
    if (len > ERR_LEN) {
        strncpy(currentToken.attribute.errLexeme, lexeme, ERR_LEN - 3);
        currentToken.attribute.errLexeme[ERR_LEN - 3] = EOS_CHR;
        strcat(currentToken.attribute.errLexeme, "...");
    }
    else {
        strcpy(currentToken.attribute.errLexeme, lexeme);
    }
    for (TS_num i = 0; i < len; i++) {
        if (lexeme[i] == NWL_CHR)
            line++;
    }
    currentToken.code = ERR_T;
    scData.scanHistogram[currentToken.code]++;
    return currentToken;
}

TS_void printScannerData(ScannerData scData) {
    int i, totalTokens = 0;
    printf("\nScanner Statistics:\n");
    printf("----------------------------------------\n");
    printf("%-20s %s\n", "Token Type", "Count");
    printf("----------------------------------------\n");
    for (i = 0; i < NUM_TOKENS; i++) {
        if (scData.scanHistogram[i] > 0) {
            printf("%-20s %d\n", tokenStrTable[i], scData.scanHistogram[i]);
            totalTokens += scData.scanHistogram[i];
        }
    }
    printf("----------------------------------------\n");
    printf("Total Tokens: %d\n", totalTokens);
}

/* Add printToken function */
TS_void printToken(Token t) {
    if (t.code == CMT_T) {
        return; // Skip printing comments (handled by parser)
    }
    printf("Line %3d: %-10s ", line, tokenStrTable[t.code]);
    switch (t.code) {
    case ERR_T:
        printf("%s\n", t.attribute.errLexeme);
        break;
    case SEOF_T:
        printf("End of File\n");
        break;
    case MNID_T:
        printf("%s\n", t.attribute.idLexeme);
        break;
    case STR_T:
        printf("\"%s\"\n", readerGetContent(stringLiteralTable, t.attribute.contentString));
        break;
    case KW_T:
        printf("%s\n", keywordTable[t.attribute.codeType]);
        break;
    case INL_T:
        printf("%d\n", t.attribute.intValue);
        break;
    case FPL_T:
        printf("%f\n", t.attribute.floatValue);
        break;
    case ID_T:
        printf("%s\n", t.attribute.idLexeme);
        break;
    case LPR_T:
    case RPR_T:
    case LBR_T:
    case RBR_T:
    case EOS_T:
    case ASS_OP_T:
    case ADD_OP_T:
    case SUB_OP_T:
    case MUL_OP_T:
    case DIV_OP_T:
    case COM_T:
    case COL_T:
    case GTT_T:
    case LST_T:
    case EXL_T:
    case UPP_T:
    case LSB_T:
    case RSB_T:
    case BAR_T:
        printf("%c\n", t.code == LPR_T ? '(' :
            t.code == RPR_T ? ')' :
            t.code == LBR_T ? '{' :
            t.code == RBR_T ? '}' :
            t.code == EOS_T ? ';' :
            t.code == ASS_OP_T ? '=' :
            t.code == ADD_OP_T ? '+' :
            t.code == SUB_OP_T ? '-' :
            t.code == MUL_OP_T ? '*' :
            t.code == DIV_OP_T ? '/' :
            t.code == COM_T ? ',' :
            t.code == COL_T ? ':' :
            t.code == GTT_T ? '>' :
            t.code == LST_T ? '<' :
            t.code == EXL_T ? '!' :
            t.code == UPP_T ? '^' :
            t.code == LSB_T ? '[' :
            t.code == RSB_T ? ']' :
            t.code == BAR_T ? '-' : '?');
        break;
    default:
        printf("Unknown token\n");
        break;
    }
}