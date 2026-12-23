/* Generated gencodecs JSON decoders (X_from_json) over jsmn / jsmn-find.
 * First byte picks the type, the rest is the JSON text. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "discord.h"

#define STRUCTS(X) \
    X(discord_application) X(discord_install_params) X(discord_audit_log) \
    X(discord_auto_moderation_rule) X(discord_create_auto_moderation_rule) \
    X(discord_modify_auto_moderation_rule) X(discord_invite) \
    X(discord_get_invite) X(discord_channel) X(discord_message) \
    X(discord_followed_channel) X(discord_thread_member) \
    X(discord_embed_thumbnail) X(discord_embed_video) \
    X(discord_embed_image) X(discord_embed_provider) \
    X(discord_embed_author) X(discord_embed_footer) X(discord_embed_field) \
    X(discord_embed) X(discord_thread_response_body) \
    X(discord_modify_channel) X(discord_create_message) \
    X(discord_edit_message) X(discord_bulk_delete_messages) \
    X(discord_edit_channel_permissions) X(discord_create_channel_invite) \
    X(discord_follow_news_channel) X(discord_group_dm_add_recipient) \
    X(discord_start_thread_with_message) \
    X(discord_start_thread_without_message) X(discord_list_active_threads) \
    X(discord_emoji) X(discord_create_guild_emoji) \
    X(discord_modify_guild_emoji) X(discord_guild) \
    X(discord_guild_preview) X(discord_guild_widget_settings) \
    X(discord_guild_widget) X(discord_guild_member) X(discord_integration) \
    X(discord_ban) X(discord_welcome_screen) X(discord_prune_count) \
    X(discord_create_guild) X(discord_modify_guild) \
    X(discord_create_guild_channel) X(discord_list_active_guild_threads) \
    X(discord_add_guild_member) X(discord_modify_guild_member) \
    X(discord_modify_current_member) X(discord_modify_current_user_nick) \
    X(discord_create_guild_ban) X(discord_create_guild_role) \
    X(discord_modify_guild_role) X(discord_begin_guild_prune) \
    X(discord_modify_guild_welcome_screen) \
    X(discord_modify_current_user_voice_state) \
    X(discord_modify_user_voice_state) X(discord_guild_scheduled_event) \
    X(discord_create_guild_scheduled_event) \
    X(discord_modify_guild_scheduled_event) X(discord_guild_template) \
    X(discord_create_guild_from_guild_template) \
    X(discord_create_guild_template) X(discord_modify_guild_template) \
    X(discord_stage_instance) X(discord_create_stage_instance) \
    X(discord_modify_stage_instance) X(discord_sticker) \
    X(discord_list_nitro_sticker_packs) X(discord_modify_guild_sticker) \
    X(discord_user) X(discord_modify_current_user) X(discord_create_dm) \
    X(discord_create_group_dm) X(discord_voice_state) X(discord_webhook) \
    X(discord_create_webhook) X(discord_modify_webhook) \
    X(discord_modify_webhook_with_token) X(discord_execute_webhook) \
    X(discord_edit_webhook_message) X(discord_presence_update) \
    X(discord_ready) X(discord_auto_moderation_action_execution) \
    X(discord_thread_list_sync) X(discord_thread_members_update) \
    X(discord_channel_pins_update) X(discord_guild_ban_add) \
    X(discord_guild_ban_remove) X(discord_guild_emojis_update) \
    X(discord_guild_stickers_update) X(discord_guild_integrations_update) \
    X(discord_guild_member_remove) X(discord_guild_member_update) \
    X(discord_guild_members_chunk) X(discord_guild_role_create) \
    X(discord_guild_role_update) X(discord_guild_role_delete) \
    X(discord_guild_scheduled_event_user_add) \
    X(discord_guild_scheduled_event_user_remove) \
    X(discord_integration_delete) X(discord_invite_create) \
    X(discord_invite_delete) X(discord_message_delete) \
    X(discord_message_delete_bulk) X(discord_message_reaction_add) \
    X(discord_message_reaction_remove) \
    X(discord_message_reaction_remove_all) \
    X(discord_message_reaction_remove_emoji) X(discord_typing_start) \
    X(discord_voice_server_update) X(discord_webhooks_update) \
    X(discord_session_start_limit) X(discord_auth_response) \
    X(discord_role) X(discord_team) X(discord_application_command) \
    X(discord_application_command_permission) \
    X(discord_create_global_application_command) \
    X(discord_edit_global_application_command) \
    X(discord_create_guild_application_command) \
    X(discord_edit_guild_application_command) \
    X(discord_bulk_overwrite_guild_application_commands) \
    X(discord_component) X(discord_interaction) \
    X(discord_interaction_response) \
    X(discord_edit_original_interaction_response) \
    X(discord_create_followup_message) X(discord_edit_followup_message)
#define LISTS(X) \
    X(discord_auto_moderation_rules) X(discord_invites) \
    X(discord_channels) X(discord_messages) X(discord_thread_members) \
    X(discord_thread_tags) X(discord_embed_fields) X(discord_embeds) \
    X(discord_attachments) X(discord_emojis) X(discord_guilds) \
    X(discord_guild_members) X(discord_integrations) X(discord_bans) \
    X(discord_guild_scheduled_events) \
    X(discord_guild_scheduled_event_users) X(discord_guild_templates) \
    X(discord_stickers) X(discord_sticker_packs) X(discord_users) \
    X(discord_connections) X(discord_voice_states) \
    X(discord_voice_regions) X(discord_webhooks) X(discord_roles) \
    X(discord_application_commands) \
    X(discord_guild_application_command_permissions) \
    X(discord_application_command_permissions) X(discord_components) \
    X(discord_select_options) X(discord_component_items)

#define COUNT(t) +1
enum { NTYPES = 0 STRUCTS(COUNT) LISTS(COUNT) };

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 2) return -1;
    unsigned which = data[0] % NTYPES;
    size_t len = size - 1;
    /* Gateway text frames are NUL-terminated (curl-websocket.h on_text). */
    char *buf = malloc(len + 1);
    memcpy(buf, data + 1, len);
    buf[len] = '\0';
    unsigned i = 0;
#define CASE(t)                                                               \
    if (which == i++) {                                                       \
        struct t obj;                                                         \
        t##_init(&obj);                                                       \
        t##_from_json(buf, len, &obj);                                        \
        t##_cleanup(&obj);                                                    \
    }
#define LCASE(t)                                                              \
    if (which == i++) {                                                       \
        struct t obj;                                                         \
        memset(&obj, 0, sizeof obj);                                          \
        t##_from_json(buf, len, &obj);                                        \
        t##_cleanup(&obj);                                                    \
    }
    STRUCTS(CASE)
    LISTS(LCASE)
    free(buf);
    return 0;
}
