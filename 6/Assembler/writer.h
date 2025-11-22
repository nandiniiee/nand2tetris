#ifndef WRITER_H
#define WRITER_H

#include "parser.h"
#include <stdio.h>

/* Writer handles converting parsed assembly instructions into .hack binary */
typedef struct {
    Parser *parser;   /* input: parser over .asm file */
    FILE   *out_fp;   /* output: .hack file stream */
} Writer;

/* Initialize a Writer with given input/output paths */
Writer *writer_create(const char *asm_file, const char *hack_file);

/* Process all instructions and emit machine code */
void    writer_write(Writer *wr);

/* Release resources */
void    writer_destroy(Writer *wr);

#endif /* WRITER_H */
