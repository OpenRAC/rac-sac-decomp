/* GBEmitter_AddTarget__FP4MobyT0 -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a gadget bot to the emitter's targets, when a place is free: starts three arcs between the
 * emitter's top and the bot's antenna, and registers the emitter's circle test with the energy barrier for
 * its first target.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;

typedef struct Moby {
    char pad_00[0x58];
    struct EmitterState *state;     /* 0x58 */
} Moby;

typedef struct EmitterState {
    char pad_00[8];
    VEC3 top;                       /* 0x08 */
    Moby *targets[3];               /* 0x14 */
    struct Electric_Data *arcs[3][3];   /* 0x20 */
    unsigned int targetCount;       /* 0x44 */
    void *energyTarget;             /* 0x48 */
} EmitterState;

extern const struct Electric_Config D_L28_00204E08;
extern const VEC3 G_UpVector;
extern struct Electric_Data *Electric_GetPooledData__Fv(void);
extern const VEC3 *GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(Moby *bot, int antenna);

extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(struct Electric_Data *arc,
    const struct Electric_Config *config, const VEC3 *from, const VEC3 *to, const VEC3 *up);

extern int GBEmitter_CheckCircleCallback__FP4MobyPC4VEC2f(Moby *self, const VEC2 *center, float radius);
extern void *GBEnergy_AddTarget__FP4MobyPFP4MobyPC4VEC2f_b(Moby *target, void *check);

void GBEmitter_AddTarget__FP4MobyT0(Moby *self, Moby *bot)
{
    EmitterState *state = self->state;
    unsigned int slot;
    unsigned int k;
    unsigned int i;

    if (state->targetCount >= 3)
        return;
    slot = 0;
    for (k = 0; k < 3; k++) {
        if (state->targets[k] == 0) {
            slot = k;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        state->arcs[slot][i] = Electric_GetPooledData__Fv();
        if (state->arcs[slot][i] != 0)
            Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(state->arcs[slot][i], &D_L28_00204E08, &state->top,
                GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(bot, 0), &G_UpVector);
    }
    state->targets[slot] = bot;
    state->targetCount++;
    if (state->energyTarget == 0)
        state->energyTarget = GBEnergy_AddTarget__FP4MobyPFP4MobyPC4VEC2f_b(self, GBEmitter_CheckCircleCallback__FP4MobyPC4VEC2f);
}
