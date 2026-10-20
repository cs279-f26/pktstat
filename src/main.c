#include <stdio.h>
#include <stdlib.h>

#include "capture.h"

#define MAX_CAPTURE (64L * 1024 * 1024)

static uint8_t *read_file(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    uint8_t *buf;
    long len;

    if (f == NULL || fseek(f, 0, SEEK_END) != 0 || (len = ftell(f)) < 0 || len > MAX_CAPTURE
        || fseek(f, 0, SEEK_SET) != 0 || (buf = malloc(len > 0 ? (size_t)len : 1)) == NULL) {
        if (f != NULL)
            fclose(f);
        return NULL;
    }
    *size = fread(buf, 1, (size_t)len, f);
    fclose(f);
    return buf;
}

int main(int argc, char **argv)
{
    struct stats *st;
    uint8_t *data;
    size_t size;
    unsigned busiest = 0;

    if (argc != 2) {
        fputs("usage: pktstat <capture>\n", stderr);
        return 2;
    }
    if ((data = read_file(argv[1], &size)) == NULL) {
        fprintf(stderr, "pktstat: cannot read %s\n", argv[1]);
        return 1;
    }
    st = malloc(sizeof *st);
    if (st == NULL || capture_parse(data, size, st) != 0) {
        fprintf(stderr, "pktstat: %s is not a capture file\n", argv[1]);
        return 1;
    }
    printf("frames %lu  bytes %lu  bad %lu\n", st->frames, st->bytes, st->bad);
    for (unsigned t = 0; t < MAX_TYPES; t++) {
        const char *name = type_name(t);
        if (st->type_frames[t] > 0)
            printf("type %2u (%s)  frames %5lu  bytes %6lu\n", t, name != NULL ? name : "?",
                   st->type_frames[t], st->type_bytes[t]);
    }
    for (unsigned s = 1; s < MAX_SENSORS; s++)
        if (st->sensor_frames[s] > st->sensor_frames[busiest])
            busiest = s;
    if (st->frames > 0)
        printf("busiest sensor 0x%02x (%lu frames)\n", busiest, st->sensor_frames[busiest]);
    free(st);
    free(data);
    return 0;
}
