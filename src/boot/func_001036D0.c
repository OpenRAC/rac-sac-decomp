/* func_001036D0 -- 260 bytes.
 *
 * A function of the boot executable at 0x001036D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Initialises or destroys the static objects of a source file. For
 * initialization at the default priority 0xFFFF it fills two lists of packet
 * data, each with one chunk, given by its count and address, and a cleared chunk
 * that ends the list, and sets a vector to (0, 0, 0, 1). There is nothing to
 * destroy. The temporary chunk is cleared although both of its words are then set.
 */

typedef struct PacketChunk
{
    unsigned int count;                 /* 0x00: quadwords, 0 ends the list */
    void *address;                      /* 0x04 */
} PacketChunk;

typedef struct {
    float x, y, z, w;
} Vector;

extern unsigned int D_0019F000;
extern char D_0019F010[];
extern unsigned int D_001A4300;
extern char D_001A4310[];
extern PacketChunk D_0023DEE0[2];
extern PacketChunk D_0023DEF0[2];
extern Vector D_0023DF00;
extern void *func_001848AC(void *to, int value, unsigned int size);

/* Stores one chunk in the first entry of a list and clears the second. */
#define SET_CHUNKS(array, chunk, chunk_count, chunk_address) \
    { \
        PacketChunk *out = (array); \
        func_001848AC(&chunk, 0, sizeof(chunk)); \
        chunk.count = (chunk_count); \
        chunk.address = (chunk_address); \
        out[0] = chunk; \
        func_001848AC(&out[1], 0, sizeof(chunk)); \
    }

static __inline__ void SetVector(Vector *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

void func_001036D0(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize) {
        PacketChunk chunk;

        SET_CHUNKS(D_0023DEE0, chunk, D_0019F000, D_0019F010)
        SET_CHUNKS(D_0023DEF0, chunk, D_001A4300, D_001A4310)
        SetVector(&D_0023DF00, 0.0f, 0.0f, 0.0f, 1.0f);
    }
}
