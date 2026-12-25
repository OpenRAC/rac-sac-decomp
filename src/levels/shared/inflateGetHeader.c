/* inflateGetHeader -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the decompressor to store the gzip header it reads in the given structure. Only possible for a stream
 * that accepts gzip data.
 */

typedef struct GzHeader {
    char pad_00[0x38];
    int done;                       /* 0x38 */
} GzHeader;

typedef struct InflateState {
    char pad_00[8];
    int wrap;                       /* 0x08 */
    char pad_0C[0x1C];
    GzHeader *head;                 /* 0x28 */
} InflateState;

typedef struct ZStream {
    char pad_00[0x24];
    InflateState *state;            /* 0x24 */
} ZStream;

int inflateGetHeader(ZStream *stream, GzHeader *header)
{
    InflateState *state;

    if (stream == 0 || stream->state == 0) {
        return -2;
    }
    state = stream->state;
    if ((state->wrap & 2) == 0) {
        return -2;
    }
    state->head = header;
    header->done = 0;
    return 0;
}
