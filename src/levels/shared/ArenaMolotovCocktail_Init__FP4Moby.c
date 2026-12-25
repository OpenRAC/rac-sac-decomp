/* ArenaMolotovCocktail_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a molotov cocktail: clears its state and remembers its starting position.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MolotovState {
    int field_00;                   /* 0x00 */
    const void *vtbl;               /* 0x04 */
    char pad_08[0x18];
    int field_20;                   /* 0x20 */
    int field_24;                   /* 0x24 */
    int field_28;                   /* 0x28 */
    int field_2C;                   /* 0x2C */
    int field_30;                   /* 0x30 */
    int field_34;                   /* 0x34 */
    VEC3 startPos;                  /* 0x38 */
    int field_44;                   /* 0x44 */
    void *trigger;                  /* 0x48 */
} MolotovState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    MolotovState *state;            /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern const char _vt$27ArenaMolotovCocktailContent[];

static __inline__ void Construct(MolotovState *self)
{
    if (self != 0)
        self->vtbl = _vt$27ArenaMolotovCocktailContent;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

int ArenaMolotovCocktail_Init__FP4Moby(Moby *self)
{
    MolotovState *state = self->state;

    Construct(state);
    state->field_20 = 0;
    state->field_24 = -1;
    state->field_28 = 0;
    self->flags |= 0x10;
    state->field_2C = 0;
    state->field_30 = 0;
    state->field_34 = 0;
    state->trigger = 0;
    Copy(&state->startPos, &self->pos);
    return 1;
}
