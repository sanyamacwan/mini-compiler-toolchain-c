/*
************************************************************
* COMPILERS COURSE - Algonquin College
* Code version: WINTER 2025
* Author: TRACY FORCHE / Sanya Macwan
* Professors: Paulo Sousa
************************************************************
#
# ECHO "=---------------------------------------="
# ECHO "|  COMPILERS - ALGONQUIN COLLEGE (F24)  |"
# ECHO "=---------------------------------------="
# ECHO "    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    "
# ECHO "    @@                               @@    "
# ECHO "    @@      @@@@@@@@@@@@@@@@@@@@   @@    "
# ECHO "    @@      @@@@@@@@@@@@@@@@@@@@   @@    "
# ECHO "    @@      @@@@@@@@@@@@@@@@@@@@   @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@                               @@    "
# ECHO "    @@                             @@    "
# ECHO "    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    "
# ECHO "                TS CODE                  "
# ECHO "[READER SCRIPT .........................]"
# ECHO "                                         "
*/

/*
***********************************************************
* File name: Reader.c
* Compiler: MS Visual Studio 2022
* Course: CST 8152   Compilers, Lab Section: [011, 012, 013]
* Assignment: A12.
* Date: May 01 2024
* Professor: Paulo Sousa
* Purpose: This file is the main code for Buffer/Reader (A12)
************************************************************
*/

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef COMPILERS_H_
#include "Compilers.h"
#endif

#ifndef READER_H_
#include "Reader.h"
#endif

/*---------------------------------------------------------------------------
  Function: readerCreate
  Purpose:  Create the buffer reader with given initial capacity, increment, and mode.
  Defensive checks include boundary conditions and mode validation.
---------------------------------------------------------------------------*/
BufferPointer readerCreate(TS_num size, TS_num increment, char mode) {
    BufferPointer readerPointer;

    /* Defensive programming: check for invalid parameters */
    if (size < 0 || increment < 0 || (mode != 'f' && mode != 'a' && mode != 'm')) {
        return NULL;
    }

    if (size == 0)
        size = READER_DEFAULT_SIZE;
    if (increment == 0)
        increment = READER_DEFAULT_INCREMENT;
    if (mode == 0)
        mode = MODE_FIXED;

    readerPointer = (BufferPointer)calloc(1, sizeof(Buffer));
    if (!readerPointer)
        return NULL;

    readerPointer->content = (TS_alpha)malloc(size * sizeof(TS_char));
    if (!readerPointer->content) {
        free(readerPointer);
        return NULL;
    }

    readerPointer->mode = mode;
    readerPointer->size = size;
    readerPointer->increment = increment;
    readerPointer->positions.read = 0;
    readerPointer->positions.wrte = 0;
    readerPointer->positions.mark = 0;
    readerPointer->flags.isEmpty = TS_TRUE;
    readerPointer->flags.isFull = TS_FALSE;
    readerPointer->flags.isMoved = TS_FALSE;
    readerPointer->flags.isRead = TS_FALSE;
    readerPointer->checksum = 0;
    memset(readerPointer->histogram, 0, sizeof(readerPointer->histogram));
    readerPointer->numReaderErrors = 0;

    return readerPointer;
}

/*---------------------------------------------------------------------------
  Function: readerAddChar
  Purpose:  Add a character to the buffer; reallocates if necessary (based on mode).
---------------------------------------------------------------------------*/
BufferPointer readerAddChar(BufferPointer readerPointer, TS_char ch) {
    if (!readerPointer || ch < 0 || ch > 127) {
        if (readerPointer)
            readerPointer->numReaderErrors++;
        return NULL;
    }

    if (readerPointer->positions.wrte >= readerPointer->size) {
        TS_num newSize = 0;
        TS_alpha tempReader = NULL;

        switch (readerPointer->mode) {
        case MODE_FIXED:
            readerPointer->flags.isFull = TS_TRUE;
            return NULL;
        case MODE_ADDIT:
            newSize = readerPointer->size + readerPointer->increment;
            break;
        case MODE_MULTI:
            newSize = readerPointer->size * readerPointer->increment;
            break;
        default:
            return NULL;
        }

        if (newSize <= 0 || newSize > READER_MAX_SIZE)
            return NULL;

        tempReader = realloc(readerPointer->content, newSize * sizeof(TS_char));
        if (!tempReader)
            return NULL;

        if (tempReader != readerPointer->content)
            readerPointer->flags.isMoved = TS_TRUE;

        readerPointer->content = tempReader;
        readerPointer->size = newSize;
    }

    readerPointer->content[readerPointer->positions.wrte++] = ch;
    readerPointer->histogram[(unsigned char)ch]++;
    readerPointer->flags.isEmpty = TS_FALSE;
    readerPointer->flags.isFull = (readerPointer->positions.wrte >= readerPointer->size) ? TS_TRUE : TS_FALSE;

    return readerPointer;
}

