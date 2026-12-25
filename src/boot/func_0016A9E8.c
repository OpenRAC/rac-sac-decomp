/* func_0016A9E8 -- 236 bytes.
 *
 * A function of the boot executable at 0x0016A9E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Replaces the data of a node by a copy of the data given and marks the node
 * as updated. Data of the same size and contents is kept. Returns 0, or 43
 * when there is no memory.
 */

typedef struct Node {
    struct Node *next;          /* 0x00 */
    struct Node *prev;          /* 0x04 */
    void *unk_08;               /* 0x08 */
    int type;                   /* 0x0C */
    int dataType;               /* 0x10 */
    char *name;                 /* 0x14 */
    void *data;                 /* 0x18 */
    int unk_1C;                 /* 0x1C */
    unsigned int size;          /* 0x20 */
    int isUpdated;              /* 0x24 */
    int isUnique;               /* 0x28 */
    int unk_2C;                 /* 0x2C */
} Node;

typedef struct Globals {
    int unk_00;
    void *pool;                 /* 0x04 */
} Globals;

extern Globals *D_001B7E50;

extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int flags);
extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern int func_00184670(const void *a, const void *b, unsigned int size);

int func_0016A9E8(Node *node, const void *data, unsigned int size)
{
    if (node->size == size && !func_00184670(node->data, data, size)) {
        node->isUpdated = 1;
        return 0;
    }
    if (node->data) {
        func_00138FD8(D_001B7E50->pool, node->data, "../src/fmod_metadata.cpp", 140, 0);
        node->data = 0;
    }
    node->data = func_00138058(D_001B7E50->pool, size, "../src/fmod_metadata.cpp", 144, 0, 0);
    if (!node->data) return 43;
    func_00184704(node->data, data, size);
    node->size = size;
    node->isUpdated = 1;
    return 0;
}
