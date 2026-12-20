/* GetByte__19ApeZipDirectoryNodeRi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one byte from the node's stream through its virtual read method and
 * stores it in *out; returns 1 on success, 0 when the read fails.
 */

typedef struct ApeStreamVtable {
    char pad_00[0x18];
    short delta;                    /* 0x18 */
    short index;                    /* 0x1A */
    int (*read)(void *self, void *buf, int size, int flags); /* 0x1C */
} ApeStreamVtable;

typedef struct ApeStream {
    char pad_00[0x110];
    ApeStreamVtable *vtable;        /* 0x110 */
} ApeStream;

typedef struct ApeZipDirectoryNode {
    char pad_00[4];
    ApeStream *stream;              /* 0x04 */
} ApeZipDirectoryNode;

int GetByte__19ApeZipDirectoryNodeRi(ApeZipDirectoryNode *self, int *out)
{
    unsigned char c;
    ApeStream *stream = self->stream;
    ApeStreamVtable *vtable = stream->vtable;

    if (vtable->read((char *)stream + vtable->delta, &c, 1, 0) != 1) {
        return 0;
    }
    *out = c;
    return 1;
}