/*---------------------------------------------------------------------------
  Function: readerClear
  Purpose:  Clears the buffer by resetting positions and flags.
---------------------------------------------------------------------------*/
TS_booln readerClear(BufferPointer const readerPointer) {
    if (!readerPointer)
        return TS_FALSE;
    readerPointer->positions.read = 0;
    readerPointer->positions.wrte = 0;
    readerPointer->positions.mark = 0;
    readerPointer->flags.isEmpty = TS_TRUE;
    readerPointer->flags.isFull = TS_FALSE;
    readerPointer->flags.isMoved = TS_FALSE;
    readerPointer->flags.isRead = TS_FALSE;
    memset(readerPointer->content, 0, readerPointer->size * sizeof(TS_char));
    memset(readerPointer->histogram, 0, sizeof(readerPointer->histogram));
    readerPointer->numReaderErrors = 0;
    return TS_TRUE;
}

/*---------------------------------------------------------------------------
  Function: readerFree
  Purpose:  Frees the buffer and its content.
---------------------------------------------------------------------------*/
TS_booln readerFree(BufferPointer const readerPointer) {
    if (!readerPointer)
        return TS_FALSE;
    free(readerPointer->content);
    free(readerPointer);
    return TS_TRUE;
}

/*---------------------------------------------------------------------------
  Function: readerIsFull
  Purpose:  Checks if the buffer is full.
---------------------------------------------------------------------------*/
TS_booln readerIsFull(BufferPointer const readerPointer) {
    if (!readerPointer)
        return TS_FALSE;
    return readerPointer->flags.isFull;
}

/*---------------------------------------------------------------------------
  Function: readerIsEmpty
  Purpose:  Checks if the buffer is empty.
---------------------------------------------------------------------------*/
TS_booln readerIsEmpty(BufferPointer const readerPointer) {
    if (!readerPointer)
        return TS_FALSE;
    return readerPointer->flags.isEmpty;
}

/*---------------------------------------------------------------------------
  Function: readerSetMark
  Purpose:  Sets the mark position in the buffer.
---------------------------------------------------------------------------*/
TS_booln readerSetMark(BufferPointer const readerPointer, TS_num mark) {
    if (!readerPointer || mark < 0 || mark > readerPointer->positions.wrte)
        return TS_FALSE;
    readerPointer->positions.mark = mark;
    return TS_TRUE;
}

/*---------------------------------------------------------------------------
  Function: readerPrint
  Purpose:  Prints the content of the buffer.
---------------------------------------------------------------------------*/
TS_num readerPrint(BufferPointer const readerPointer) {
    TS_num cont = 0;
    TS_char c;
    if (!readerPointer)
        return 0;
    /* Use the readerGetChar function to traverse the buffer */
    while (readerPointer->positions.read < readerPointer->positions.wrte) {
        c = readerGetChar(readerPointer);
        printf("%c", c);
        cont++;
    }
    return cont;
}

/*---------------------------------------------------------------------------
  Function: readerLoad
  Purpose:  Loads characters from a file into the buffer.
---------------------------------------------------------------------------*/
TS_num readerLoad(BufferPointer readerPointer, FILE* const fileDescriptor) {
    TS_num size = 0;
    TS_char c;
    if (!readerPointer || !fileDescriptor)
        return TS_ERROR;
    while ((c = (TS_char)fgetc(fileDescriptor)) != EOF) {
        if (readerAddChar(readerPointer, c) == NULL) {
            /* If adding a char fails, break out */
            break;
        }
        size++;
    }
    return size;
}

/*---------------------------------------------------------------------------
  Function: readerRecover
  Purpose:  Resets the buffer positions (read and mark) to the beginning.
---------------------------------------------------------------------------*/
TS_booln readerRecover(BufferPointer const readerPointer) {
    if (!readerPointer)
        return TS_FALSE;
    readerPointer->positions.read = 0;
    readerPointer->positions.mark = 0;
    /* Update flags based on current content */
    readerPointer->flags.isEmpty = (readerPointer->positions.wrte == 0) ? TS_TRUE : TS_FALSE;
    readerPointer->flags.isFull = (readerPointer->positions.wrte >= readerPointer->size) ? TS_TRUE : TS_FALSE;
    return TS_TRUE;
}

/*---------------------------------------------------------------------------
  Function: readerRetract
  Purpose:  Moves the read position one character back.
---------------------------------------------------------------------------*/
TS_booln readerRetract(BufferPointer const readerPointer) {
    if (!readerPointer || readerPointer->positions.read == 0)
        return TS_FALSE;
    readerPointer->positions.read--;
    return TS_TRUE;
}

/*---------------------------------------------------------------------------
  Function: readerRestore
  Purpose:  Restores the read position to the last mark.
---------------------------------------------------------------------------*/
TS_booln readerRestore(BufferPointer const readerPointer) {
    if (!readerPointer)
        return TS_FALSE;
    readerPointer->positions.read = readerPointer->positions.mark;
    return TS_TRUE;
}

/*---------------------------------------------------------------------------
  Function: readerGetChar
  Purpose:  Returns the next character from the buffer.
---------------------------------------------------------------------------*/
/*TS_char readerGetChar(BufferPointer const readerPointer) {
    if (!readerPointer || readerPointer->positions.read >= readerPointer->positions.wrte)
        return TS_ERROR;  Or return EOS_CHR if that fits your language 
    return readerPointer->content[readerPointer->positions.read++];
}*/

