/* cog-utils timestamp and snowflake parsing. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "cog-utils.h"

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 1) return -1;
    char *s = malloc(size + 1);
    memcpy(s, data, size);
    s[size] = '\0';
    uint64_t v = 0;
    char out[64];
    if (cog_iso8601_to_unix_ms(s, size, &v) > 0)
        cog_unix_ms_to_iso8601(out, sizeof out, v);
    if (cog_strtou64(s, size, &v) > 0)
        cog_u64tostr(out, sizeof out, &v);
    free(s);
    return 0;
}
