#include "fetch.h"

#include <curl/curl.h>
#include <stdio.h>

enum {
    MAX_FEED_SIZE = 16 * 1024 * 1024,
    CONNECT_TIMEOUT_SECONDS = 3,
    TIMEOUT_SECONDS = 10,
};

static CURL *connection;
static char error[CURL_ERROR_SIZE];
static const char *append_error;

static size_t append_bytes(char *bytes, size_t size, size_t count, void *buffer)
{
    struct buffer *feed = buffer;
    size_t length = size * count;
    if (length > MAX_FEED_SIZE - feed->length) {
        append_error = "the feed is too large";
        return CURL_WRITEFUNC_ERROR;
    }
    if (!buffer_append(feed, bytes, length)) {
        append_error = "out of memory";
        return CURL_WRITEFUNC_ERROR;
    }
    return length;
}

static int check_cancel(void *should_cancel, curl_off_t download_total,
    curl_off_t downloaded, curl_off_t upload_total, curl_off_t uploaded)
{
    (void)download_total;
    (void)downloaded;
    (void)upload_total;
    (void)uploaded;
    return *(volatile sig_atomic_t *)should_cancel != 0;
}

bool fetch_open(void)
{
    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
        return false;
    }
    connection = curl_easy_init();
    if (connection == NULL) {
        curl_global_cleanup();
        return false;
    }

    curl_easy_setopt(connection, CURLOPT_WRITEFUNCTION, append_bytes);
    curl_easy_setopt(connection, CURLOPT_ERRORBUFFER, error);
    curl_easy_setopt(connection, CURLOPT_FAILONERROR, 1L);
    curl_easy_setopt(connection, CURLOPT_TIMEOUT, (long)TIMEOUT_SECONDS);
    curl_easy_setopt(connection, CURLOPT_CONNECTTIMEOUT,
        (long)CONNECT_TIMEOUT_SECONDS);
    curl_easy_setopt(connection, CURLOPT_NOSIGNAL, 1L);
    // An empty string asks for every compression that libcurl can undo.
    curl_easy_setopt(connection, CURLOPT_ACCEPT_ENCODING, "");
    return true;
}

void fetch_cancel_when(volatile sig_atomic_t *should_cancel)
{
    curl_easy_setopt(connection, CURLOPT_XFERINFOFUNCTION, check_cancel);
    // libcurl passes this as a void *, which can't be volatile.
    curl_easy_setopt(connection, CURLOPT_XFERINFODATA, (void *)should_cancel);
    curl_easy_setopt(connection, CURLOPT_NOPROGRESS, 0L);
}

void fetch_close(void)
{
    curl_easy_cleanup(connection);
    curl_global_cleanup();
}

bool fetch(const char *url, struct buffer *buffer)
{
    error[0] = '\0';
    append_error = NULL;
    curl_easy_setopt(connection, CURLOPT_URL, url);
    curl_easy_setopt(connection, CURLOPT_WRITEDATA, buffer);
    CURLcode result = curl_easy_perform(connection);
    if (result == CURLE_OK) {
        return true;
    }
    // libcurl only knows that appending failed, so our reason replaces its own.
    if (append_error != NULL) {
        snprintf(error, sizeof error, "%s", append_error);
    } else if (error[0] == '\0') {
        snprintf(error, sizeof error, "%s", curl_easy_strerror(result));
    }
    return false;
}

const char *fetch_error(void)
{
    return error;
}