//new
TS_char readerGetChar(BufferPointer const readerPointer) {
    if (!readerPointer) {
        return TS_ERROR;
    }
    if (readerPointer->positions.read >= readerPointer->positions.wrte) {
        return TS_ERROR;
    }
    TS_char c = readerPointer->content[readerPointer->positions.read++];
    return c;
}

/*---------------------------------------------------------------------------
  Function: readerGetContent
  Purpose:  Returns a pointer to the buffer content starting at position pos.
---------------------------------------------------------------------------*/
TS_alpha readerGetContent(BufferPointer const readerPointer, TS_num pos) {
    if (!readerPointer || pos < 0 || pos >= readerPointer->positions.wrte)
        return NULL;
    return readerPointer->content + pos;
}

/*---------------------------------------------------------------------------
  Function: readerGetPosRead
  Purpose:  Returns the current read position.
---------------------------------------------------------------------------*/
TS_num readerGetPosRead(BufferPointer const readerPointer) {
    if (!readerPointer)
        return -1;
    return readerPointer->positions.read;
}

/*---------------------------------------------------------------------------
  Function: readerGetPosWrte
  Purpose:  Returns the current write position.
---------------------------------------------------------------------------*/
TS_num readerGetPosWrte(BufferPointer const readerPointer) {
    if (!readerPointer)
        return -1;
    return readerPointer->positions.wrte;
}

/*---------------------------------------------------------------------------
  Function: readerGetPosMark
  Purpose:  Returns the current mark position.
---------------------------------------------------------------------------*/
TS_num readerGetPosMark(BufferPointer const readerPointer) {
    if (!readerPointer)
        return -1;
    return readerPointer->positions.mark;
}

/*---------------------------------------------------------------------------
  Function: readerGetSize
  Purpose:  Returns the current capacity of the buffer.
---------------------------------------------------------------------------*/
TS_num readerGetSize(BufferPointer const readerPointer) {
    if (!readerPointer)
        return -1;
    return readerPointer->size;
}

/*---------------------------------------------------------------------------
  Function: readerGetInc
  Purpose:  Returns the increment factor of the buffer.
---------------------------------------------------------------------------*/
TS_num readerGetInc(BufferPointer const readerPointer) {
    if (!readerPointer)
        return -1;
    return readerPointer->increment;
}

/*---------------------------------------------------------------------------
  Function: readerGetMode
  Purpose:  Returns the operational mode of the buffer.
---------------------------------------------------------------------------*/
TS_char readerGetMode(BufferPointer const readerPointer) {
    if (!readerPointer)
        return TS_ERROR;
    return readerPointer->mode;
}

/*---------------------------------------------------------------------------
  Function: readerPrintStat
  Purpose:  Prints the histogram (character statistics) of the buffer.
---------------------------------------------------------------------------*/
TS_void readerPrintStat(BufferPointer const readerPointer) {
    if (!readerPointer)
        return;
    printf("Character Statistics (Histogram):\n");
    for (int i = 0; i < NCHAR; i++) {
        if (readerPointer->histogram[i] > 0) {
            printf("B['%c'] = %d times  ", i, readerPointer->histogram[i]);
        }
    }
}

/*---------------------------------------------------------------------------
  Function: readerGetNumErrors
  Purpose:  Returns the number of errors found in the buffer.
---------------------------------------------------------------------------*/
TS_num readerGetNumErrors(BufferPointer const readerPointer) {
    if (!readerPointer)
        return 0;
    return readerPointer->numReaderErrors;
}

/*---------------------------------------------------------------------------
  Function: readerCalcChecksum
  Purpose:  Calculates an 8-bit checksum for the buffer content.
---------------------------------------------------------------------------*/
TS_void readerCalcChecksum(BufferPointer readerPointer) {
    if (!readerPointer)
        return;
    TS_num checksum = 0;
    for (TS_num i = 0; i < readerPointer->positions.wrte; i++) {
        checksum += (unsigned char)readerPointer->content[i];
    }
    readerPointer->checksum = (TS_char)(checksum & 0xFF);
}

/*---------------------------------------------------------------------------
  Function: readerPrintFlags
  Purpose:  Prints the current flag settings of the buffer.
---------------------------------------------------------------------------*/
TS_booln readerPrintFlags(BufferPointer readerPointer) {
    if (!readerPointer)
        return TS_FALSE;
    printf("Flags: isEmpty=%d, isFull=%d, isMoved=%d, isRead=%d\n",
        readerPointer->flags.isEmpty,
        readerPointer->flags.isFull,
        readerPointer->flags.isMoved,
        readerPointer->flags.isRead);
    return TS_TRUE;
}
/*---------------------------------------------------------------------------
  Function: readerDestroy
  Purpose:  Destroys the reader by freeing its memory.
            This function simply calls readerFree.
---------------------------------------------------------------------------*/
TS_booln readerDestroy(BufferPointer const readerPointer) {
    return readerFree(readerPointer);
}
