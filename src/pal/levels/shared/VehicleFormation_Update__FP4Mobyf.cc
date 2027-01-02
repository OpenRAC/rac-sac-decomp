/* VehicleFormation_Update__FP4Mobyf -- 1548 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a formation of enemy vehicles: waits, creates its vehicles around the player at places
 * that are free, then moves them with the player, gives them their turns to attack and starts the
 * next formation when none is left.
 *
 * As in the retail code, x and z of the player's place are stored and then overwritten by the moved
 * ones before anything reads them.
 *
 * C++ source: the places and normals of the new vehicles give their stack back at the end of their
 * block, and the place of a moving vehicle uses it again.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    struct MobyType *type;                  /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    int flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)

typedef struct Offset {
    float x;                                /* 0x00 */
    float z;                                /* 0x04 */
} Offset;

typedef struct FormationShape {
    int count;                              /* 0x00 */
    u32 attacks;                            /* 0x04: two bits per side */
    unsigned char keepsSides;               /* 0x08 */
    const Offset *offsets;                  /* 0x0C */
} FormationShape;

typedef struct FormationParams {
    Moby *next;                             /* 0x00 */
    char pad_04[4];
    float attackTime;                       /* 0x08 */
    unsigned char isContinuePoint;          /* 0x0C */
    unsigned char kind;                     /* 0x0D */
} FormationParams;

typedef struct FormationSlot {
    Moby *vehicle;                          /* 0x00 */
    int side;                               /* 0x04 */
} FormationSlot;

typedef struct FormationState {
    FormationSlot slots[3];                 /* 0x00 */
    int count;                              /* 0x18 */
    unsigned char singleFile;               /* 0x1C */
} FormationState;

typedef struct EnemyState EnemyState;

/* Virtual functions of the enemy vehicles. */
typedef struct EnemyVtable {
    char pad_00[8];
    short startDelta;                       /* 0x08 */
    short pad_0A;
    void (*start)(void *self, Moby *moby, const VEC3 *pos, const VEC3 *normal); /* 0x0C */
    short moveDelta;                        /* 0x10 */
    short pad_12;
    void (*move)(void *self, Moby *moby, Moby *formation, const VEC3 *pos, int attack, int index); /* 0x14 */
} EnemyVtable;

struct EnemyState {
    char pad_00[0x90];
    const EnemyVtable *vtable;              /* 0x90 */
};

typedef struct ObjectView {
    char pad_00[0x118];
    int lightMask;                          /* 0x118 */
} ObjectView;

extern "C" {
extern Moby *g_cvPMoby;
extern const FormationShape D_L08_00225040[];
extern const Offset D_L08_00225028[];
extern const u32 D_L08_00225070[];

/* The number of the current enemy, and the one kept for the continue point. */
typedef struct EnemyNumber {
    int current;                            /* 0x00 */
    int kept;                               /* 0x04 */
} EnemyNumber;
extern EnemyNumber D_L08_001F06D0;

extern int VehicleSection_ValidCreatePos__FPC4VEC3(const VEC3 *pos);
extern int VehicleSection_ClampToFloorInBound__FP4VEC3ffT0Pi(VEC3 *pos, float a, float b, VEC3 *normal, int *group);
extern int VehicleFormation_ValidCreatePos__FP4VEC3(VEC3 *pos);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(u32 id, u32 form, const MATRIX4 *matrix, unsigned char flags);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void VehicleFormation_ChangeToTypeA__FP4Moby(Moby *self);
extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void VehicleSection_SetContinuePoint__Fv(void);
extern void VehicleChallengeController_SetContinuePoint__Fv(void);
extern void VehicleFormation_SetContinueFormation__FP4Moby(Moby *formation);
extern void VehicleFormation_Activate__FP4Moby(Moby *formation);
extern void VehicleSectionEnder_BeginTheEnd__Fv(void);
extern void VehicleFormation_Deactivate__FP4Moby(Moby *formation);
}

static __inline__ Moby *CreateVehicle(u32 id)
{
    Moby *moby;

    if (id == 0xB69D5A62)
        moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xB69D5A62, 0x964444D5, 0, 0);
    else
        moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(id, id, 0, 0);
    return moby;
}

static __inline__ void Show(Moby *moby)
{
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, 1, 0);
        moby->flags &= ~0x20;
    }
}

static __inline__ void MoveVehicle(Moby *moby, Moby *formation, const VEC3 *pos, int attack, int index)
{
    EnemyState *enemy = (EnemyState *)moby->state;

    enemy->vtable->move((char *)enemy + enemy->vtable->moveDelta, moby, formation, pos, attack, index);
}

static __inline__ void AddOffset(VEC3 *pos, const Offset *offset)
{
    pos->x += offset->x;
    pos->z += offset->z;
}

