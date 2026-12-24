/* func_0016A850 -- 244 bytes.
 *
 * A function of the boot executable at 0x0016A850; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills in a node: copies of the name and the data, the type, the type of
 * the data and the marks. Types 3, 4 and 5 of data get one or two more
 * bytes. Returns 0, or 43 when there is no memory.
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

extern char *func_001537C8(const char *text);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern void *func_00184704(void *destination, const void *source, unsigned int size);

int func_0016A850(Node *node, int type, const char *name, const void *data,
                  unsigned int size, int dataType)
{
    unsigned int allocated;

    node->name = func_001537C8(name);
    if (!node->name) return 43;
    allocated = size;
    if (dataType == 3) {
        allocated++;
    } else if (dataType == 4 || dataType == 5) {
        allocated += 2;
    }
    node->data = func_00139130(D_001B7E50->pool, allocated, D_00202118, 52, 0);
    if (!node->data) return 43;
    func_00184704(node->data, data, size);
    node->size = allocated;
    node->type = type;
    node->dataType = dataType;
    node->isUpdated = 1;
    node->isUnique = 0;
    node->unk_2C = 0;
    return 0;
}
