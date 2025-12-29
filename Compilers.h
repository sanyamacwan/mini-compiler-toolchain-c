/*
************************************************************
* COMPILERS COURSE - Algonquin College
* Code version: WINTTER 2025
* Author: Tracy Chesu
* Professors: Paulo Sousa
************************************************************
#
# ECHO "=---------------------------------------="
# ECHO "|  COMPILERS - ALGONQUIN COLLEGE (F24)  |"
# ECHO "=---------------------------------------="
# ECHO "    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    ”
# ECHO "    @@							   @@    "
# ECHO "    @@      @@@@@@@@@@@@@@@@@@@@   @@    ”
# ECHO "    @@      @@@@@@@@@@@@@@@@@@@@   @@    ”
# ECHO "    @@      @@@@@@@@@@@@@@@@@@@@   @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@             @@@@@@@         @@    ”
# ECHO "    @@							   @@    "
# ECHO "    @@                             @@    ”
# ECHO "    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    ”
# ECHO "                TS CODE                  "
# ECHO "[READER SCRIPT .........................]"
# ECHO "                                         "
*/


/*
************************************************************
* File name: Compilers.h
* Compiler: MS Visual Studio 2022
* Course: CST 8152 – Compilers, Lab Section: [011, 012]
* Assignment: A12, A22, A32.
* Date: Sep 01 2024
* Professor: Paulo Sousa
* Purpose: This file defines the functions called by main function.
* Function list: mainReader(), mainScanner(), mainParser().
*************************************************************/

#ifndef COMPILERS_H_
#define COMPILERS_H_

#define DEBUG 0

/*
 * ............................................................................
 * ADVICE 1:
 * Please check the "TODO" labels to develop your activity.
 *
 * ADVICE 2: This file must be updated according to each assignment
 * (see the progression: reader > scanner > parser).
 * ............................................................................
 */

 /* TO_DO: Adjust your language (cannot be "Sofia") */

 /* TO_DO: Language name */
#define STR_LANGNAME	"TS_CODE"

/* TO_DO: Logical constants - adapt for your language */
#define TS_TRUE			1
#define TS_FALSE		0
#define TS_ERROR		(-1)	/* General error message */

#define TS_INVALID	NULL

/*
------------------------------------------------------------
Data types definitions
NOTE: Some types may not be directly used by your language,
		but they can be necessary for conversions.
------------------------------------------------------------
*/


/* TO_DO: Define your typedefs */
typedef char			TS_char;
typedef char* TS_alpha;
typedef int				TS_num;
typedef float			TS_float;
typedef void			TS_void;

typedef char			TS_booln;
typedef unsigned char	TS_byte;

typedef long			TS_Lnum;
typedef double			TS_doub;

/*
------------------------------------------------------------
Programs:
1: Reader - invokes MainReader code
2: Scanner - invokes MainScanner code
3: Parser - invokes MainParser code
------------------------------------------------------------
*/
enum PROGRAMS {
	PGM_READER = '1',
	PGM_SCANNER = '2',
	PGM_PARSER = '3'
};

/*
------------------------------------------------------------
Main functions signatures
(Code will be updated during next assignments)
------------------------------------------------------------
*/
TS_num mainReader(TS_num argc, TS_alpha* argv);
TS_num mainScanner(TS_num argc, TS_alpha* argv);
TS_num mainParser(TS_num argc, TS_alpha* argv);

/* TO_DO: Remove comment in next assignments */
/*
TS_intg mainScanner(TS_intg argc, TS_string* argv);
TS_intg mainParser(TS_intg argc, TS_string* argv);
*/

TS_void printLogo();

#endif
