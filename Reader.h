/*
************************************************************
* File name: Reader.h
* Compiler: MS Visual Studio 2022
* Course: CST 8152 – Compilers, Lab Section: [011, 012]
* Assignment: A12.
* Date: May 01 2024
* Professor: Paulo Sousa
* Purpose: This file is the main header for Reader (.h)
************************************************************
*/

#ifndef COMPILERS_H_
#include "Compilers.h"
#endif

#ifndef READER_H_
#define READER_H_

/* standard header files */
#include <stdio.h>   /* standard input/output */
#include <malloc.h>  /* for dynamic memory allocation */
#include <limits.h>  /* implementation-defined data type ranges and limits */

/* Modes (used to create buffer reader) */
enum READER_MODE {
    MODE_FIXED = 'f', /* Fixed mode (constant size) */
    MODE_ADDIT = 'a', /* Additive mode (constant increment to be added) */
    MODE_MULTI = 'm'  /* Multiplicative mode (constant increment to be multiplied) */
};

/* Constants about controls */
#define READER_TERMINATOR   '\0'            /* General EOF */
#define READER_MAX_SIZE     INT_MAX-1       /* maximum capacity */
#define READER_DEFAULT_SIZE 250             /* default initial buffer reader capacity */
#define READER_DEFAULT_INCREMENT 10         /* default increment factor */
#define NCHAR               128             /* Chars from 0 to 127 */
#define CHARSEOF            (-1)            /* EOF Code for Reader */

/* Data type definitions */
typedef struct flag {
    TS_booln isEmpty;      /* indicates if the buffer is empty */
    TS_booln isFull;       /* indicates if the buffer is full */
    TS_booln isRead;       /* indicates if the buffer was completely read */
    TS_booln isMoved;      /* indicates if the buffer memory was changed */
} Flag;

typedef struct position {
    TS_num wrte;         /* the offset to add chars (in chars) */
    TS_num read;         /* the offset to get a char (in chars) */
    TS_num mark;         /* the offset to the mark position (in chars) */
} Position;

typedef struct bufferReader {
    TS_alpha    content;             /* pointer to the beginning of character array */
    TS_num      size;                /* current dynamic memory size (in bytes) */
    TS_num      increment;           /* character array increment factor */
    TS_char     mode;                /* operational mode indicator */
    Flag        flags;               /* contains buffer flags */
    Position    positions;           /* Offset/position field */
    TS_num      histogram[NCHAR];    /* Statistics of chars */
    TS_num      numReaderErrors;     /* Number of errors from Reader */
    TS_byte     checksum;
} Buffer, * BufferPointer;

/* Function prototypes */

/* General Operations */
BufferPointer readerCreate(TS_num, TS_num, TS_char);
BufferPointer readerAddChar(BufferPointer const, TS_char);
TS_booln      readerClear(BufferPointer const);
TS_booln      readerFree(BufferPointer const);
TS_booln      readerIsFull(BufferPointer const);
TS_booln      readerIsEmpty(BufferPointer const);
TS_booln      readerSetMark(BufferPointer const, TS_num);
TS_num        readerPrint(BufferPointer const);
TS_num        readerLoad(BufferPointer const, FILE* const);
TS_booln      readerRecover(BufferPointer const);
TS_booln      readerRetract(BufferPointer const);
TS_booln      readerRestore(BufferPointer const);
TS_void       readerCalcChecksum(BufferPointer const);
TS_booln      readerPrintFlags(BufferPointer const);
TS_void       readerPrintStat(BufferPointer const);

/* Getters */
TS_char       readerGetChar(BufferPointer const);
TS_alpha      readerGetContent(BufferPointer const, TS_num);
TS_num        readerGetPosRead(BufferPointer const);
TS_num        readerGetPosWrte(BufferPointer const);
TS_num        readerGetPosMark(BufferPointer const);
TS_num        readerGetSize(BufferPointer const);
TS_num        readerGetInc(BufferPointer const);
TS_char       readerGetMode(BufferPointer const);
TS_num        readerGetNumErrors(BufferPointer const);

/* NEW: Declaration for readerDestroy */
TS_booln      readerDestroy(BufferPointer const);

#endif
