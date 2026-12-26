/* Update__22LizardThug_EnterPrisonf -- 1176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings a lizard thug into the prison arena: waits behind the cell door, opens
 * it, extends the bridge, throws a molotov cocktail if the thug carries one, and
 * walks in before the door and the bridge close again.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;
typedef struct Trigger Trigger;
typedef struct TriggerLink TriggerLink;
typedef struct MobyMover MobyMover;

typedef struct ThugParams {
    char pad_00[0x56];
    unsigned char hasMolotov;       /* 0x56 */
    char pad_57[0x21];
    Moby *molotovManager;           /* 0x78 */
    Moby *landingZone;              /* 0x7C */
} ThugParams;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    ThugParams *params;             /* 0x54 */
    char pad_58[0x1C];
    unsigned short drawFlags;       /* 0x74 */
};

typedef struct EnterState {
    char pad_00[4];
    unsigned char step;             /* 0x04 */
    unsigned char done;             /* 0x05 */
    float timer;                    /* 0x08 */
} EnterState;

typedef struct BehaviorOwner {
    char pad_00[0xC];
    EnterState *transient;          /* 0x0C */
    Moby *moby;                     /* 0x10 */
    char pad_14[0x14];
    int mover;                      /* 0x28 */
} BehaviorOwner;

typedef struct AnimData {
    char pad_00[0x18];
    float speed;                    /* 0x18 */
} AnimData;

typedef struct EnterAnims {
    const AnimData *wait;           /* 0x00 */
    const AnimData *idle;           /* 0x04 */
    char pad_08[8];
    const AnimData *walk;           /* 0x10 */
} EnterAnims;

typedef struct EnterPrison {
    char pad_00[4];
    BehaviorOwner *owner;           /* 0x04 */
    char pad_08[8];
    const EnterAnims *anims;        /* 0x10 */
    char pad_14[0xC];
    Moby *bridge;                   /* 0x20 */
    Moby *door;                     /* 0x24 */
} EnterPrison;

enum { STEP_START, STEP_WAIT, STEP_DOOR, STEP_BRIDGE, STEP_THROW, STEP_WALK };

extern unsigned char LizardThugMeshGroup_Shiv;
extern unsigned char LizardThugMeshGroup_Molotov;

extern int rand(void);
extern void Arena_UpdateMobyMover__FP4MobyP9MobyMoverT0(Moby *moby, MobyMover *mover, Moby *base);
extern void Arena_FindMoverMoby__FP4MobyP9MobyMover(Moby *moby, MobyMover *mover);
extern void Arena1CellDoor_Open__FP4Moby(Moby *door);
extern void Arena1CellDoor_Close__FP4Moby(Moby *door);
extern void Arena1CellBridge_Extend__FP4Moby(Moby *bridge);
extern void Arena1CellBridge_Retract__FP4Moby(Moby *bridge);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(EnterPrison *self, const AnimData *anim,
                                                     int restart, int loop, float time);
extern void BlendAnim__13ArenaBehaviorUiffbT4f(EnterPrison *self, unsigned int anim, float speed,
                                               float blend, int restart, int loop, float time);
extern void Update__13ArenaBehaviorf(EnterPrison *self, float dt);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern Moby *ArenaMLP_GetLandingPos__FP4VEC3P4MobyPC4VEC3(VEC3 *out, Moby *zone, const VEC3 *from);
extern int ArenaMolotovManager_IsTriggerAvailable__FP4Moby(Moby *manager);
extern void ArenaMolotovManager_FindAvailableTrigger__FP4MobyPiP11TriggerLink(Moby *manager, int *index,
                                                                            Trigger **trigger);
extern int ArenaMolotovCocktail_Spawn__FP4MobyP4VEC3T1iP7TriggerT0ibf(Moby *manager, VEC3 *from,
    VEC3 *to, int index, Trigger *trigger, Moby *zone, Moby *target, int flag, float scale);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    return min + (max - min) * RandomFloat();
}

