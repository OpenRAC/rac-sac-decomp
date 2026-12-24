/* func_0016D2A0 -- 468 bytes.
 *
 * A function of the boot executable at 0x0016D2A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates an object from a 164-byte description. Field 0x08 of the description
 * selects one of two kinds, with a minimum size of 560 or 248 bytes and a
 * constructor of its own. The description is copied into the object, which
 * also gets field 0x2A4 of the first argument. Returns 0, 37 without a
 * description or a place for the result, or 43 when no memory is left. Two
 * small functions follow: each makes a list node point to itself in both
 * directions and clears its data, and the second also sets the priority to
 * 0xFFFFFFFF.
 * The retail code tests the new object for null before constructing it and again
 * afterwards, and so does this.
 */

typedef struct Pool Pool;

typedef struct Global {
    int unk_00;
    Pool *pool;                 /* 0x04 */
} Global;

typedef struct Node {
    struct Node *next;          /* 0x0 */
    struct Node *previous;      /* 0x4 */
    void *data;                 /* 0x8 */
} Node;

typedef struct PriorityNode {
    Node node;                  /* 0x0 */
    unsigned int priority;      /* 0xC */
} PriorityNode;

typedef struct Description {
    int unk_00[2];
    int kind;                   /* 0x08 */
    char pad_0C[0x38];
    unsigned int size;          /* 0x44 */
    char pad_48[0x5C];
} Description;                  /* 0xA4 */

typedef struct Unit {
    char pad_00[0x34];
    void *system;               /* 0x34 */
    char pad_38[0x1C];
    Description description;    /* 0x54 */
} Unit;                         /* 0xF8 */

typedef struct Factory {
    char pad_000[0x2A4];
    void *system;               /* 0x2A4 */
} Factory;

extern Global *D_001B7E50;
extern const char D_00202428[];

extern void *func_00139130(Pool *pool, int size, const char *file, int line, unsigned int type);
extern Unit *func_0016B068(Unit *unit);
extern Unit *func_00174C28(Unit *unit);

#define NEW_UNIT(unit, size, minimum, line, construct) \
    do { \
        unit = func_00139130(D_001B7E50->pool, (size) < (minimum) ? (minimum) : (size), D_00202428, line, 0); \
        if (unit) unit = construct(unit); \
    } while (0)

int func_0016D2A0(Factory *self, Description *description, Unit **out)
{
    Unit *unit;

    if (!description || !out) return 37;
    if (description->kind) {
        NEW_UNIT(unit, description->size, 560, 1924, func_0016B068);
    } else {
        NEW_UNIT(unit, description->size, 248, 1928, func_00174C28);
    }
    if (!unit) {
        *out = 0;
        return 43;
    }
    unit->description = *description;
    unit->system = self->system;
    *out = unit;
    return 0;
}

void func_0016D448(Node *self)
{
    self->next = self;
    self->previous = self;
    self->data = 0;
}

void func_0016D458(PriorityNode *self)
{
    self->node.next = &self->node;
    self->node.previous = &self->node;
    self->priority = 0xFFFFFFFF;
    self->node.data = 0;
}
