#include "assembler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Build output filename by replacing ".asm" with ".hack". 
   Returns heap-allocated string, or NULL if extension mismatch. */
static char *
make_hack_filename(const char *srcfile)
{
    size_t len = strlen(srcfile);
    if (len < 5 || strcmp(srcfile + len - 4, ".asm") != 0) {
        return NULL;
    }

    char *result = malloc(len + 2);  // replace ".asm" (4 chars) with ".hack" (5 chars), so +1
    if (!result) return NULL;

    memcpy(result, srcfile, len - 4);
    strcpy(result + len - 4, ".hack");
    return result;
}

Assembler *
assembler_new(const char *asmfile)
{
    char *outfile = make_hack_filename(asmfile);
    if (!outfile) {
        fprintf(stderr, "Invalid input: %s (expected .asm)\n", asmfile);
        return NULL;
    }

    Assembler *self = calloc(1, sizeof *self);
    if (!self) {
        free(outfile);
        return NULL;
    }

    self->infile  = strdup(asmfile);
    self->outfile = outfile;
    self->gen     = writer_open(self->infile, self->outfile);

    if (!self->gen) {
        assembler_free(self);
        return NULL;
    }
    return self;
}

void
assembler_run(Assembler *self)
{
    if (self && self->gen) {
        writer_generate(self->gen);
    }
}

void
assembler_free(Assembler *self)
{
    if (!self) return;
    if (self->gen) writer_close(self->gen);
    free(self->infile);
    free(self->outfile);
    free(self);
}

int
main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s program.asm\n", argv[0]);
        return EXIT_FAILURE;
    }

    Assembler *as = assembler_new(argv[1]);
    if (!as) return EXIT_FAILURE;

    assembler_run(as);
    assembler_free(as);
    return EXIT_SUCCESS;
}