/* Copies a matrix, the forward row first. */
static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

static __inline__ MobyMover *GetMover(BehaviorOwner *owner)
{
    return (MobyMover *)&owner->mover;
}

void Update__22LizardThug_EnterPrisonf(EnterPrison *self, float dt)
{
    EnterState *state = self->owner->transient;
    MobyMover *mover = GetMover(self->owner);
    Moby *moby = self->owner->moby;
    Moby *door = self->door;
    ThugParams *params = moby->params;

    switch (state->step) {
    case STEP_START:
        CopyMatrix(&moby->matrix, &self->bridge->matrix);
        Arena_UpdateMobyMover__FP4MobyP9MobyMoverT0(moby, GetMover(self->owner), self->bridge);
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->wait, 0, 1, 0.0f);
        state->timer = RandomRange(4.0f, 5.0f);
        state->step = STEP_WAIT;
        break;
    case STEP_WAIT:
        state->timer -= dt;
        if (state->timer <= 0.0f) {
            state->timer = 0.0f;
            Arena1CellDoor_Open__FP4Moby(door);
            state->step = STEP_DOOR;
        }
        break;
    case STEP_DOOR:
        if (door->mode == 2) {
            Arena1CellBridge_Extend__FP4Moby(self->bridge);
            state->step = STEP_BRIDGE;
        }
        break;
    case STEP_BRIDGE:
        if (self->bridge->mode == 2) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->idle, 0, 1, 0.0f);
            if (params->hasMolotov)
                state->step = STEP_THROW;
            else
                state->step = STEP_WALK;
        }
        break;
    case STEP_THROW: {
        ThugParams *throwParams = moby->params;

        if (state->timer == 0.0f) {
            MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, LizardThugMeshGroup_Shiv, 0);
            MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, LizardThugMeshGroup_Molotov, 1);
            BlendAnim__13ArenaBehaviorUiffbT4f(self, 11, 1.0f, 0.125f, 0, 1, 0.0f);
        } else if (state->timer >= 19.0f / 30.0f) {
            VEC3 from;
            VEC3 landing;
            int index;
            Trigger *trigger;
            Moby *target;

            AddScaled(&from, &moby->matrix.row[3], &moby->matrix.row[1], 2.0f);
            target = ArenaMLP_GetLandingPos__FP4VEC3P4MobyPC4VEC3(&landing, throwParams->landingZone, &from);
            if (ArenaMolotovManager_IsTriggerAvailable__FP4Moby(throwParams->molotovManager)) {
                ArenaMolotovManager_FindAvailableTrigger__FP4MobyPiP11TriggerLink(
                    throwParams->molotovManager, &index, &trigger);
                ArenaMolotovCocktail_Spawn__FP4MobyP4VEC3T1iP7TriggerT0ibf(
                    throwParams->molotovManager, &from, &landing, index, trigger,
                    throwParams->landingZone, target, 1, 1.0f);
            }
            MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, LizardThugMeshGroup_Shiv, 1);
            MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, LizardThugMeshGroup_Molotov, 0);
            state->timer = 0.0f;
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->idle, 0, 1, 0.0f);
            state->step = STEP_WALK;
            break;
        }
        state->timer += dt;
        break;
    }
    case STEP_WALK:
        AddScaled((VEC3 *)&moby->matrix.row[3], &moby->matrix.row[3], &moby->matrix.row[2],
                  self->anims->walk->speed);
        state->timer += self->anims->walk->speed;
        GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.row[3], 0.2f, 0, 1);
        Arena_FindMoverMoby__FP4MobyP9MobyMover(moby, mover);
        if (state->timer >= 10.0f) {
            Arena1CellDoor_Close__FP4Moby(door);
            Arena1CellBridge_Retract__FP4Moby(self->bridge);
            state->done = 1;
        }
        break;
    }
    Update__13ArenaBehaviorf(self, dt);
}
