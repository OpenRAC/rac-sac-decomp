/* EnemyCycle_Term__FP4Moby -- 160 bytes. LEVEL26.REL 0x0C2A40 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 7 of 40 words differ.
 * Same pattern as the sibling car teardown: the class table pointer and
 * second hook function pointer end up in different registers than retail,
 * with the hook target needing a third register in retail. Mismatch class:
 * register allocation of call temporaries.
 *
 * Terminates an enemy cycle: iterates the attached sub-objects calling two
 * virtual teardown hooks on each, terminates the vehicle base, then stops
 * the cycle's sound crossfader.
 *
 * Reopen together with the other vehicle teardown siblings, with the second
 * hook's function pointer read into its own local immediately before its
 * call and the class pointer read from the sub-object separately before
 * each hook, as retail does. A single class-table load shared by both hooks
 * would drop a load that retail keeps.
 */
struct Moby;
struct SoundCrossfader;
struct SoundCrossfaderConfig;

extern void VehicleEnemy_Term__FP4Moby(struct Moby *moby);
extern void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(struct SoundCrossfader *fader,
                                                                              const struct SoundCrossfaderConfig *config);
extern char D_L26_00203A80[];

typedef struct SubVtbl {
    char pad_00[0x10];
    short adjust_10;                    /* 0x10 */
    char pad_12[2];
    void (*fn_14)(void *self, struct Moby *moby);   /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust_20;                    /* 0x20 */
    char pad_22[2];
    void (*fn_24)(void *self, struct Moby *moby);   /* 0x24 */
} SubVtbl;

typedef struct SubObj {
    char pad_00[8];
    SubVtbl *vtbl;                      /* 0x08 */
} SubObj;

typedef struct EnemyCycle {
    char pad_00[0x150];
    SubObj *sub_150;                    /* 0x150 */
    char pad_154[1];                    /* 0x154: sound crossfader */
} EnemyCycle;

struct Moby {
    char pad_00[0x58];
    EnemyCycle *cycle;                  /* 0x58 */
};

void EnemyCycle_Term__FP4Moby(struct Moby *moby)
{
    EnemyCycle *cycle;
    SubObj **slot;
    SubObj *sub;
    SubVtbl *vtbl;

    cycle = moby->cycle;
    slot = &cycle->sub_150;
    if (*slot != 0) {
        do {
            sub = *slot;
            vtbl = sub->vtbl;
            vtbl->fn_24((char *)sub + vtbl->adjust_20, moby);
            vtbl = sub->vtbl;
            vtbl->fn_14((char *)sub + vtbl->adjust_10, moby);
        } while (*slot != 0);
    }
    VehicleEnemy_Term__FP4Moby(moby);
    SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig((struct SoundCrossfader *)&cycle->pad_154,
                                                                      (const struct SoundCrossfaderConfig *)D_L26_00203A80);
}
