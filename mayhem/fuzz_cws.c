/* WebSocket frame parser of curl-websocket.c, fed raw bytes as curl would
 * deliver them to its CURLOPT_WRITEFUNCTION. No network: cws_new only builds the
 * easy handle. The .c is included to reach the static receive function. */
#include <curl/curl.h>
#include "curl-websocket.c"

static void on_text(void *d, CURL *e, const char *t, size_t n) { (void)d; (void)e; (void)t; (void)n; }
static void on_bin(void *d, CURL *e, const void *t, size_t n) { (void)d; (void)e; (void)t; (void)n; }

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct cws_callbacks cbs;
    memset(&cbs, 0, sizeof cbs);
    cbs.on_text = on_text;
    cbs.on_binary = on_bin;
    CURL *easy = cws_new("ws://127.0.0.1:1/", NULL, &cbs);
    if (!easy) return -1;
    struct cws_data *priv = NULL;
    curl_easy_getinfo(easy, CURLINFO_PRIVATE, (char **)&priv);
    /* split into two deliveries to exercise partial-frame state */
    size_t half = size / 2;
    if (half) _cws_receive_data((const char *)data, 1, half, priv);
    if (size - half) _cws_receive_data((const char *)data + half, 1, size - half, priv);
    cws_free(easy);
    return 0;
}
