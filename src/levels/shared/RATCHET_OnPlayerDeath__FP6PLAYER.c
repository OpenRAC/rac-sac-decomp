/* RATCHET_OnPlayerDeath__FP6PLAYER -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs both teardown hooks of every node still in the player's list.
 */
typedef struct Moby Moby;

typedef struct {
    short offset;
    short pad02;
    void (*call)(void *self, Moby *moby);
} EffectMethod;

typedef struct {
    short offset;
    short pad02;
    int (*call)(void *self, Moby *moby);
} EffectStopMethod;

typedef struct {
    char pad00[0x10];
    EffectMethod release;       /* 0x10 */
    char pad18[0x20 - 0x18];
    EffectStopMethod stop;      /* 0x20 */
} EffectTable;

typedef struct {
    char pad00[8];
    EffectTable *table;         /* 0x08 */
} Effect;

typedef struct {
    char pad000[0x260];
    Moby *moby;                 /* 0x260 */
    char pad264[0x570 - 0x264];
    Effect *effects;            /* 0x570 */
} PLAYER;

static __inline__ void ReleaseEffects(Effect **list, Moby *moby)
{
    while (*list) {
        Effect *e = *list;

        e->table->stop.call((char *)e + e->table->stop.offset, moby);
        e->table->release.call((char *)e + e->table->release.offset, moby);
    }
}

void RATCHET_OnPlayerDeath__FP6PLAYER(PLAYER *player)
{
    ReleaseEffects(&player->effects, player->moby);
}
