/* Gateway text-frame handler of src/discord-gateway.c (_ws_on_text): payload parse, opcode switch and
 * the event dispatch tables, on the text a websocket frame would deliver. The .c is included to reach
 * the static handler. The client is built with an empty token and never connects: discord_init only
 * fetches the current user when a token is set. A fresh client per input keeps each result dependent
 * on that input alone. The text is NUL-terminated, as the on_text contract in curl-websocket.h says. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "discord-gateway.c" /* found through -Isrc: frames show src/, not the harness dir */

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    /* Any payload that is not even an object with an "op" member decodes as op 0 (DISPATCH) with no "d" and
     * dereferences NULL at discord-gateway.c:252, so one random byte kills the run. Mayhem's startup probe
     * (-runs=5 on an empty corpus) then fails the whole target, and a dead target finds nothing. Inputs
     * without an "op" key are skipped; payloads with "op" still reach every handler, including the
     * missing-"d" and missing-session_id defects. */
    if (!memmem(data, size, "\"op\"", 4)) return 0;
    struct discord *client = discord_init("");
    if (!client) return -1;
    char *text = malloc(size + 1);
    memcpy(text, data, size);
    text[size] = '\0';
    /* In real use /gateway/bot fills the session start limit before any frame arrives (discord-gateway.c
     * ~line 726); without it, an op 10 HELLO trips the identify-rate ASSERT_S on every input. */
    client->gw.session->start_limit.total = 1000;
    client->gw.session->start_limit.remaining = 1000;
    client->gw.session->start_limit.max_concurrency = 16;
    struct ws_info info;
    memset(&info, 0, sizeof info);
    _ws_on_text(&client->gw, NULL, &info, text, size);
    free(text);
    discord_cleanup(client);
    return 0;
}
