#include "round_trip.h"

#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static const char filename[] = "snapshot.bin";
static const unsigned char payload[] = {'C', 'R', 'T', 0x00, 0xff, '\n'};

static bool write_payload(const char *path) {
    FILE *file = fopen(path, "wb");
    if (!file) return false;
    const size_t written = fwrite(payload, 1, sizeof(payload), file);
    const int closed = fclose(file);
    return written == sizeof(payload) && closed == 0;
}

static bool read_payload(const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) return false;
    unsigned char bytes[sizeof(payload) + 1];
    const size_t count = fread(bytes, 1, sizeof(bytes), file);
    const bool matches = count == sizeof(payload) && feof(file) && !ferror(file) &&
                         memcmp(bytes, payload, sizeof(payload)) == 0;
    return fclose(file) == 0 && matches;
}

static bool contains_payload(const char *path) {
    DIR *directory = opendir(path);
    if (!directory) return false;
    bool found = false;
    struct dirent *entry;
    while ((entry = readdir(directory)) != NULL) {
        if (strcmp(entry->d_name, filename) == 0) {
            found = true;
            break;
        }
    }
    return closedir(directory) == 0 && found;
}

bool filesystem_round_trip(void) {
    const char *parent = getenv("TMPDIR");
    if (!parent || !*parent) parent = P_tmpdir;

    char directory[PATH_MAX];
    const int length = snprintf(directory, sizeof(directory), "%s/crt-filesystem-XXXXXX", parent);
    if (length < 0 || (size_t)length >= sizeof(directory)) {
        fputs("filesystem: temporary path is too long\n", stderr);
        return false;
    }
    if (!mkdtemp(directory)) {
        perror("filesystem: mkdtemp");
        return false;
    }

    char path[sizeof(directory) + sizeof(filename)];
    snprintf(path, sizeof(path), "%s/%s", directory, filename);
    const bool verified = write_payload(path) && read_payload(path) && contains_payload(directory);
    if (!verified) fputs("filesystem: byte round-trip or directory listing failed\n", stderr);

    const bool unlinked = unlink(path) == 0 || errno == ENOENT;
    const bool removed = rmdir(directory) == 0;
    struct stat status;
    const bool absent = stat(directory, &status) == -1 && errno == ENOENT;
    if (!unlinked || !removed || !absent) {
        fputs("filesystem: temporary directory cleanup failed\n", stderr);
        return false;
    }
    return verified;
}
