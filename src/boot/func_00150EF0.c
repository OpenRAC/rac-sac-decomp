/* func_00150EF0 -- 972 bytes.
 *
 * A function of the boot executable at 0x00150EF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds a mark to a sound at a position in milliseconds (unit 1), samples (2)
 * or bytes (4). The first mark also creates the two ends of the list, which is
 * kept in order of position. A mark with a name has room for 256 characters.
 * On request the marks are numbered again. Returns 0, 37 for another unit, or
 * 43 without memory. The retail code tests new memory for null before
 * constructing a mark in it and again afterwards, and so does this.
 */

typedef struct Node {
    struct Node *next;          /* 0x00 */
    struct Node *prev;          /* 0x04 */
    void *data;                 /* 0x08 */
    unsigned int priority;      /* 0x0C */
} Node;

typedef struct Sound Sound;

typedef struct SyncPoint {
    Node node;                  /* 0x00 */
    char *name;                 /* 0x10 */
    unsigned int offset;        /* 0x14 */
    int part;                   /* 0x18 */
    int index;                  /* 0x1C */
    Sound *sound;               /* 0x20 */
} SyncPoint;

typedef struct NamedSyncPoint {
    SyncPoint point;            /* 0x00 */
    char text[256];             /* 0x24 */
} NamedSyncPoint;

struct Sound {
    char pad_000[0x14];
    int format;                 /* 0x014 */
    char pad_018[0x28];
    int channels;               /* 0x040 */
    char pad_044[0x4];
    float rate;                 /* 0x048 */
    char pad_04C[0x48];
    int part;                   /* 0x094 */
    char pad_098[0x64];
    int pointCount;             /* 0x0FC */
    SyncPoint *pointHead;       /* 0x100 */
    SyncPoint *pointTail;       /* 0x104 */
};

typedef struct Pool Pool;

typedef struct Globals {
    int unk_00;
    Pool *pool;                 /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern const char D_002011D0[];
extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void *func_00139130(Pool *pool, int size, const char *file, int line, unsigned int type);
extern void func_0013DA78(int *node);
extern void func_00145588(Node *self);
extern char *func_00153328(char *to, const char *from, int count);
extern int func_001530B0(Sound *self);
extern int func_00152420(int format, int *bits);

static __inline__ int BytesToSamples(unsigned int bytes, unsigned int *samples, int channels, int format)
{
    int bits = 0;

    if (!channels) return 37;
    func_00152420(format, &bits);
    if (bits) {
        *samples = (unsigned long long)bytes * 8 / bits;
    } else {
        switch (format) {
        case 6:
            *samples = bytes * 14 / 8;
            break;
        case 7:
            *samples = bytes * 64 / 36;
            break;
        case 8:
            *samples = bytes * 28 / 16;
            break;
        case 9:
        case 10:
            *samples = bytes;
            return 0;
        case 0:
            *samples = 0;
            break;
        default:
            return 25;
        }
    }
    *samples /= channels;
    return 0;
}

static __inline__ int GetSamples(Sound *self, unsigned int bytes, unsigned int *samples)
{
    return BytesToSamples(bytes, samples, self->channels, self->format);
}

static __inline__ SyncPoint *Construct(SyncPoint *point)
{
    func_0013DA78((int *)point);
    func_00145588(&point->node);
    return point;
}

static __inline__ void AddAfter(Node *node, Node *place)
{
    node->next = place->next;
    node->prev = place;
    node->next->prev = node;
    node->prev->next = node;
}

static __inline__ void AddBefore(Node *node, Node *place)
{
    node->prev = place->prev;
    node->next = place;
    place->prev = node;
    node->prev->next = node;
}

static __inline__ void AddSorted(Node *node, Node *head, Node *tail, unsigned int priority)
{
    Node *current = head->next;

    do {
        if (current->priority > priority) {
            node->priority = priority;
            AddBefore(node, current);
            return;
        }
        current = current->next;
    } while (current->prev != tail);
}

int func_00150EF0(Sound *self, unsigned int offset, int unit, const char *name, SyncPoint **result,
                  int part, int renumber)
{
    SyncPoint *point;
    void *memory;
    unsigned int samples = 0;

    if (!self->pointHead) {
        self->pointHead = func_00139130(D_001B7E50->pool, 2 * sizeof(SyncPoint), D_002011D0, 2835, 0);
        if (!self->pointHead) return 43;
        self->pointTail = self->pointHead + 1;
        Construct(self->pointHead);
        if (self->pointTail) Construct(self->pointTail);
        self->pointHead->offset = 0;
        self->pointHead->name = 0;
        self->pointTail->offset = 0xFFFFFFFF;
        self->pointTail->name = 0;
        AddAfter(&self->pointTail->node, &self->pointHead->node);
    }

    if (name) {
        memory = func_00138058(D_001B7E50->pool, sizeof(NamedSyncPoint), D_002011D0, 2855, 0, 0);
        point = memory;
        if (memory) point = Construct(memory);
        if (!point) return 43;
        point->name = ((NamedSyncPoint *)point)->text;
    } else {
        memory = func_00138058(D_001B7E50->pool, sizeof(SyncPoint), D_002011D0, 2864, 0, 0);
        point = memory;
        if (memory) point = Construct(memory);
        if (!point) return 43;
        point->name = 0;
    }
    if (result) *result = point;

    if (unit == 2) {
        samples = offset;
    } else if (unit == 4) {
        GetSamples(self, offset, &samples);
    } else if (unit == 1) {
        samples = (unsigned int)((float)offset / 1000.0f * self->rate);
    } else {
        return 37;
    }

    if (point->name && name) func_00153328(point->name, name, 256);
    point->offset = samples;
    AddSorted(&point->node, &self->pointHead->node, &self->pointTail->node, samples);

    if (part == -1) part = self->part;
    point->part = part;
    point->sound = self;
    self->pointCount++;
    if (renumber) func_001530B0(self);
    return 0;
}
