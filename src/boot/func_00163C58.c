/* func_00163C58 -- 224 bytes.
 *
 * A function of the boot executable at 0x00163C58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks the file of the stream for a list through its virtual table, creates the
 * list of the stream if there is none yet, and has func_0016A380 move the nodes
 * of the first into the second. Returns 0 without a file, 43 if the list cannot
 * be allocated, and otherwise the result of the call that failed or came last.
 */

typedef struct System {
    int unk_00;
    void *pool; /* 0x04 */
} System;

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

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)(void *self, struct Node **other);
} VirtualEntry;

typedef struct File {
    char unk_00[0x194];
    VirtualEntry *vtable; /* 0x194 */
} File;

typedef struct Stream {
    char pad_00[0xF8];
    Node *list;                              /* 0xF8 */
    File *file;                              /* 0xFC */
} Stream;

extern System *D_001B7E50;
extern const char D_00201B00[];

extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_0013DA78(void *node);
extern int func_0016A380(Node *list, Node *other);

/* Sets a new list head to its initial values. */
static __inline__ Node *ConstructList(Node *self)
{
    if (self != 0) {
        func_0013DA78(self);
        self->type = 0;
        self->isUpdated = 1;
        self->dataType = 0;
        self->name = 0;
        self->unk_1C = 0;
        self->data = 0;
        self->size = 0;
        self->isUnique = 0;
        self->unk_2C = 0;
    }
    return self;
}

int func_00163C58(Stream *self)
{
    Node *other;
    int result;

    result = 0;
    if (self->file != 0) {
        result = self->file->vtable[3].function((char *)self->file + self->file->vtable[3].delta, &other);
        if (result == 0) {
            if (self->list == 0) {
                self->list = ConstructList(func_00138058(D_001B7E50->pool, sizeof(Node), D_00201B00, 197, 0, 0));
                if (self->list == 0) {
                    return 43;
                }
            }
            result = func_0016A380(self->list, other);
        }
    }
    return result;
}
