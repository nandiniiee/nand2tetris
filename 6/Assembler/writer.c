#include "writer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- Lookup tables ---------- */

typedef struct {
    const char *key;
    const char *val;
} LookupEntry;

/* dest field */
static const LookupEntry DEST_MAP[] = {
    {"",   "000"}, {"M",   "001"}, {"D",   "010"}, {"MD",  "011"},
    {"A",  "100"}, {"AM",  "101"}, {"AD",  "110"}, {"AMD", "111"}
};
static const size_t DEST_SIZE = sizeof DEST_MAP / sizeof *DEST_MAP;

/* comp field */
static const LookupEntry COMP_MAP[] = {
    {"0",   "0101010"}, {"1",    "0111111"}, {"-1",   "0111010"},
    {"D",   "0001100"}, {"A",    "0110000"}, {"!D",   "0001101"},
    {"!A",  "0110001"}, {"-D",   "0001111"}, {"-A",   "0110011"},
    {"D+1", "0011111"}, {"A+1",  "0110111"}, {"D-1",  "0001110"},
    {"A-1", "0110010"}, {"D+A",  "0000010"}, {"D-A",  "0010011"},
    {"A-D", "0000111"}, {"D&A",  "0000000"}, {"D|A",  "0010101"},
    {"M",   "1110000"}, {"!M",   "1110001"}, {"-M",   "1110011"},
    {"M+1", "1110111"}, {"M-1",  "1110010"}, {"D+M",  "1000010"},
    {"D-M", "1010011"}, {"M-D",  "1000111"}, {"D&M",  "1000000"},
    {"D|M", "1010101"}
};
static const size_t COMP_SIZE = sizeof COMP_MAP / sizeof *COMP_MAP;

/* jump field */
static const LookupEntry JUMP_MAP[] = {
    {"",    "000"}, {"JGT", "001"}, {"JEQ", "010"}, {"JGE", "011"},
    {"JLT", "100"}, {"JNE", "101"}, {"JLE", "110"}, {"JMP", "111"}
};
static const size_t JUMP_SIZE = sizeof JUMP_MAP / sizeof *JUMP_MAP;

/* ---------- Helpers ---------- */

static const char *find_bits(const LookupEntry *map, size_t n, const char *mnemonic) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(map[i].key, mnemonic) == 0) {
            return map[i].val;
        }
    }
    return NULL;
}

/* Turn an A- or C-instruction into its 16-bit binary form */
static char *encode_instruction(const char *instr) {
    if (instr[0] == '@') {
        /* A-instruction */
        int val = atoi(instr + 1);
        char *buf = (char *)malloc(17);
        if (!buf) exit(EXIT_FAILURE);
        buf[16] = '\0';
        for (int i = 15; i >= 0; i--) {
            buf[i] = (val & 1) ? '1' : '0';
            val >>= 1;
        }
        return buf;
    }

    /* C-instruction */
    char dest[4] = "", comp[8] = "", jump[4] = "";
    const char *eq = strchr(instr, '=');
    const char *sc = strchr(instr, ';');

    if (eq) {
        size_t dlen = (size_t)(eq - instr);
        strncpy(dest, instr, dlen);
        dest[dlen] = '\0';
        size_t clen = sc ? (size_t)(sc - eq - 1) : strlen(eq + 1);
        strncpy(comp, eq + 1, clen);
        comp[clen] = '\0';
    } else {
        size_t clen = sc ? (size_t)(sc - instr) : strlen(instr);
        strncpy(comp, instr, clen);
        comp[clen] = '\0';
    }
    if (sc) {
        strcpy(jump, sc + 1);
    }

    const char *c_bits = find_bits(COMP_MAP, COMP_SIZE, comp);
    const char *d_bits = find_bits(DEST_MAP, DEST_SIZE, dest);
    const char *j_bits = find_bits(JUMP_MAP, JUMP_SIZE, jump);

    if (!c_bits || !d_bits || !j_bits) {
        fprintf(stderr, "Invalid C-instruction: %s\n", instr);
        exit(EXIT_FAILURE);
    }

    char *result = (char *)malloc(17);
    if (!result) exit(EXIT_FAILURE);
    snprintf(result, 17, "111%s%s%s", c_bits, d_bits, j_bits);
    return result;
}

/* ---------- Public API ---------- */

Writer *writer_create(const char *asm_path, const char *hack_path) {
    Writer *wr = (Writer *)malloc(sizeof *wr);
    if (!wr) { perror("malloc"); exit(EXIT_FAILURE); }

    wr->parser = parser_create(asm_path);
    wr->out_fp = fopen(hack_path, "w");
    if (!wr->out_fp) { perror("fopen"); exit(EXIT_FAILURE); }

    return wr;
}

void writer_write(Writer *wr) {
    while (parser_has_more(wr->parser)) {
        char *inst = parser_advance(wr->parser);
        char *bits = encode_instruction(inst);
        fprintf(wr->out_fp, "%s\n", bits);
        free(bits);
    }
    fflush(wr->out_fp);
}

void writer_destroy(Writer *wr) {
    if (!wr) return;
    fclose(wr->out_fp);
    parser_destroy(wr->parser);
    free(wr);
}
