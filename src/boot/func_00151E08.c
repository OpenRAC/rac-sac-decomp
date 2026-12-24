/* func_00151E08 -- 692 bytes.
 *
 * A function of the boot executable at 0x00151E08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the memory used by a sound to a table: the object, its name, its marks,
 * its source, its parts and its arrays. A source shared with the parent is
 * left to the parent. Without a table the counting mark of the source is
 * cleared instead. Returns the first error or 0. The retail code tests the
 * source and the parent a second time where they are already known to be set,
 * and so does this. The span also holds two small functions that empty a list
 * node.
 */

typedef struct {
    short delta;
    short index;
    int (*func)();
} VirtualEntry;

typedef struct {
    char pad_00[0x3C];
    int counted; /* 0x3C */
} Source;

typedef struct Mark {
    struct Mark *next; /* 0x00 */
    struct Mark *prev; /* 0x04 */
    int field_08;
    int field_0C;
    int hasName;       /* 0x10 */
} Mark;

typedef struct Sound {
    char pad_000[0x1C];
    char *name;           /* 0x01C */
    char pad_020[0x1C];
    Source *source;       /* 0x03C */
    char pad_040[0x40];
    struct Sound **parts; /* 0x080 */
    struct Sound *shared; /* 0x084 */
    int partCount;        /* 0x088 */
    int partsOwned;       /* 0x08C */
    struct Sound *parent; /* 0x090 */
    int field_94;
    void *entries;        /* 0x098 */
    int entryCount;       /* 0x09C */
    char pad_0A0[0x60];
    Mark *markHead;       /* 0x100 */
    Mark *markTail;       /* 0x104 */
    void *field_108;
    char pad_10C[0x24];
    VirtualEntry *vtable; /* 0x130 */
} Sound;

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
    unsigned int priority;
} Node;

extern void func_001494C8(int *usage, int kind, int size);
extern int func_00163F70(Source *source, int *usage);

static __inline__ int CountSource(Source *source, int *usage)
{
    int result;

    if (usage) {
        if (source->counted) {
            return 0;
        }
        result = func_00163F70(source, usage);
        if (result) {
            return result;
        }
        source->counted = 1;
    } else {
        result = func_00163F70(source, 0);
        if (result) {
            return result;
        }
        source->counted = 0;
    }
    return 0;
}

int func_00151E08(Sound *self, int *usage)
{
    int result;
    int i;

    func_001494C8(usage, 9, sizeof(Sound));
    if (self->name) {
        func_001494C8(usage, 1, 256);
    }

    if (self->markHead) {
        Mark *mark;

        for (mark = self->markHead->next; mark != self->markTail; mark = mark->next) {
            if (mark->hasName) {
                func_001494C8(usage, 21, 292);
            } else {
                func_001494C8(usage, 21, 36);
            }
        }
        func_001494C8(usage, 21, 72);
    }

    if (self->vtable[3].func((char *)self + self->vtable[3].delta) && self->source &&
        (!self->parent || self->parent == self ||
         (self->parent && self->source != self->parent->source))) {
        if (self->source) {
            result = CountSource(self->source, usage);
            if (result) {
                return result;
            }
        }
    } else if (self->source && (!self->parent || self->source != self->parent->source)) {
        result = CountSource(self->source, usage);
        if (result) {
            return result;
        }
    }

    if (self->partCount && self->parts) {
        if (self->partsOwned) {
            for (i = 0; i < self->partCount; i++) {
                Sound *part = self->parts[i];

                if (part && part != self->shared) {
                    part->vtable[2].func((char *)part + part->vtable[2].delta, usage);
                }
            }
        }
        func_001494C8(usage, 9, self->partCount * 4);
        if (self->shared) {
            self->shared->vtable[2].func((char *)self->shared + self->shared->vtable[2].delta,
                                         usage);
        }
    }
    if (self->field_108) {
        func_001494C8(usage, 9, 4);
    }
    if (self->entries) {
        func_001494C8(usage, 9, self->entryCount * 8);
    }
    return 0;
}

void func_00152090(Node *node)
{
    node->next = node;
    node->prev = node;
    node->data = 0;
}

void func_001520A0(Node *node)
{
    node->next = node;
    node->prev = node;
    node->priority = 0xFFFFFFFF;
    node->data = 0;
}
