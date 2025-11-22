#ifndef PARSER_H
#define PARSER_H

#include <stdbool.h>
#include <stdio.h>

/* One symbol: name → value */
typedef struct {
    char *key;
    char *val;
} Symbol;

/* Parser state */
typedef struct {
    FILE    *fp;
    char   **cmds;
    int      cmd_count, cmd_cap;
    int      idx, next_var;
    Symbol  *labs;
    int      lab_count, lab_cap;
} Parser;

/* API */
Parser *parser_new(const char *fname);
bool     parser_more(Parser *ps);
char    *parser_next(Parser *ps);
char    *parser_peek(Parser *ps);
char    *parser_lookup(Parser *ps, const char *instr);
void     parser_free(Parser *ps);

#endif /* PARSER_H */
