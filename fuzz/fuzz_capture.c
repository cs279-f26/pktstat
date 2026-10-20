/* libFuzzer harness for capture_parse(): the input is a whole capture file. */
#include <stdint.h>
#include <stdlib.h>

#include "capture.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct stats *st = malloc(sizeof *st);

    capture_parse(data, size, st);
    free(st);
    return 0;
}
