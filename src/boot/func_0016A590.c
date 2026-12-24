/* func_0016A590 -- 704 bytes.
 *
 * A function of the boot executable at 0x0016A590; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds a named piece of data to a circular list. When it is to be unique and
 * a node of the same name and type exists, that node receives the data and
 * is marked as updated. Otherwise a new node with copies of the name and the
 * data is linked in at the end of the list; types 3, 4 and 5 of data get one
 * or two more bytes. Returns 0, or 43 when there is no memory for the node or
 * for the data of an existing node; a failure to copy the name or the data
 * into a new node is ignored. The retail code tests isUnique again after the
 * search and tests the new block twice. The 16 bytes behind it are a second
 * function that sets up an empty list.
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

extern int func_00153490(const char *a, const char *b);
extern char *func_001537C8(const char *text);
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int flags);
extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern int func_00184670(const void *a, const void *b, unsigned int size);
extern void func_0013DA78(Node *node);

static __inline__ int Init(Node *node, int type, const char *name, const void *data,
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

static __inline__ int SetData(Node *node, const void *data, unsigned int size)
{
    if (node->size == size && !func_00184670(node->data, data, size)) {
        node->isUpdated = 1;
        return 0;
    }
    if (node->data) {
        func_00138FD8(D_001B7E50->pool, node->data, D_00202118, 140, 0);
        node->data = 0;
    }
    node->data = func_00138058(D_001B7E50->pool, size, D_00202118, 144, 0, 0);
    if (!node->data) return 43;
    func_00184704(node->data, data, size);
    node->size = size;
    node->isUpdated = 1;
    return 0;
}

static __inline__ void Construct(Node *node)
{
    func_0013DA78(node);
    node->type = 0;
    node->dataType = 0;
    node->name = 0;
    node->unk_1C = 0;
    node->data = 0;
    node->size = 0;
    node->isUnique = 0;
    node->unk_2C = 0;
    node->isUpdated = 1;
}

static __inline__ void InsertBefore(Node *node, Node *position)
{
    node->prev = position->prev;
    node->next = position;
    position->prev = node;
    node->prev->next = node;
}

int func_0016A590(Node *list, int type, const char *name, const void *data,
                  unsigned int size, int dataType, int isUnique)
{
    Node *node = 0;
    Node *current;
    int result;

    if (isUnique) {
        for (current = list->next;; current = current->next) {
            if (current == list) {
                node = 0;
                break;
            }
            node = current;
            if (!func_00153490(node->name, name) && node->type == type) break;
        }
    }
    if (node && isUnique) {
        result = SetData(node, data, size);
    } else {
        Node *created;
        node = created = func_00138058(D_001B7E50->pool, sizeof(Node), D_00202118, 495, 0, 0);
        if (created) Construct(created);
        if (!node) return 43;
        Init(node, type, name, data, size, dataType);
        InsertBefore(node, list);
        result = 0;
    }
    if (isUnique) node->isUnique = 1;
    return result;
}

void func_0016A840(Node *node)
{
    node->next = node;
    node->prev = node;
    node->unk_08 = 0;
}