/* The mask is extended before it is inverted, so the test always succeeds, as in the retail code. */
static __inline__ void UpdateLight(Moby *moby)
{
    int mask = ~moby->drawFlags;

    if (mask != 0 && moby->object != 0)
        ((ObjectView *)moby->object)->lightMask = mask;
}

static __inline__ int CountDown(Moby *self)
{
    self->timer -= 1.0f;
    return self->timer <= 0.0f;
}

extern "C" void VehicleFormation_Update__FP4Mobyf(Moby *self, float dt)
{
    FormationParams *params = (FormationParams *)self->params;
    FormationState *state = (FormationState *)self->state;
    const FormationShape *shape = &D_L08_00225040[params->kind];

    if (self->phase == 1) {
        VEC3 pos[3];
        VEC3 normal[3];

        self->timer -= 1.0f;
        if (self->timer > 0.0f)
            return;
        for (int n = 0; n < shape->count; n++) {
            const VEC3 *from = POS(g_cvPMoby);

            Copy3(&pos[n], from);
            AddOffset(&pos[n], &shape->offsets[n]);
            pos[n].z -= 6.0f;
            if (!VehicleSection_ValidCreatePos__FPC4VEC3(&pos[n]))
                return;
            if (!VehicleSection_ClampToFloorInBound__FP4VEC3ffT0Pi(&pos[n], 1.0f, 4.0f, &normal[n], 0)) {
                pos[n].x -= shape->offsets[n].x;
                if (!VehicleSection_ClampToFloorInBound__FP4VEC3ffT0Pi(&pos[n], 1.0f, 4.0f, &normal[n], 0))
                    return;
            }
            if (!VehicleFormation_ValidCreatePos__FP4VEC3(&pos[n]))
                return;
        }
        self->phase = 2;
        for (int i = 0; i < shape->count; i++) {
            Moby *vehicle = CreateVehicle(D_L08_00225070[self->mode]);
            EnemyState *enemy;

            Show(vehicle);
            enemy = (EnemyState *)vehicle->state;
            enemy->vtable->start((char *)enemy + enemy->vtable->startDelta, vehicle, &pos[i], &normal[i]);
            state->slots[state->count].vehicle = vehicle;
            state->slots[state->count].side = i;
            state->count++;
        }
        self->timer = 50.0f;
    }

    const VEC3 *player = POS(g_cvPMoby);
    int attack = CountDown(self);

    if (attack)
        self->timer += params->attackTime * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();

    int changed = 0;

    if (state->singleFile) {
        state->singleFile = 0;
        changed = 1;
        attack = 0;
    }

    for (int index = 0; index < state->count; index++) {
        Moby *vehicle = state->slots[index].vehicle;
        int side = state->slots[index].side;
        int turn;
        VEC3 pos;

        Copy3(&pos, player);
        if (changed) {
            const Offset *offsets = D_L08_00225028;

            if (shape->keepsSides)
                AddOffset(&pos, &offsets[side]);
            else
                AddOffset(&pos, &offsets[index]);
        } else {
            pos.x += shape->offsets[side].x;
            pos.z += shape->offsets[side].z;
            if (self->mode == 2 && params->kind == 0)
                pos.x += shape->offsets[side].x * 0.5f;
            else if (self->mode == 4 && params->kind != 0)
                pos.z = index == 0 ? pos.z + 0.25f : pos.z - 0.25f;
        }
        turn = 0;
        if (attack)
            turn = (shape->attacks >> (side * 2)) & 3;
        MoveVehicle(vehicle, self, &pos, turn, index);
        if ((vehicle->flags & 1) == 0) {
            state->count--;
            D_L08_001F06D0.current++;
            state->slots[index].vehicle = state->slots[state->count].vehicle;
            if (!shape->keepsSides)
                state->slots[index].side = state->slots[state->count].side;
            index--;
        }
        UpdateLight(vehicle);
    }
    if ((params->kind == 1 || params->kind == 2) && state->count < D_L08_00225040[params->kind].count)
        VehicleFormation_ChangeToTypeA__FP4Moby(self);
    if (state->count == 0) {
        if (params->isContinuePoint && !VehicleChallengeController_GetCurrentChallenge__Fv()) {
            VehicleSection_SetContinuePoint__Fv();
            VehicleChallengeController_SetContinuePoint__Fv();
            VehicleFormation_SetContinueFormation__FP4Moby(params->next);
        }
        if (params->next != 0)
            VehicleFormation_Activate__FP4Moby(params->next);
        else
            VehicleSectionEnder_BeginTheEnd__Fv();
        VehicleFormation_Deactivate__FP4Moby(self);
    }
}
