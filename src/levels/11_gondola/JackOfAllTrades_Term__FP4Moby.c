/* JackOfAllTrades_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and releases every effect still attached to the enemy.
 */

struct Moby;

typedef struct EffectMethod {
    short offset;                           /* 0x00 */
    short pad_02;
    void (*call)(void *self, struct Moby *owner);  /* 0x04 */
} EffectMethod;

typedef struct EffectEndMethod {
    short offset;                           /* 0x00 */
    short pad_02;
    int (*call)(void *self, struct Moby *owner);   /* 0x04 */
} EffectEndMethod;

typedef struct EffectTable {
    EffectMethod slot0;                     /* 0x00 */
    EffectMethod slot1;                     /* 0x08 */
    EffectMethod release;                   /* 0x10 */
    EffectMethod slot3;                     /* 0x18 */
    EffectEndMethod stop;                   /* 0x20 */
} EffectTable;

typedef struct Effect {
    int pad_00[2];
    const EffectTable *table;               /* 0x08 */
} Effect;

typedef struct State {
    char pad_00[0x54];
    Effect *effects;                        /* 0x54 */
} State;

typedef struct Moby {
    char pad_00[0x58];
    State *state;                           /* 0x58 */
} Moby;

void JackOfAllTrades_Term__FP4Moby(Moby *moby)
{
    Effect **list = &moby->state->effects;

    while (*list != 0) {
        Effect *effect = *list;

        effect->table->stop.call((char *)effect + effect->table->stop.offset, moby);
        effect->table->release.call((char *)effect + effect->table->release.offset, moby);
    }
}
