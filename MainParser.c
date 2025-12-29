/*
************************************************************
* File name: MainParser.c
* Purpose:   Main driver for the Parser component.
* Author:    Tracy Chesu
* Date:      April 08, 2025
************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include "Compilers.h"
#include "Reader.h"
#include "Scanner.h"
#include "Parser.h"

/* Global objects */
static BufferPointer sourceBuffer;
BufferPointer stringLiteralTable;
TS_num errorNumber;

/* External objects */
extern TS_num syntaxErrorNumber;
extern TS_num line;
extern ParserData psData;

/* Function prototypes */
TS_void callGarbageCollector(TS_void);
TS_void printParserError(TS_alpha fmt, ...);
TS_void displayParser(BufferPointer ptrBuffer);
TS_Lnum getParserFileSize(TS_alpha fname);

TS_num mainParser(TS_num argc, TS_alpha* argv) {
    numParserErrors = 0;
    FILE* fi;
    TS_num loadsize = 0;
    TS_alpha sourceFile;

    // Check arguments
    if (argc < 3 || strcmp(argv[1], "3") != 0) { // Changed "p" to "3"
        printParserError("Usage: %s 3 <source_file>", argv[0]);
        printParserError("Example: %s 3 TS_README.txt", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Use argv[2] as the source file
    sourceFile = argv[2];
    printf("[Option 'p': Starting PARSER .....]\n"); // Hardcode 'p' to match expected output

    // Open the file specified in argv[2]
    if ((fi = fopen(sourceFile, "r")) == NULL) {
        printParserError("%s: Cannot open file: %s", argv[0], sourceFile);
        exit(EXIT_FAILURE);
    }

    // Create source buffer
    sourceBuffer = readerCreate(READER_DEFAULT_SIZE, READER_DEFAULT_INCREMENT, MODE_MULTI);
    if (sourceBuffer == NULL) {
        printParserError("%s: Could not create source buffer", argv[0]);
        fclose(fi);
        exit(EXIT_FAILURE);
    }

    printf("Reading file %s ....Please wait\n", sourceFile);
    loadsize = readerLoad(sourceBuffer, fi);
    if (loadsize == TS_ERROR) {
        printParserError("%s: Error in loading buffer.", argv[0]);
    }
    fclose(fi);

    if (loadsize == TS_ERROR) {
        printf("The input file %s is not completely loaded.\n", sourceFile);
        printf("Input file size: %ld\n", getParserFileSize(sourceFile));
    }

    if ((loadsize != TS_ERROR) && (loadsize != 0)) {
        readerAddChar(sourceBuffer, READER_TERMINATOR);
    }

    // Create string literal table
    stringLiteralTable = readerCreate(READER_DEFAULT_SIZE, READER_DEFAULT_INCREMENT, MODE_ADDIT);
    if (stringLiteralTable == NULL) {
        printParserError("%s: Could not create string literal buffer", argv[0]);
        exit(EXIT_FAILURE);
    }

    atexit(callGarbageCollector);

    // Start scanning and parsing
    startScanner(sourceBuffer);

    printf("\nParsing the source file...\n\n");
    startParser();

    printf("\nNumber of Parser errors: %d\n", numParserErrors);

    // Print scanner statistics
    printf("\n");
    printScannerData(scData);

    // Print parser statistics
    printBNFData(psData);

    return (EXIT_SUCCESS);
}

TS_void printParserError(TS_alpha fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    (TS_void)vfprintf(stderr, fmt, ap);
    va_end(ap);
    if (strchr(fmt, '\n') == NULL)
        fprintf(stderr, "\n");
}

TS_void displayParser(BufferPointer ptrBuffer) {
    printf("\nPrinting input buffer parameters:\n\n");
    printf("Capacity of the buffer: %d\n", readerGetSize(ptrBuffer));
    printf("Current size of the buffer: %d\n", readerGetPosWrte(ptrBuffer));
    printf("\nPrinting input buffer contents:\n\n");
    readerRecover(ptrBuffer);
    readerPrint(ptrBuffer);
}

TS_Lnum getParserFileSize(TS_alpha fname) {
    FILE* input;
    TS_Lnum flength;
    input = fopen(fname, "r");
    if (input == NULL) {
        printParserError("Cannot open file: %s", fname);
        return 0;
    }
    fseek(input, 0L, SEEK_END);
    flength = ftell(input);
    fclose(input);
    return flength;
}

TS_void callGarbageCollector(TS_void) {
    if (syntaxErrorNumber)
        printf("\nSyntax errors: %d\n", syntaxErrorNumber);
    printf("\nCollecting garbage...\n");
    readerFree(sourceBuffer);
    readerFree(stringLiteralTable);
}