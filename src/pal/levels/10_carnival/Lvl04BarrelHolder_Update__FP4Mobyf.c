/* Lvl04BarrelHolder_Update__FP4Mobyf -- 276 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blows the holder up and unlinks it, then lets its six barrels go one after
 * another before it is removed.
 */

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct HolderState {
    WorldGridTransientLink link;    /* 0x00 */
    struct Moby *barrels[6];        /* 0x18 */
    unsigned char released;         /* 0x30 */
} HolderState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    HolderState *state;             /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Lvl04BarrelHolder_Asplode__FP4Moby(Moby *moby);
extern void Lvl04Barrel_IsAGo__FP4Moby(Moby *moby);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void Lvl04BarrelHolder_Update__FP4Mobyf(Moby *self, float dt)
{
    switch (self->mode) {
    case 1: {
        HolderState *state = self->state;

        Lvl04BarrelHolder_Asplode__FP4Moby(self);
        self->flags |= 0x20;
        Unlink(&state->link);
        self->mode = 2;
        break;
    }
    case 2: {
        HolderState *state = self->state;

        if (state->released == 6) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else {
            self->timer += 1.0f;
            if (self->timer >= state->released * 2.0f) {
                Lvl04Barrel_IsAGo__FP4Moby(state->barrels[state->released++]);
                self->timer = 0.0f;
            }
        }
        break;
    }
    }
}
