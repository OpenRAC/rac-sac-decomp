/* SwarmManager_WorkerBee__FP4Moby -- 940 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the next target of a worker bee near the hive: health when the player
 * is hurt, ammunition he needs, breakable crates, then bolts lying around.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PLAYER PLAYER;

typedef struct {
    int kind;                 /* 0x00, 0 = moby, 1 = bolt */
    union {
        struct Moby *moby;
        unsigned int bolt;
    } id;                     /* 0x04 */
    VEC3 pos;                 /* 0x08 */
} TargetEntity;

typedef struct {
    char pad_00[4];
    TargetEntity targets[8];  /* 0x04 */
    char pad_A4[0xC0 - 0xA4];
    int targetIndex;          /* 0xC0 */
} SwarmState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                 /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;       /* 0x45 */
    char pad_46[0x58 - 0x46];
    SwarmState *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;       /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    char pad_00[0xC];
    Moby *mobys;              /* 0x0C */
    char pad_10[0x3C - 0x10];
    int count;                /* 0x3C */
} MobyType;

extern PLAYER *g_pActivePlayer;
extern MobyType *D_L03_002966A4;
extern MobyType *D_L03_002966A8;
extern MobyType *D_L03_002966AC;
extern MobyType *D_L03_002966B0;
extern int PLAYER_CanHeal__FP6PLAYER(PLAYER *player);
extern int PowerupAmmo_DoesPlayerNeedAmmo__FP4MobyP6PLAYER(Moby *moby, PLAYER *player);
extern int BOLTACTOR_FindRestingInSphere__FPUiP4VEC3iPC4VEC3f(unsigned int *handles, VEC3 *positions, int max,
                                                              const VEC3 *center, float radiusSq);

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void SwarmManager_WorkerBee__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    SwarmState *state = self->state;
    TargetEntity *target = &state->targets[state->targetIndex];
    unsigned int handles[32];
    VEC3 positions[32];

    if (PLAYER_CanHeal__FP6PLAYER(player)) {
        if (D_L03_002966A4 != 0) {
            Moby *moby;
            Moby *end = D_L03_002966A4->mobys + D_L03_002966A4->count;

            for (moby = D_L03_002966A4->mobys; moby != end; moby++) {
                if (DistanceSq(&moby->pos, &self->pos) < 225.0f && moby->mode == 1 && (moby->flags & 0x42F) == 1) {
                    target->id.moby = moby;
                    target->kind = 0;
                    return;
                }
            }
            if (D_L03_002966A8 != 0) {
                Moby *moby;
                Moby *end = D_L03_002966A8->mobys + D_L03_002966A8->count;

                for (moby = D_L03_002966A8->mobys; moby != end; moby++) {
                    if (DistanceSq(&moby->pos, &self->pos) < 225.0f && moby->mode < 3 && (moby->flags & 0x40F) == 1) {
                        target->id.moby = moby;
                        target->kind = 0;
                        return;
                    }
                }
            }
        }
    }
    {
        Moby *end = D_L03_002966B0->mobys + D_L03_002966B0->count;

        {
            Moby *moby;

            for (moby = D_L03_002966B0->mobys; moby != end; moby++) {
                if (DistanceSq(&moby->pos, &self->pos) < 225.0f
                    && PowerupAmmo_DoesPlayerNeedAmmo__FP4MobyP6PLAYER(moby, player) && moby->mode < 3
                    && (moby->flags & 0x42F) == 1) {
                    target->id.moby = moby;
                    target->kind = 0;
                    return;
                }
            }
        }
        end = D_L03_002966AC->mobys + D_L03_002966AC->count;
        {
            Moby *moby;

            for (moby = D_L03_002966AC->mobys; moby != end; moby++) {
                if (DistanceSq(&moby->pos, &self->pos) < 225.0f && moby->mode == 1 && (moby->flags & 0x40F) == 1) {
                    target->id.moby = moby;
                    target->kind = 0;
                    return;
                }
            }
        }
    }
    if (BOLTACTOR_FindRestingInSphere__FPUiP4VEC3iPC4VEC3f(handles, positions, 1, &self->pos, 225.0f)) {
        target->kind = 1;
        target->id.bolt = handles[0];
        target->pos = positions[0];
    }
}
