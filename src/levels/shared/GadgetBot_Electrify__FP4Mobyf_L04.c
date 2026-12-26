/* GadgetBot_Electrify__FP4Mobyf -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Electrifies a gadget bot for at least the given time and, when it was not
 * electrified yet, starts five lightning trees on it. Returns whether the bot
 * could be electrified.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct LightningTreeConfig {
    int field_00[14];               /* 0x00 */
    VEC3 pos;                       /* 0x38 */
    int field_44[13];               /* 0x44 */
} LightningTreeConfig;

typedef struct BotState {
    char pad_000[0x1E0];
    VEC3 center;                    /* 0x1E0 */
    char pad_1EC[0x38];
    float electrifyTime;            /* 0x224 */
    float field_228;                /* 0x228 */
    int electrified;                /* 0x22C */
    LightningTreeConfig lightning;  /* 0x230 */
} BotState;

typedef struct Moby {
    char pad_00[0x58];
    BotState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64 */
} Moby;

extern Moby *D_L04_00289A14;
extern unsigned char D_L04_003D26D1;
extern const LightningTreeConfig D_L04_00289B80;

extern void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(Moby *moby,
                                                               const LightningTreeConfig *config);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int GadgetBot_Electrify__FP4Mobyf(Moby *self, float time)
{
    BotState *state;

    if (!(self->flags & 1))
        return 0;
    state = self->state;
    if (D_L04_003D26D1 && self != D_L04_00289A14)
        return 0;

    if (state->electrifyTime < time)
        state->electrifyTime = time;
    if (state->electrified)
        return 1;

    state->electrified = 1;
    state->lightning = D_L04_00289B80;
    Copy(&state->lightning.pos, &state->center);
    LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &state->lightning);
    LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &state->lightning);
    LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &state->lightning);
    LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &state->lightning);
    LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &state->lightning);
    state->field_228 = 0.1f;
    return 1;
}
