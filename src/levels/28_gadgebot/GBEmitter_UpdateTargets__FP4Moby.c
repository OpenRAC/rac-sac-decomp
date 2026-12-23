/* GBEmitter_UpdateTargets__FP4Moby -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Connects the emitter to the gadgebots that came into range, updates the
 * arcs, and lets go of the ones that ended or went out of range.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct GridEntry {
    unsigned short index;                   /* 0x00, 0xFFFF when it is in no grid */
    unsigned char unk_02;
    unsigned char grid;                     /* 0x03 */
    const struct Moby *moby;                /* 0x04 */
} GridEntry;

/* One electric arc from the pool. */
typedef struct Electric_Config {
    char pad_00[0x14];
    float fadeTime;                         /* 0x14 */
} Electric_Config;

typedef struct Electric_Data {
    char pad_00[0x20];
    const Electric_Config *config;          /* 0x20 */
    float time;                             /* 0x24 */
    char pad_28[8];
    signed char phase;                      /* 0x30 */
} Electric_Data;

typedef struct EmitterState {
    GridEntry entry;                        /* 0x00 */
    VEC3 top;                               /* 0x08 */
    struct Moby *targets[3];                /* 0x14 */
    Electric_Data *arcs[3][3];              /* 0x20 */
    unsigned int targetCount;               /* 0x44 */
    void *energyTarget;                     /* 0x48 */
    int sound;                              /* 0x4C */
} EmitterState;

typedef struct EmitterParams {
    float range;                            /* 0x00, squared by the init */
} EmitterParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    EmitterParams *params;                  /* 0x54 */
    EmitterState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned char flags;                    /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    unsigned int mobyCount;                 /* 0x3C */
} MobyType;

extern MobyType *GadgetBot_GetType__Fv(void);
extern int GadgetBot_IsDead__FP4Moby(Moby *bot);
extern void GBEmitter_AddTarget__FP4MobyT0(Moby *self, Moby *bot);
extern void GBEmitter_StopTarget__FP4MobyUi(Moby *self, unsigned int slot);
extern void Electric_Update__FP13Electric_Data(Electric_Data *arc);

static __inline__ int IsInPhase(const Electric_Data *arc, int phase)
{
    return arc->phase == phase;
}

#define HAS_TARGET(found, targets, moby) \
    do { \
        unsigned int k; \
        (found) = 0; \
        for (k = 0; k < 3; k++) { \
            if ((targets)[k] == (moby)) { \
                (found) = 1; \
                break; \
            } \
        } \
    } while (0)

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void GBEmitter_UpdateTargets__FP4Moby(Moby *self)
{
    EmitterParams *params = self->params;
    EmitterState *state = self->state;
    MobyType *type = GadgetBot_GetType__Fv();
    unsigned int i;
    unsigned int slot;

    for (i = 0; i < type->mobyCount; i++) {
        Moby *bot = &type->mobys[i];

        if ((bot->flags & 1) || GadgetBot_IsDead__FP4Moby(bot)) {
            if (DistanceSquared(&self->pos, &bot->pos) <= params->range) {
                int found;

                HAS_TARGET(found, state->targets, bot);
                if (!found) {
                    GBEmitter_AddTarget__FP4MobyT0(self, bot);
                }
            }
        }
    }
    for (slot = 0; slot < 3; slot++) {
        if (state->targets[slot] != 0) {
            unsigned int j;

            for (j = 0; j < 3; j++) {
                if (state->arcs[slot][j] != 0) {
                    Electric_Update__FP13Electric_Data(state->arcs[slot][j]);
                }
            }
            if (state->arcs[slot][0] == 0 || IsInPhase(state->arcs[slot][0], 3)) {
                GBEmitter_StopTarget__FP4MobyUi(self, slot);
            } else if (IsInPhase(state->arcs[slot][0], 1)) {
                if (DistanceSquared(&state->targets[slot]->pos, &self->pos) > params->range) {
                    unsigned int k;

                    for (k = 0; k < 3; k++) {
                        Electric_Data *arc = state->arcs[slot][k];

                        if (arc != 0) {
                            arc->time = __builtin_fabsf(arc->config->fadeTime) + 1.0f;
                        }
                    }
                }
            }
        }
    }
}
