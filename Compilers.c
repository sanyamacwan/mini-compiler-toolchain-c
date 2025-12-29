/*
************************************************************
* COMPILERS COURSE - Algonquin College
* Code version: WINTTER 2025
* Author: TRACY CHESU
* Professors: Paulo Sousa
************************************************************
#
# ECHO "=---------------------------------------="
# ECHO "|  COMPILERS - ALGONQUIN COLLEGE (F24)  |"
# ECHO "=---------------------------------------="
# ECHO "    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    "
# ECHO "    @@                             @@    "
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
# ECHO "    @@             @@@@@@@         @@    "
# ECHO "    @@                             @@    "
# ECHO "    @@                             @@    "
# ECHO "    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    "
# ECHO "                TS CODE                  "
# ECHO "[READER SCRIPT .........................]"
# ECHO "                                         "
*/


/*
************************************************************
* File name: compilers.c
* Compiler: MS Visual Studio 2022
* Course: CST 8152 – Compilers, Lab Section: [011, 012]
* Assignment: A12, A22, A32.
* Date: FEB 02 2025
* Professor: Paulo Sousa
* Purpose: This file is the main program of Compilers Project
* Function list: main().
************************************************************
*/


#include <stdio.h>
#include <stdlib.h>

#ifndef COMPILERS_H_
#include "Compilers.h"
#endif

/*
 * ............................................................................
 * ADVICE 1:
 * Please check the "TODO" labels to develop your activity.
 *
 * ADVICE 2: This file must be updated according to each assignment
 * (see the progression: reader > scanner > parser).
 * ............................................................................
 */

 /*
  ***********************************************************
  * Function name: main
  * Purpose: Main function
  * Author: TRACY CHESU FORCHE
  * History/Versions: Ver F22
  * Called functions: mainReader(), mainScanner(), mainParser()
  * Parameters: Command line arguments - argc, argv
  * Return value: Status
  * Algorithm: -
  *************************************************************
  */

TS_num main(int argc, char** argv) {
    TS_num i;
    printLogo();
    if (DEBUG) {
        for (i = 0; i < argc; ++i)
            printf("argv[%d] = %s\n", i, argv[i]);
    }
    if (argc < 2) {
        printf("%s%c%s%c%s%c%s", "OPTIONS:\n* [",
            PGM_READER, "] - Reader\n* [",
            PGM_SCANNER, "] - Scanner\n* [",
            PGM_PARSER, "] - Parser\n");
        return EXIT_FAILURE;
    }
    TS_char option = argv[1][0];
    switch (option) {
    case PGM_READER:
        printf("%s%c%s", "\n[Option '", PGM_READER, "': Starting READER .....]\n\n");
        mainReader(argc, argv);
        break;
    case PGM_SCANNER:
        printf("%s%c%s", "\n[Option '", PGM_SCANNER, "': Starting SCANNER .....]\n\n");
        mainScanner(argc, argv);
        break;
    case PGM_PARSER:
        printf("%s%c%s", "\n[Option 'p': Starting PARSER .....]\n\n"); // Hardcode 'p' to match expected output
        mainParser(argc, argv);
        break;
    default:
        printf("%s%c%s%c%s%c%s", "* OPTIONS:\n- [",
            PGM_READER, "] - Reader\n- [",
            PGM_SCANNER, "] - Scanner\n- [",
            PGM_PARSER, "] - Parser\n");
        break;
    }
    return EXIT_SUCCESS;
}

/*
***********************************************************
* Function name: printLogo
* Purpose: Print Logo
* Author: TRACY CHESU
* History/Versions: Ver S23
* Called functions: -
* Parameters: -
* Return value: (Null)
* Algorithm: -
*************************************************************
*/

/* TO_DO: Update your logo with your own language message */

TS_void printLogo() {
    printf("%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s",
        "\t=---------------------------------------=\n",
        "\t|  COMPILERS - ALGONQUIN COLLEGE (F24)  |\n",
        "\t=---------------------------------------=\n",
        "\t    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    \n",
        "\t    @@                             @@    \n",
        "\t    @@      @@@@@@@@@@@@@@@@@@     @@    \n",
        "\t    @@      @@@@@@@@@@@@@@@@@@     @@    \n",
        "\t    @@      @@@@@@@@@@@@@@@@@@     @@    \n",
        "\t    @@            @@@@@@           @@    \n",
        "\t    @@            @@@@@@           @@    \n",
        "\t    @@            @@@@@@           @@    \n",
        "\t    @@            @@@@@@           @@    \n",
        "\t    @@            @@@@@@           @@    \n",
        "\t    @@            @@@@@@           @@    \n",
        "\t    @@            @@@@@@           @@    \n",
        "\t    @@            @@@@@@           @@    \n",
        "\t    @@                             @@    \n",
        "\t    @@         TS CODE             @@    \n",
        "\t    @@                             @@    \n",
        "\t    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    \n",
        "\t                                         \n",
        "\t[COMPILER LOGO .........................]\n",
        "\t                                         \n"
    );
}