/* SentryTurret02_Term__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a sentry turret out of the world grid, switches off its sirens and
 * ends every effect still attached to it.
 */

typedef struct WorldGridEntry {
    char pad_00[8];
    unsigned short flags;           /* 0x08 */
    char pad_0A[6];
} WorldGridEntry;

typedef struct WorldGrid {
    char pad_00[0x64];
    WorldGridEntry *entries;        /* 0x64 */
} WorldGrid;

/* A moby's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const struct Moby *owner;       /* 0x04 */
} WorldGridIntersectResult;

typedef struct Effect Effect;

typedef struct EffectMethod {
    short offset;                   /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self, struct Moby *moby);    /* 0x04 */
} EffectMethod;

typedef struct DetachMethod {
    short offset;                   /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self, struct Moby *moby);    /* 0x04 */
} DetachMethod;

typedef struct EffectVtable {
    EffectMethod unk_00[2];         /* 0x00 */
    DetachMethod detach;            /* 0x10 */
    EffectMethod unk_18;            /* 0x18 */
    EffectMethod stop;              /* 0x20 */
} EffectVtable;

struct Effect {
    char pad_00[8];
    const EffectVtable *vtable;     /* 0x08 */
};

typedef struct EffectManager {
    Effect *first;                  /* 0x00 */
} EffectManager;

typedef struct SentryTurret02Content {
    char pad_00[8];
    WorldGridIntersectResult link;  /* 0x08 */
    char pad_10[0xE8];
    EffectManager effects;          /* 0xF8 */
} SentryTurret02Content;

typedef struct TurretParams {
    int trigger;                    /* 0x00 */
    struct Moby *wave;              /* 0x04 */
    struct Moby *sirens[6];         /* 0x08 */
} TurretParams;

typedef struct Moby {
    char pad_00[0x54];
    TurretParams *params;           /* 0x54 */
    SentryTurret02Content *content; /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void Siren_Deactivate__FP4Moby(Moby *moby);

static __inline__ void RemoveLink(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

static __inline__ void EndEffects(EffectManager *self, Moby *moby)
{
    while (self->first != 0) {
        Effect *effect = self->first;

        effect->vtable->stop.call((char *)effect + effect->vtable->stop.offset, moby);
        effect->vtable->detach.call((char *)effect + effect->vtable->detach.offset, moby);
    }
}

void SentryTurret02_Term__FP4Moby(Moby *self)
{
    SentryTurret02Content *content = self->content;
    TurretParams *params = self->params;
    int i;

    RemoveLink(&G_dynaGrid[content->link.grid], &content->link);
    for (i = 0; i < 6; i++) {
        if (params->sirens[i] != 0)
            Siren_Deactivate__FP4Moby(params->sirens[i]);
    }
    EndEffects(&content->effects, self);
}
