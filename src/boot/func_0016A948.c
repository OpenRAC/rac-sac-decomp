/* func_0016A948 -- 160 bytes.
 *
 * A function of the boot executable at 0x0016A948; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives back the name and the data of a node and the node itself. Returns 0.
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
extern const char D_00202118[];

extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);

static __inline__ void Free(void *block, const char *file, int line)
{
    func_00138FD8(D_001B7E50->pool, block, file, line, 0);
}

int func_0016A948(Node *node)
{
    if (node->name) {
        Free(node->name, D_00202118, 90);
        node->name = 0;
    }
    if (node->data) {
        Free(node->data, D_00202118, 98);
        node->data = 0;
    }
    Free(node, D_00202118, 102);
    return 0;
}
