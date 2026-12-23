/* Inst__3Ape -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the engine's single Ape object, clearing its state block the first
 * time it is asked for.
 */

typedef unsigned int u32;

typedef struct ApeState {
    char data[0x3C];
} ApeState;

typedef struct Ape {
    int frame;                      /* 0x00 */
    char pad_04[0x34];
    ApeState state;                 /* 0x38 */
} Ape;

/* The function's static object (retail name _Q23Ape12Inst__3Ape.0$s_ape, not
 * a C identifier) and its "constructed" flag. */
extern Ape D_FE_002564D8;
extern int D_FE_0013F550;

extern void *memset(void *dst, int value, u32 size);

static __inline__ Ape *Construct(Ape *self)
{
    memset(&self->state, 0, sizeof(self->state));
    return self;
}

Ape *Inst__3Ape(void)
{
    if (!D_FE_0013F550) {
        Construct(&D_FE_002564D8);
        D_FE_0013F550 = 1;
    }
    return &D_FE_002564D8;
}
