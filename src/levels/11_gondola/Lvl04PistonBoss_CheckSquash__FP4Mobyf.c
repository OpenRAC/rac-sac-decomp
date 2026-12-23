/* Lvl04PistonBoss_CheckSquash__FP4Mobyf -- 828 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the player and pushes him out along the rail when he is caught between
 * the boss and the piston beside it.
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

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
} MATRIX4;

typedef struct MobyCollPrim MobyCollPrim;

typedef struct MobyCollision {
    unsigned char numPrims;         /* 0x00 */
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollision;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyCollision *collision;       /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct PistonBossParams {
    char pad_00[0x20];
    Moby *piston;                   /* 0x20 */
    char pad_24[0xD];
    unsigned char otherRail;        /* 0x31 */
    char pad_32[6];
    Moby *target;                   /* 0x38 */
} PistonBossParams;

typedef struct PistonBossState {
    char pad_00[0x18];
    VEC4 railDir;                   /* 0x18 */
    VEC4 otherRailDir;              /* 0x28 */
    char pad_38[0xAC];
    float radius;                   /* 0xE4 */
} PistonBossState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x28];
    int unk_28C;                    /* 0x28C */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern unsigned char MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    float *t, VEC3 *point, VEC3 *normal, const VEC3 *center, float radius, const MobyCollPrim *prims,
    int numPrims, const MATRIX4 *matrix);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source,
    int force);

#define SQUASH_RADIUS(state) ((state)->radius * 1.3f)

static __inline__ unsigned char IntersectSphereWithMoby(float *t, VEC3 *point, VEC3 *normal,
                                              const VEC3 *center, float radius, const Moby *moby)
{
    const MobyCollision *collision = moby->type->forms[moby->form].collision;

    return MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
        t, point, normal, center, radius, collision->prims, collision->numPrims, &moby->matrix);
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float DotVec3(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void AddScaledVec3(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Lvl04PistonBoss_CheckSquash__FP4Mobyf(Moby *self, float damage)
{
    PistonBossState *state = self->state;
    PistonBossParams *params = self->params;
    PLAYER *player = g_pActivePlayer;
    Moby *piston = params->piston;
    const VEC3 *bossPos = &self->matrix.pos;
    const VEC3 *pistonPos = &piston->matrix.pos;
    VEC3 point;
    VEC3 normal;
    VEC3 toTarget;
    VEC3 toBoss;
    VEC4 hitPos;
    float t;

    if (IntersectSphereWithMoby(&t, &point, &normal, bossPos, SQUASH_RADIUS(state), player->moby)
        && IntersectSphereWithMoby(&t, &point, &normal, pistonPos, SQUASH_RADIUS(state), player->moby)
        && DistanceSq(pistonPos, bossPos) < 0.7f) {
        const VEC3 *dir = (const VEC3 *)(params->otherRail ? &state->otherRailDir : &state->railDir);
        float side;
        float depth;
        float reach;

        SubVec3(&toTarget, &params->target->matrix.pos, pistonPos);
        side = DotVec3(&toTarget, dir);
        SubVec3(&toBoss, bossPos, (VEC3 *)&player->pos);
        depth = DotVec3(&toBoss, dir);
        CopyVec4(&hitPos, &player->pos);
        reach = SQUASH_RADIUS(state) + 0.45f;
        if (side > 0.0f || params->otherRail)
            AddScaledVec3((VEC3 *)&player->pos, (VEC3 *)&player->pos, dir, reach + depth);
        else
            AddScaledVec3((VEC3 *)&player->pos, (VEC3 *)&player->pos, dir, -reach + depth);
        CopyVec3(&player->moby->matrix.pos, (VEC3 *)&player->pos);

        if (damage > 0.0f && player->unk_28C != 0)
            damage = 0.0f;
        player->unk_28C = 0;
        PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(damage, 2, 2, &hitPos, 0,
                                                                             self, 0);
    }
}
