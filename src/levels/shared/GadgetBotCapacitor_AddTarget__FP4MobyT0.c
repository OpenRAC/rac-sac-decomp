/* GadgetBotCapacitor_AddTarget__FP4MobyT0 -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts shocking a gadget bot: takes the first free target slot and strings
 * three electric arcs from the capacitor to the antenna of the bot.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct Electric_Data Electric_Data;
typedef struct Electric_Config Electric_Config;

typedef struct CapacitorParams {
    float damage;                   /* 0x00 */
    float rangeSquared;             /* 0x04 */
} CapacitorParams;

typedef struct CapacitorState {
    char pad_00[0xC];
    Moby *targets[3];               /* 0x0C */
    Electric_Data *arcs[3][3];      /* 0x18 */
    float cooldown[3];              /* 0x3C */
    VEC3 targetPos[3];              /* 0x48 */
    unsigned int targetCount;       /* 0x6C */
} CapacitorState;

extern const VEC3 G_UpVector;
extern Electric_Config D_L04_00289C48;

extern int GadgetBot_Electrify__FP4Mobyf(Moby *bot, float damage);
extern VEC3 *GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(Moby *bot, int antenna);
extern Electric_Data *Electric_GetPooledData__Fv(void);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(Electric_Data *arc,
    const Electric_Config *config, const VEC3 *start, const VEC3 *end, const VEC3 *up);

#define NO_SLOT 0xFFFFFFFF

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ unsigned int FindFreeSlot(const CapacitorState *state)
{
    unsigned int slot = NO_SLOT;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (state->targets[i] == 0 && state->cooldown[i] <= 0.0f) {
            slot = i;
            break;
        }
    }
    return slot;
}

void GadgetBotCapacitor_AddTarget__FP4MobyT0(Moby *self, Moby *bot)
{
    CapacitorState *state = self->state;
    CapacitorParams *params = self->params;
    unsigned int slot;
    unsigned int i;

    if (state->targetCount < 3 && GadgetBot_Electrify__FP4Mobyf(bot, params->damage)) {
        slot = FindFreeSlot(state);
        if (slot != NO_SLOT) {
            CopyVec3(&state->targetPos[slot], GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(bot, 0));
            state->targetPos[slot].y -= 0.5f;
            for (i = 0; i < 3; i++) {
                state->arcs[slot][i] = Electric_GetPooledData__Fv();
                if (state->arcs[slot][i] != 0)
                    Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(state->arcs[slot][i],
                        &D_L04_00289C48, (VEC3 *)&self->pos, &state->targetPos[slot], &G_UpVector);
            }
            state->cooldown[slot] = 0.0f;
            state->targets[slot] = bot;
            state->targetCount++;
        }
    }
}
