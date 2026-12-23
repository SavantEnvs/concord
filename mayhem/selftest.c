/* Known-answer oracle for mayhem/test.sh: built by build.sh with the project's NORMAL flags
 * against the unsanitized libdiscord.a. Each check prints "PASS <name>" or "FAIL <name>". */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "discord.h"
#include "cog-utils.h"
#include "jsmn-find.h"

static int npass, nfail;
#define CHECK(name, cond)                                                     \
    do {                                                                      \
        if (cond) { printf("PASS %s\n", name); ++npass; }                     \
        else { printf("FAIL %s\n", name); ++nfail; }                          \
    } while (0)

int
main(void)
{
    /* jsmn-find */
    {
        const char js[] = "{\"d\":{\"id\":\"42\",\"a\":[7,8]},\"op\":10}";
        jsmn_parser p; jsmntok_t *toks = NULL; unsigned nt = 0;
        jsmnf_loader l; jsmnf_pair *pairs = NULL; unsigned np = 0;
        jsmn_init(&p);
        int ok = jsmn_parse_auto(&p, js, sizeof js - 1, &toks, &nt) > 0;
        jsmnf_init(&l);
        ok = ok && jsmnf_load_auto(&l, js, toks, p.toknext, &pairs, &np) > 0;
        char k_d[] = "d", k_id[] = "id";
        char *const path[] = { k_d, k_id };
        jsmnf_pair *f = ok ? jsmnf_find_path(pairs, js, path, 2) : NULL;
        CHECK("jsmnf_find_path value", f && f->v.len == 2
                                           && !strncmp(js + f->v.pos, "42", 2));
        f = ok ? jsmnf_find(pairs, js, "op", 2) : NULL;
        CHECK("jsmnf_find op", f && f->v.len == 2
                                   && !strncmp(js + f->v.pos, "10", 2));
        CHECK("jsmnf_find missing", ok && !jsmnf_find(pairs, js, "zz", 2));
        free(pairs); free(toks);
    }
    /* cog-utils */
    {
        uint64_t v = 0;
        char s1[] = "123456789012345678";
        CHECK("cog_strtou64", cog_strtou64(s1, strlen(s1), &v) > 0
                                  && v == 123456789012345678ULL);
        char out[32];
        v = 987654321ULL;
        CHECK("cog_u64tostr", cog_u64tostr(out, sizeof out, &v) > 0
                                  && !strcmp(out, "987654321"));
        const char ts[] = "2021-01-01T00:00:00.000000+00:00";
        v = 0;
        CHECK("cog_iso8601_to_unix_ms",
              cog_iso8601_to_unix_ms(ts, strlen(ts), &v) > 0
                  && v == 1609459200000ULL);
    }
    /* gencodecs decoders / encoders */
    {
        const char js[] = "{\"id\":\"80351110224678912\",\"username\":\"Nelly\","
                          "\"discriminator\":\"1337\",\"bot\":true}";
        struct discord_user u;
        discord_user_init(&u);
        size_t n = discord_user_from_json(js, sizeof js - 1, &u);
        CHECK("user decode", n > 0 && u.id == 80351110224678912ULL
                                 && u.username && !strcmp(u.username, "Nelly")
                                 && u.bot);
        char out[1024];
        size_t m = discord_user_to_json(out, sizeof out, &u);
        CHECK("user encode", m > 0 && strstr(out, "\"Nelly\"")
                                 && strstr(out, "80351110224678912"));
        discord_user_cleanup(&u);
    }
    {
        const char js[] = "{\"id\":\"1\",\"channel_id\":\"2\",\"content\":\"hello world\","
                          "\"author\":{\"id\":\"3\",\"username\":\"bob\"},"
                          "\"timestamp\":\"2021-01-01T00:00:00.000000+00:00\"}";
        struct discord_message msg;
        discord_message_init(&msg);
        size_t n = discord_message_from_json(js, sizeof js - 1, &msg);
        CHECK("message decode", n > 0 && msg.channel_id == 2
                                    && msg.content
                                    && !strcmp(msg.content, "hello world"));
        CHECK("message author", msg.author && msg.author->id == 3
                                    && !strcmp(msg.author->username, "bob"));
        CHECK("message timestamp", msg.timestamp == 1609459200000ULL);
        discord_message_cleanup(&msg);
        struct discord_message bad;
        discord_message_init(&bad);
        CHECK("message garbage rejected",
              discord_message_from_json("not json", 8, &bad) == 0);
        discord_message_cleanup(&bad);
    }
    printf("SUMMARY pass=%d fail=%d\n", npass, nfail);
    return nfail ? 1 : 0;
}
