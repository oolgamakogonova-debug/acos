#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define BUF_START 128

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <pattern> <text> <replacement>\n", argv[0]);
        return 1;
    }

    const char *pat = argv[1];
    const char *txt = argv[2];
    const char *sub = argv[3];

    regex_t r;
    if (regcomp(&r, pat, REG_EXTENDED)) return 1;

    size_t alloc = strlen(txt) + 1;
    if (alloc < BUF_START) alloc = BUF_START;
    char *res = malloc(alloc);
    if (!res) {
        regfree(&r);
        return 1;
    }

    const char *p = txt;
    size_t len = 0;
    regmatch_t m;

    while (regexec(&r, p, 1, &m, 0) == 0) {
        size_t pre = m.rm_so;
        size_t rep = strlen(sub);

        while (len + pre + rep + 1 > alloc) {
            alloc *= 2;
            char *temp = realloc(res, alloc);
            if (!temp) {
                free(res);
                regfree(&r);
                return 1;
            }
            res = temp;
        }

        memcpy(res + len, p, pre);
        len += pre;
        memcpy(res + len, sub, rep);
        len += rep;

        p += m.rm_eo;
    }

    size_t rest = strlen(p);
    if (len + rest + 1 > alloc) {
        char *temp = realloc(res, len + rest + 1);
        if (!temp) {
            free(res);
            regfree(&r);
            return 1;
        }
        res = temp;
    }

    memcpy(res + len, p, rest);
    len += rest;
    res[len] = '\0';

    printf("%s\n", res);

    free(res);
    regfree(&r);
    return 0;
}
