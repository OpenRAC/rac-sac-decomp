/* BeginVertices__14AglPrimCmndBuf11AgxPrimTypei -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a begin-vertices command and reserves the vertices, returning a
 * small writer that holds the vertex pointer and count.
 */

struct AglPrimCmndBuf {
    char pad_00[0x2C];
    unsigned short count;       /* 0x2C */
};

struct AglPrimVertices {
    unsigned char *vertices;    /* 0x0 */
    unsigned short count;       /* 0x4 */
    unsigned short used;        /* 0x6 */
};

extern void AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(
    struct AglPrimCmndBuf *self, int command, unsigned char tag,
    unsigned int word0, unsigned int word1);
extern unsigned char *AllocVertices__14AglPrimCmndBufUs(struct AglPrimCmndBuf *self,
                                                       unsigned short count);

/* The writer class is returned in memory through the hidden result pointer. */
struct AglPrimVertices *BeginVertices__14AglPrimCmndBuf11AgxPrimTypei(
    struct AglPrimVertices *result, struct AglPrimCmndBuf *self, unsigned char type,
    int count)
{
    unsigned short n;

    AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(self, 8, type, count,
                                                              self->count);
    n = count;
    result->vertices = AllocVertices__14AglPrimCmndBufUs(self, n);
    result->count = n;
    result->used = 0;
    return result;
}
