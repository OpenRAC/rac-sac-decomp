/* GadgetBotCapacitor_UpdateTargets__FP4Moby -- 784 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes the gadget bots in range as targets of the capacitor, then shocks each
 * target, keeps its electric arcs on its antenna and lets go of the bots that
 * have left the range.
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
    char pad_5C[8];
    unsigned char flags;            /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;             /* 0x3C */
} MobyType;

typedef struct ElectricParams {
    char pad_00[0x14];
    float duration;                 /* 0x14 */
} ElectricParams;

typedef struct Electric_Data {
    char pad_00[0x20];
    ElectricParams *params;         /* 0x20 */
    float time;                     /* 0x24 */
    char pad_28[8];
    signed char phase;              /* 0x30 */
} Electric_Data;

typedef struct CapacitorParams {
    float damage;                   /* 0x00 */
    float rangeSquared;             /* 0x04 */
} CapacitorParams;

typedef struct TargetList {
    Moby *moby[3];                  /* 0x00 */
} TargetList;

typedef struct CapacitorState {
    char pad_00[0xC];
    TargetList targets;             /* 0x0C */
    Electric_Data *arcs[3][3];      /* 0x18 */
    float cooldown[3];              /* 0x3C */
    VEC3 targetPos[3];              /* 0x48 */
} CapacitorState;

extern MobyType *GadgetBot_GetType__Fv(void);
extern void GadgetBotCapacitor_AddTarget__FP4MobyT0(Moby *self, Moby *bot);
extern int GadgetBot_Electrify__FP4Mobyf(Moby *bot, float damage);
extern void GadgetBotCapacitor_StopTarget__FP4MobyUi(Moby *self, unsigned int index);
extern VEC3 *GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(Moby *bot, int antenna);
extern void Electric_Update__FP13Electric_Data(Electric_Data *arc);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int IsInPhase(const Electric_Data *arc, int phase)
{
    return arc->phase == phase;
}

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void GadgetBotCapacitor_UpdateTargets__FP4Moby(Moby *self)
{
    CapacitorParams *params = self->params;
    CapacitorState *state = self->state;
    MobyType *type = GadgetBot_GetType__Fv();
    TargetList *targets;
    unsigned int n;
    unsigned int i;

    for (n = 0; n < type->count; n++) {
        Moby *bot = &type->mobys[n];

        if ((bot->flags & 1)
            && DistanceSquaredXZ((VEC3 *)&self->pos, (VEC3 *)&bot->pos) <= params->rangeSquared) {
            int found = 0;
            unsigned int j;

            for (j = 0, targets = &state->targets; j < 3; j++) {
                if (targets->moby[j] == bot) {
                    found = 1;
                    break;
                }
            }
            if (!found)
                GadgetBotCapacitor_AddTarget__FP4MobyT0(self, bot);
        }
    }

    for (i = 0, targets = &state->targets; i < 3; i++) {
        if (targets->moby[i] != 0) {
            unsigned int j;

            if (!GadgetBot_Electrify__FP4Mobyf(targets->moby[i], params->damage)) {
                GadgetBotCapacitor_StopTarget__FP4MobyUi(self, i);
                return;
            }
            CopyVec3(&state->targetPos[i], GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(targets->moby[i], 0));
            state->targetPos[i].y -= 0.5f;

            for (j = 0; j < 3; j++) {
                if (state->arcs[i][j] != 0)
                    Electric_Update__FP13Electric_Data(state->arcs[i][j]);
            }

            if (state->arcs[i][0] == 0 || IsInPhase(state->arcs[i][0], 3)) {
                GadgetBotCapacitor_StopTarget__FP4MobyUi(self, i);
            } else if (!IsInPhase(state->arcs[i][0], 2)) {
                if (DistanceSquaredXZ((VEC3 *)&targets->moby[i]->pos, (VEC3 *)&self->pos) > params->rangeSquared) {
                    unsigned int k;

                    for (k = 0; k < 3; k++) {
                        Electric_Data *arc = state->arcs[i][k];

                        if (arc != 0)
                            arc->time = __builtin_fabsf(arc->params->duration) + 1.0f;
                    }
                }
            }
        } else {
            state->cooldown[i] -= 1.0f / 25.0f;
        }
    }
}
