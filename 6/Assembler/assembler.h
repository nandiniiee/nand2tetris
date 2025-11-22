#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include "writer.h"

/* Holds paths and Writer backend */
typedef struct {
    char   *infile;
    char   *outfile;
    Writer *gen;
} Assembler;

/* Allocate and initialize assembler from .asm file */
Assembler *assembler_new(const char *asmfile);

/* Perform translation into .hack */
void assembler_run(Assembler *self);

/* Release memory and close resources */
void assembler_free(Assembler *self);

#endif /* ASSEMBLER_H */
