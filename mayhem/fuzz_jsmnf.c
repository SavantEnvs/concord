/* jsmn tokenizer + jsmn-find pair loader + key / path lookup. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "jsmn.h"
#include "jsmn-find.h"

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 1) return -1;
    char *js = malloc(size + 1);
    memcpy(js, data, size);
    js[size] = '\0';

    jsmn_parser parser;
    jsmntok_t *tokens = NULL;
    unsigned ntok = 0;
    jsmn_init(&parser);
    if (jsmn_parse_auto(&parser, js, size, &tokens, &ntok) > 0) {
        jsmnf_loader loader;
        jsmnf_pair *pairs = NULL;
        unsigned npairs = 0;
        jsmnf_init(&loader);
        if (jsmnf_load_auto(&loader, js, tokens, parser.toknext, &pairs,
                            &npairs) > 0) {
            static char k_d[] = "d", k_id[] = "id", k_a[] = "a", k_0[] = "0";
            char *const path[] = { k_d, k_id, k_a, k_0 };
            jsmnf_find(pairs, js, "d", 1);
            jsmnf_find(pairs, js, "op", 2);
            jsmnf_find(pairs, js, "0", 1);
            jsmnf_find_path(pairs, js, path, 2);
            jsmnf_find_path(pairs, js, path, 4);
            /* keys taken from the input itself */
            for (int i = 0; i < pairs->size; ++i) {
                const jsmnf_pair *f = &pairs->fields[i];
                if (f->k.len > 0 && f->k.pos >= 0)
                    jsmnf_find(pairs, js, js + f->k.pos, (int)f->k.len);
            }
        }
        free(pairs);
    }
    free(tokens);
    free(js);
    return 0;
}
