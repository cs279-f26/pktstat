#include "capture.h"

#include <string.h>

static const char *const names[MAX_TYPES] = {
    [0] = "PING", [1] = "HELLO", [2] = "BYE", [5] = "CONFIG",
    [7] = "TELEMETRY", [8] = "BATTERY", [12] = "GPS", [31] = "ALARM",
};

const char *type_name(unsigned type)
{
    return type < MAX_TYPES ? names[type] : NULL;
}

static unsigned u16le(const uint8_t *p)
{
    return (unsigned)p[0] | (unsigned)p[1] << 8;
}

static void count(struct stats *st, unsigned sensor, unsigned type, unsigned length)
{
    st->frames++;
    st->bytes += length;
    st->sensor_frames[sensor]++;
    if (type >= MAX_TYPES) {
        st->bad++;
        return;
    }
    st->type_frames[type]++;
    st->type_bytes[type] += length;
}

int capture_parse(const uint8_t *data, size_t size, struct stats *st)
{
    size_t off = 8;

    memset(st, 0, sizeof *st);
    if (size < 8 || memcmp(data, "PKTS", 4) != 0 || u16le(data + 4) != 1)
        return -1;
    st->sensors_declared = u16le(data + 6);
    while (off + 4 <= size) {
        unsigned sensor = data[off], type = data[off + 1], length = u16le(data + off + 2);

        off += 4;
        if (length > size - off) {
            st->bad++;   /* a payload running past the end of the file */
            return 0;
        }
        count(st, sensor, type, length);
        off += length;
    }
    if (off < size)
        st->bad++;   /* a truncated record header */
    return 0;
}
