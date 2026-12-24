/* Begin__15SpiderBot_Death -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Detaches the force rope that the spider bot still holds, sets flag 0x400 of its
 * link in the world grid and begins the common death state.
 */

typedef struct Moby Moby;

/* One virtual method that takes the moby. */
typedef struct Method {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self, Moby *moby); /* 0x04 */
} Method;

typedef struct EffectVtbl {
    char pad_00[0x20];
    Method detachEffect;            /* 0x20 */
} EffectVtbl;

typedef struct ForceRope {
    char pad_00[8];
    const EffectVtbl *vtbl;         /* 0x08 */
} ForceRope;

typedef struct WorldGridTransientLink {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
    char pad_0E[0xA];
} WorldGridTransientLink;           /* 0x18 */

typedef struct SpiderBotData {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x08 */
    ForceRope *forceRope;           /* 0x20 */
} SpiderBotData;

struct Moby {
    char pad_00[0x58];
    SpiderBotData *data;            /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SpiderBot_Death {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} SpiderBot_Death;

extern void Begin__16ReallyBasicDeath(SpiderBot_Death *self);

static __inline__ void DetachRope(ForceRope *rope, Moby *moby)
{
    if (rope != 0) {
        rope->vtbl->detachEffect.call((char *)rope + rope->vtbl->detachEffect.delta, moby);
    }
}

static __inline__ void SetFlags(WorldGridTransientLink *link, int flags)
{
    link->flags |= flags;
}

void Begin__15SpiderBot_Death(SpiderBot_Death *self)
{
    Moby *moby = self->machine->moby;
    SpiderBotData *data = moby->data;

    DetachRope(data->forceRope, moby);
    SetFlags(&data->link, 0x400);
    Begin__16ReallyBasicDeath(self);
}
