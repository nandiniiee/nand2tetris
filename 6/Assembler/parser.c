#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE      256
#define INIT_CMD_CAP  128
#define INIT_LAB_CAP   64

/* --- Utility Helpers --- */

/* Remove whitespace at both ends */
static char *strip_ws(char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    if (!*s) return s;
    char *e = s + strlen(s) - 1;
    while (e > s && isspace((unsigned char)*e)) e--;
    e[1] = '\0';
    return s;
}

/* Remove comments starting with '//' and CR */
static void remove_comment(char *s) {
    char *c = strstr(s, "//");
    if (c) *c = '\0';
    if ((c = strchr(s, '\r'))) *c = '\0';
}

/* Expand commands array if necessary */
static void push_cmd(Parser *ps, const char *cmd) {
    if (ps->cmd_count == ps->cmd_cap) {
        ps->cmd_cap *= 2;
        ps->cmds = realloc(ps->cmds, ps->cmd_cap * sizeof *ps->cmds);
    }
    ps->cmds[ps->cmd_count++] = strdup(cmd);
}

/* Lookup label index by name */
static int label_index(Parser *ps, const char *name) {
    for (int i = 0; i < ps->lab_count; i++) {
        if (strcmp(ps->labs[i].key, name) == 0) return i;
    }
    return -1;
}

/* Insert or update a label */
static void label_put(Parser *ps, const char *name, const char *val) {
    int idx = label_index(ps, name);
    if (idx >= 0) {
        free(ps->labs[idx].val);
        ps->labs[idx].val = strdup(val);
    } else {
        if (ps->lab_count == ps->lab_cap) {
            ps->lab_cap *= 2;
            ps->labs = realloc(ps->labs, ps->lab_cap *sizeof *ps->labs);
        }
        ps->labs[ps->lab_count].key = strdup(name);
        ps->labs[ps->lab_count].val = strdup(val);
        ps->lab_count++;
    }
}

/* Resolve symbols into addresses, allocating new ones if required */
static const char *resolve(Parser *ps, const char *sym) {
    int idx = label_index(ps, sym);
    if (idx >= 0) return ps->labs[idx].val;

    char buf[16];
    snprintf(buf, sizeof buf, "@%d", ps->next_var++);
    label_put(ps, sym, buf);
    return ps->labs[ps->lab_count - 1].val;
}

/* Load predefined symbols */
static void preload(Parser *ps) {
    label_put(ps, "SP",     "@0");
    label_put(ps, "LCL",    "@1");
    label_put(ps, "ARG",    "@2");
    label_put(ps, "THIS",   "@3");
    label_put(ps, "THAT",   "@4");

    for (int i = 0; i <= 15; i++) {
        char key[8], val[8];
        snprintf(key, sizeof key, "R%d", i);
        snprintf(val, sizeof val, "@%d", i);
        label_put(ps, key, val);
    }

    label_put(ps, "SCREEN", "@16384");
    label_put(ps, "KBD",    "@24576");
}

/* --- Public API --- */

Parser *parser_new(const char *fname) {
    Parser *ps = calloc(1, sizeof *ps);
    ps->cmd_cap  = INIT_CMD_CAP;
    ps->cmds     = malloc(ps->cmd_cap * sizeof *ps->cmds);
    ps->cmd_count= 0;
    ps->idx      = 0;

    ps->lab_cap  = INIT_LAB_CAP;
    ps->labs     = malloc(ps->lab_cap * sizeof *ps->labs);
    ps->lab_count= 0;
    ps->next_var = 16;

    preload(ps);

    ps->fp = fopen(fname, "r");
    if (!ps->fp) {
        perror("fopen");
        free(ps);
        return NULL;
    }

    char line[BUF_SIZE];
    int instr_num = 0;

    /* First pass: collect labels */
    while (fgets(line, sizeof line, ps->fp)) {
        remove_comment(line);
        char *t = strip_ws(line);
        if (*t == '\0') continue;
        if (*t == '(') {
            int len = strlen(t) - 2;
            char name[BUF_SIZE];
            memcpy(name, t + 1, len);
            name[len] = '\0';
            char addr[16];
            snprintf(addr, sizeof addr, "@%d", instr_num);
            label_put(ps, name, addr);
        } else {
            instr_num++;
        }
    }

    /* Second pass: collect instructions */
    rewind(ps->fp);
    while (fgets(line, sizeof line, ps->fp)) {
        remove_comment(line);
        char *t = strip_ws(line);
        if (*t == '\0' || *t == '(') continue;

        if (*t == '@') {
            if (isdigit((unsigned char)t[1])) {
                push_cmd(ps, t);
            } else {
                const char *addr = resolve(ps, t + 1);
                push_cmd(ps, addr);
            }
        } else {
            push_cmd(ps, t);
        }
    }

    rewind(ps->fp);
    return ps;
}

bool parser_more(Parser *ps) {
    return ps->idx < ps->cmd_count;
}

char *parser_next(Parser *ps) {
    if (ps->idx < ps->cmd_count) {
        return ps->cmds[ps->idx++];
    }
    return NULL;
}

char *parser_peek(Parser *ps) {
    if (ps->idx > 0) {
        return ps->cmds[ps->idx - 1];
    }
    return NULL;
}

char *parser_lookup(Parser *ps, const char *instr) {
    int idx = label_index(ps, instr + (*instr == '@'));
    return (idx >= 0) ? ps->labs[idx].val : NULL;
}

void parser_free(Parser *ps) {
    if (!ps) return;
    fclose(ps->fp);
    for (int i = 0; i < ps->cmd_count; i++) {
        free(ps->cmds[i]);
    }
    free(ps->cmds);
    for (int i = 0; i < ps->lab_count; i++) {
        free(ps->labs[i].key);
        free(ps->labs[i].val);
    }
    free(ps->labs);
    free(ps);
}
