/* Jack_Term__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes Jack out of the world grid, then calls two methods of the first effect in his
 * list until the list is empty.
 */

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct EffectMethod {
    short offset;                   /* 0x00 */
    short pad_02;
    int (*call)();                  /* 0x04 */
} EffectMethod;

typedef struct Effect {
    int f0;                         /* 0x00 */
    int f4;                         /* 0x04 */
    const EffectMethod *vtbl;        /* 0x08 */
} Effect;

typedef struct JackContent {
    float health;                   /* 0x00 */
    const void *vtbl;               /* 0x04 */
    WorldGridTransientLink link;    /* 0x08 */
    char pad_20[0x80];
    Effect *effects;                 /* 0xA0 */
} JackContent;

typedef struct Moby {
    char pad_00[0x58];
    JackContent *state;             /* 0x58 */
} Moby;

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

typedef void (*RemoveMethod)();

/* Calls two methods of the first effect until the list is empty. The first is declared
 * to return an int and the second nothing; neither result is used. */
static __inline__ void DestroyAll(Effect **list, Moby *moby)
{
    while (*list != 0) {
        Effect *item = *list;

        item->vtbl[4].call((char *)item + item->vtbl[4].offset, moby);
        ((RemoveMethod)item->vtbl[2].call)((char *)item + item->vtbl[2].offset, moby);
    }
}

void Jack_Term__FP4Moby(Moby *self)
{
    JackContent *content = self->state;

    Unlink(&content->link);
    DestroyAll(&content->effects, self);
}
