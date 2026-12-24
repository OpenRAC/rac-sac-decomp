/* func_00163E60 -- 268 bytes.
 *
 * A function of the boot executable at 0x00163E60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates the list of a stream if there is none yet, returning 43 if it cannot be
 * allocated, then has func_0016A590 add a named piece of data to it and returns
 * the result.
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

typedef struct Stream {
    char pad_00[0xF8];
    Node *list;                              /* 0xF8 */
} Stream;

extern System *D_001B7E50;
extern const char D_00201B00[];

extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_0013DA78(void *node);
extern int func_0016A590(Node *list, int type, const char *name, const void *data, unsigned int size, int dataType, int isUnique);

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

int func_00163E60(Stream *self, int type, const char *name, const void *data, unsigned int size, int dataType, int isUnique)
{
    if (self->list == 0) {
        self->list = ConstructList(func_00138058(D_001B7E50->pool, sizeof(Node), D_00201B00, 452, 0, 0));
        if (self->list == 0) {
            return 43;
        }
    }
    return func_0016A590(self->list, type, name, data, size, dataType, isUnique);
}
