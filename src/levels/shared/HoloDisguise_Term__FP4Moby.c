/* HoloDisguise_Term__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the holo disguise down: shows the held gadget again, stops the sound and
 * removes every effect still in the list.
 */

typedef struct Moby {
    char pad_00[0x58];
    struct DisguiseState *state;    /* 0x58 */
    char pad_5C[0x8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *gadget;                   /* 0x3B4 */
} PLAYER;

typedef struct EffectMethod {
    short offset;
    short index;
    int (*call)(void *self, Moby *moby);
} EffectMethod;

typedef struct EffectDestroy {
    short offset;
    short index;
    void (*call)(void *self, Moby *moby);
} EffectDestroy;

typedef struct EffectVtbl {
    EffectMethod base[2];
    EffectDestroy destroy;          /* 0x10 */
    EffectMethod update;            /* 0x18 */
    EffectMethod detach;            /* 0x20 */
} EffectVtbl;

typedef struct Effect {
    int unk_00;
    int unk_04;
    const EffectVtbl *vtbl;         /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *first;
} EffectList;

typedef struct DisguiseState {
    char pad_00[0xC];
    int sound;                      /* 0x0C */
    EffectList effects;             /* 0x10 */
} DisguiseState;

extern PLAYER *g_pActivePlayer;
extern int G_invalidSoundHandle;

extern void MOBY_StopSound__FUi(unsigned int handle);

static __inline__ void RemoveAll(EffectList *list, Moby *moby)
{
    while (list->first != 0) {
        Effect *effect = list->first;

        effect->vtbl->detach.call((char *)effect + effect->vtbl->detach.offset, moby);
        effect->vtbl->destroy.call((char *)effect + effect->vtbl->destroy.offset, moby);
    }
}

void HoloDisguise_Term__FP4Moby(Moby *self)
{
    DisguiseState *state = self->state;
    Moby *gadget = g_pActivePlayer->gadget;

    if (gadget != 0) {
        gadget->flags &= ~0x20;
    }
    if (state->sound != G_invalidSoundHandle) {
        MOBY_StopSound__FUi(state->sound);
    }
    RemoveAll(&state->effects, self);
}
