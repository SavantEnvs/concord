/* Decode with X_from_json, then re-encode with X_to_json into a bounded buffer. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "discord.h"

#define STRUCTS(X) \
    X(discord_application) X(discord_audit_log) X(discord_invite) \
    X(discord_channel) X(discord_message) X(discord_thread_member) \
    X(discord_embed) X(discord_emoji) X(discord_guild) \
    X(discord_guild_member) X(discord_integration) X(discord_ban) \
    X(discord_guild_scheduled_event) X(discord_guild_template) \
    X(discord_stage_instance) X(discord_sticker) X(discord_user) \
    X(discord_voice_state) X(discord_webhook) X(discord_presence_update) \
    X(discord_role) X(discord_team) X(discord_application_command) \
    X(discord_component) X(discord_interaction) X(discord_create_message) \
    X(discord_edit_message) X(discord_modify_channel) \
    X(discord_modify_guild) X(discord_execute_webhook) \
    X(discord_create_guild_scheduled_event) \
    X(discord_interaction_response)

#define COUNT(t) +1
enum { NTYPES = 0 STRUCTS(COUNT) };

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 2) return -1;
    unsigned which = data[0] % NTYPES;
    size_t len = size - 1;
    char *buf = malloc(len + 1);
    memcpy(buf, data + 1, len);
    buf[len] = '\0';
    enum { OUTSZ = 1 << 16 };
    char *out = malloc(OUTSZ);
    unsigned i = 0;
#define CASE(t)                                                               \
    if (which == i++) {                                                       \
        struct t obj;                                                         \
        t##_init(&obj);                                                       \
        if (t##_from_json(buf, len, &obj) > 0)                                \
            t##_to_json(out, OUTSZ, &obj);                                    \
        t##_cleanup(&obj);                                                    \
    }
    STRUCTS(CASE)
    free(out);
    free(buf);
    return 0;
}
