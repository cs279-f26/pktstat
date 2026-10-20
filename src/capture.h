#ifndef PKTSTAT_CAPTURE_H
#define PKTSTAT_CAPTURE_H

#include <stddef.h>
#include <stdint.h>

#define MAX_TYPES 32
#define MAX_SENSORS 256

struct stats {
    unsigned long frames, bytes, bad;
    unsigned sensors_declared;
    unsigned long sensor_frames[MAX_SENSORS];
    unsigned long type_frames[MAX_TYPES];
    unsigned long type_bytes[MAX_TYPES];
};

/* Parses a capture held in memory. Returns 0, or -1 if the header is invalid. */
int capture_parse(const uint8_t *data, size_t size, struct stats *st);
/* The name of a message type, or NULL if it has none. */
const char *type_name(unsigned type);

#endif
