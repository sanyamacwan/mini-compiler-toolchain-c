/*
************************************************************
* File name: MainScanner.c
* Purpose:   Main code for the Scanner.
* Author:    [Your Name]
* Date:      April 08, 2025
************************************************************
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#ifndef COMPILERS_H_
#include "Compilers.h"
#endif

#ifndef READER_H_
#include "Reader.h"
#endif

#ifndef SCANNER_H_
#include "Scanner.h"
#endif

/* Global objects */
BufferPointer stringLiteralTable;
TS_num errorNumber;
extern TS_num line;
extern Token tokenizer(TS_void);

TS_void printScannerError(TS_alpha fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    (void)vfprintf(stderr, fmt, ap);
    va_end(ap);
    if (strchr(fmt, '\n') == NULL)
        fprintf(stderr, "\n");
}

TS_void displayScanner(BufferPointer ptrBuffer) {
    printf("\nPrinting buffer parameters:\n\n");
    printf("Capacity:  %d\n", readerGetSize(ptrBuffer));
    printf("Current size:  %d\n", readerGetPosWrte(ptrBuffer));
    printf("\nBuffer contents:\n\n");
    readerRecover(ptrBuffer);
    readerPrint(ptrBuffer);
}

TS_Lnum getScannerFilesize(TS_alpha fname) {
    FILE* fileInput;
    TS_Lnum fileLength;
    fileInput = fopen(fname, "r");
    if (fileInput == NULL) {
        printScannerError("Cannot open file: %s", fname);
        return 0L;
    }
    fseek(fileInput, 0L, SEEK_END);
    fileLength = ftell(fileInput);
    fclose(fileInput);
    return fileLength;
}

TS_num mainScanner(TS_num argc, TS_alpha* argv) {
    BufferPointer sourceBuffer;
    FILE* fileHandler;
    Token currentToken;
    TS_num loadSize = 0;

    if (argc <= 1) {
        printScannerError("Date: %s  Time: %s", __DATE__, __TIME__);
        printScannerError("Runtime error at line %d in file %s", __LINE__, __FILE__);
        printScannerError("%s: Missing source file name.", argv[0]);
        printScannerError("%s", "Usage: scanner source_file_name");
        exit(EXIT_FAILURE);
    }

    printf("[Debug mode: %d]\n", DEBUG);

    sourceBuffer = readerCreate(READER_DEFAULT_SIZE, READER_DEFAULT_INCREMENT, MODE_MULTI);
    if (sourceBuffer == NULL) {
        printScannerError("%s: Could not create source buffer", argv[0]);
        exit(EXIT_FAILURE);
    }

    if ((fileHandler = fopen(argv[1], "r")) == NULL) {
        printScannerError("%s: Cannot open file: %s", argv[0], argv[1]);
        exit(EXIT_FAILURE);
    }

    printf("Reading file %s ....Please wait\n", argv[1]);
    loadSize = readerLoad(sourceBuffer, fileHandler);
    if (loadSize == TS_ERROR)
        printScannerError("%s: Error in loading buffer.", argv[0]);

    fclose(fileHandler);
    if (loadSize == TS_ERROR) {
        printf("The input file %s is not completely loaded.\n", argv[1]);
        printf("Input file size: %ld\n", getScannerFilesize(argv[1]));
    }

    if ((loadSize != TS_ERROR) && (loadSize != 0)) {
        if (readerAddChar(sourceBuffer, READER_TERMINATOR))
            displayScanner(sourceBuffer);
    }

    stringLiteralTable = readerCreate(READER_DEFAULT_SIZE, READER_DEFAULT_INCREMENT, MODE_ADDIT);
    if (stringLiteralTable == NULL) {
        printScannerError("%s: Could not create string literals buffer", argv[0]);
        exit(EXIT_FAILURE);
    }

    if (startScanner(sourceBuffer)) {
        printScannerError("%s: Empty program buffer - scanning canceled", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("\nScanning source file...\n\n");
    printf("Token\t\tAttribute\n");
    printf("----------------------------------\n");
    do {
        currentToken = tokenizer();
        printToken(currentToken);
    } while (currentToken.code != SEOF_T);

    printf("\nPrinting string table...\n");
    printf("----------------------------------\n");
    if (readerGetPosWrte(stringLiteralTable))
        readerPrint(stringLiteralTable);
    printf("\n----------------------------------\n");
    readerRestore(sourceBuffer);
    readerRestore(stringLiteralTable);
    sourceBuffer = stringLiteralTable = NULL;
    printScannerData(scData);

    return (EXIT_SUCCESS);
}