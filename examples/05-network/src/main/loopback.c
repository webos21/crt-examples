#include "loopback.h"

#define CURL_STATICLIB
#include <curl/curl.h>

#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static const char request_line[] = "GET /health HTTP/1.1\r\n";
static const char expected_body[] = "CRT loopback\n";

struct fixture {
    int listener;
    bool reply;
    bool handled_request;
};

struct response {
    char body[sizeof(expected_body) - 1];
    size_t length;
    long status;
};

static int open_listener(unsigned *port) {
    const int listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) return -1;

    struct sockaddr_in address = {0};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t size = sizeof(address);
    if (bind(listener, (const struct sockaddr *)&address, size) != 0 ||
        listen(listener, 1) != 0 ||
        getsockname(listener, (struct sockaddr *)&address, &size) != 0) {
        perror("network: setting up loopback listener");
        close(listener);
        return -1;
    }
    *port = ntohs(address.sin_port);
    return listener;
}

static bool can_read(int fd) {
    struct pollfd wait = {.fd = fd, .events = POLLIN};
    return poll(&wait, 1, 4000) == 1 && (wait.revents & (POLLIN | POLLHUP)) != 0;
}

static bool read_request(int peer) {
    char request[1024];
    size_t length = 0;
    while (length < sizeof(request) - 1 && can_read(peer)) {
        const ssize_t count = recv(peer, request + length, sizeof(request) - length - 1, 0);
        if (count <= 0) return false;
        length += (size_t)count;
        request[length] = '\0';
        if (strstr(request, "\r\n\r\n")) {
            return strncmp(request, request_line, sizeof(request_line) - 1) == 0;
        }
    }
    return false;
}

static bool send_response(int peer) {
    char response[128];
    const int length = snprintf(response, sizeof(response),
                                "HTTP/1.1 200 OK\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n%s",
                                sizeof(expected_body) - 1, expected_body);
    if (length < 0 || (size_t)length >= sizeof(response)) return false;
#if defined(_WIN32)
    // Winsock does not support MSG_DONTWAIT. The loopback client is waiting for this small reply.
    const int send_flags = MSG_NOSIGNAL;
#else
    const int send_flags = MSG_NOSIGNAL | MSG_DONTWAIT;
#endif
    size_t sent = 0;
    while (sent < (size_t)length) {
        const ssize_t count = send(peer, response + sent, (size_t)length - sent, send_flags);
        if (count <= 0) return false;
        sent += (size_t)count;
    }
    return true;
}

static void *serve_request(void *data) {
    struct fixture *fixture = data;
    if (!can_read(fixture->listener)) return NULL;
    const int peer = accept(fixture->listener, NULL, NULL);
    if (peer < 0) return NULL;

    if (read_request(peer)) {
        if (fixture->reply) {
            fixture->handled_request = send_response(peer);
        } else {
            // Hold the connection open until libcurl reaches its own deadline and closes it.
            char extra;
            fixture->handled_request = can_read(peer) && recv(peer, &extra, 1, 0) == 0;
        }
    }
    close(peer);
    return NULL;
}

static size_t collect_body(char *bytes, size_t size, size_t count, void *data) {
    struct response *response = data;
    // libcurl delivers the body as a sequence of bytes, which may span several callbacks.
    if (size != 1 || count > sizeof(response->body) - response->length) return CURL_WRITEFUNC_ERROR;
    memcpy(response->body + response->length, bytes, count);
    response->length += count;
    return count;
}

static CURLcode fetch(unsigned port, long timeout_ms, struct response *response) {
    char url[64];
    snprintf(url, sizeof(url), "http://127.0.0.1:%u/health", port);
    CURL *curl = curl_easy_init();
    if (!curl) return CURLE_FAILED_INIT;

    CURLcode result = CURLE_FAILED_INIT;
    if (curl_easy_setopt(curl, CURLOPT_URL, url) == CURLE_OK &&
        curl_easy_setopt(curl, CURLOPT_NOPROXY, "*") == CURLE_OK &&
        curl_easy_setopt(curl, CURLOPT_HTTP_VERSION, (long)CURL_HTTP_VERSION_1_1) == CURLE_OK &&
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L) == CURLE_OK &&
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, timeout_ms) == CURLE_OK &&
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, collect_body) == CURLE_OK &&
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response) == CURLE_OK) {
        result = curl_easy_perform(curl);
        if (result == CURLE_OK) result = curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response->status);
    }
    curl_easy_cleanup(curl);
    return result;
}

static bool verify_exchange(bool reply) {
    unsigned port;
    struct fixture fixture = {.listener = open_listener(&port), .reply = reply};
    if (fixture.listener < 0) {
        fputs("network: loopback listener failed\n", stderr);
        return false;
    }

    pthread_t server;
    const int error = pthread_create(&server, NULL, serve_request, &fixture);
    if (error != 0) {
        fprintf(stderr, "network: pthread_create: %s\n", strerror(error));
        close(fixture.listener);
        return false;
    }

    struct response response = {0};
    const CURLcode result = fetch(port, reply ? 3000L : 750L, &response);
    const int joined = pthread_join(server, NULL);
    if (joined != 0) {
        fprintf(stderr, "network: pthread_join: %s\n", strerror(joined));
        abort();
    }
    const bool closed = close(fixture.listener) == 0;

    const bool expected = reply ? result == CURLE_OK && response.status == 200 &&
                                  response.length == sizeof(response.body) &&
                                  memcmp(response.body, expected_body, sizeof(response.body)) == 0
                                : result == CURLE_OPERATION_TIMEDOUT && response.length == 0;
    if (!expected || !fixture.handled_request || !closed) {
        fprintf(stderr, "network: %s check failed (curl: %s, status: %ld, body bytes: %zu, fixture: %s)\n",
                reply ? "HTTP response" : "timeout", curl_easy_strerror(result), response.status,
                response.length, fixture.handled_request ? "complete" : "incomplete");
        return false;
    }
    return true;
}

bool verify_loopback_http(void) {
    const CURLcode result = curl_global_init(CURL_GLOBAL_DEFAULT);
    if (result != CURLE_OK) {
        fprintf(stderr, "network: curl_global_init: %s\n", curl_easy_strerror(result));
        return false;
    }
    const bool ok = verify_exchange(true) && verify_exchange(false);
    curl_global_cleanup();
    return ok;
}
