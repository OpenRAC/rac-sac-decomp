/* Nefarious_UpdateMovement__FP4Mobyb -- 1492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the boss: turns it to the player and, unless it only turns, sends it to its
 * place or keeps it ten units away from the player inside its area, then puts it
 * in the world grid again. The results of the turning spring and of the two navigation
 * calls are not used.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

typedef struct Trigger {
    char pad_00[0x34];
    VEC3 pos;                               /* 0x34 */
} Trigger;

typedef struct Navigate {
    char pad_00[0x10];
    Trigger *area;                          /* 0x10 */
    char pad_14[0x20];
} Navigate;

struct NavigateParams;

typedef struct NefariousParams {
    Navigate navigate;                      /* 0x00 */
    char pad_34[8];
    struct Moby *post;                      /* 0x3C */
} NefariousParams;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;                   /* 0x4B */
} MobyType;

typedef struct GridLink {
    struct GridLink *next;                  /* 0x00 */
    char pad_04[0xB];
    unsigned char isLarge;                  /* 0x0F */
    struct Moby *moby;                      /* 0x10 */
    struct GridLink **prev;                 /* 0x14 */
} GridLink;

typedef struct NefariousData {
    char pad_00[0x58];
    int anim;                               /* 0x58 */
    float turnSpeed;                        /* 0x5C */
    VEC2 strafe;                            /* 0x60 */
    GridLink link;                          /* 0x68 */
    unsigned char suitActive;               /* 0x80 */
} NefariousData;

typedef struct Moby {
    VEC3 left;                              /* 0x00 */
    char pad_0C[4];
    VEC3 up;                                /* 0x10 */
    char pad_1C[4];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0xF];
    NefariousParams *params;                /* 0x54 */
    NefariousData *data;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

struct VEC4;

extern ActivePlayer g_pActivePlayer;
extern WorldGrid G_dynaGrid[];
extern const struct NavigateParams D_L30_002995C0;
extern float sqrtf(float x);
extern void MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(VEC2 *dir, float *speed, const VEC2 *goal, float stiffness, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float time, int restart, int loop, float start);
extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const Trigger *trigger, VEC3 *point);
extern int GU_IsPointToLeft__H2Z4VEC2Z4VEC2_PCX01PCX11_b(const VEC2 *direction, const VEC2 *point);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(Navigate *navigate, struct VEC4 *pos, VEC2 *strafe, const struct NavigateParams *params, unsigned int flags);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, GridLink *link, const VEC3 *min, const VEC3 *max, unsigned int flags);

static __inline__ void SetVec2(VEC2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

static __inline__ void SetFlat(VEC3 *out, const VEC2 *in)
{
    out->x = in->x;
    out->z = in->y;
}

static __inline__ void SubFlat(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Gives the vector a length of one; returns the length it had. */
static __inline__ float Normalize(VEC2 *v)
{
    float scale = v->x * v->x + v->y * v->y;
    float one = 1.0f;
    float length;

    if (scale < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

/* Does the same, but a nearly zero vector becomes the fallback. */
static __inline__ void NormalizeOr(VEC2 *v, const VEC2 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y;

    if (lengthSq < 9.53674316e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
    } else {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        v->x = scale * v->x;
        v->y = scale * v->y;
    }
}

static __inline__ float DistanceXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

static __inline__ void SetIdle(Moby *moby)
{
    moby->data->anim = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
}

static __inline__ void UnlinkNode(GridLink *link)
{
    if (link->prev != 0) {
        *link->prev = link->next;
        if (link->next != 0) {
            link->next->prev = link->prev;
        }
        link->prev = 0;
    }
}

static __inline__ void AddToGrid(GridLink *link, VEC3 *min, VEC3 *max, unsigned int flags, int isLarge)
{
    UnlinkNode(link);
    link->isLarge = isLarge;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[isLarge], link, min, max, flags);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetGridFlags(Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;
    int bit;

    if (form->unk_0C == 0) {
        flags = plain;
    }
    if (form->unk_10 != 0) {
        flags |= 0x100;
    }
    if (form->unk_14 != 0) {
        flags |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        flags |= 0x800;
    }
    bit = (moby->flags >> 3) & 1;
    if (bit != 0) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ void UpdateLink(GridLink *link, unsigned int flags)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->moby)) {
        AddToGrid(link, &min, &max, flags, IsLarge(&min, &max));
    } else {
        UnlinkNode(link);
    }
}

void Nefarious_UpdateMovement__FP4Mobyb(Moby *moby, int turnOnly)
{
    const VEC3 *playerPos = &g_pActivePlayer.player->pos;
    NefariousParams *params = moby->params;
    NefariousData *data = moby->data;
    VEC2 toPlayer;
    VEC2 forward;
    VEC3 goal;
    float distance;

    SetVec2(&forward, moby->forward.x, moby->forward.z);
    toPlayer.x = playerPos->x - moby->pos.x;
    toPlayer.y = playerPos->z - moby->pos.z;
    distance = Normalize(&toPlayer);
    MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(&forward, &data->turnSpeed, &toPlayer, 15.0f * (1.0f / 25.0f), 0.606530666f);
    SetFlat(&moby->forward, &forward);
    moby->forward.y = 0.0f;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&moby->left, &moby->up, &moby->forward);
    if (turnOnly) {
        return;
    }
    if (!data->suitActive) {
        Copy(&goal, &params->post->pos);
        if (DistanceXZ(&moby->pos, &goal) < 0.25f) {
            if (data->anim != 0) {
                SetIdle(moby);
            }
            return;
        }
    } else if (distance < 10.0f) {
        Trigger *area;

        Copy(&goal, playerPos);
        goal.x += toPlayer.x * -10.0f;
        goal.z += toPlayer.y * -10.0f;
        area = params->navigate.area;
        if (!TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(area, &goal)) {
            float side = 2.0f * (10.0f - DistanceXZ(playerPos, &goal));
            VEC2 away;
            VEC2 fromCenter;

            SetVec2(&away, -toPlayer.x, -toPlayer.y);
            SubFlat(&fromCenter, &moby->pos, &area->pos);
            NormalizeOr(&fromCenter, &away);
            if (GU_IsPointToLeft__H2Z4VEC2Z4VEC2_PCX01PCX11_b(&away, &fromCenter)) {
                goal.x -= fromCenter.y * side;
                goal.z += fromCenter.x * side;
            } else {
                goal.x += fromCenter.y * side;
                goal.z -= fromCenter.x * side;
            }
        }
    } else {
        Copy(&goal, playerPos);
        goal.x += toPlayer.x * -10.0f;
        goal.z += toPlayer.y * -10.0f;
    }
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(&params->navigate, &goal, 0);
    Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(&params->navigate, (struct VEC4 *)&moby->pos, &data->strafe, &D_L30_002995C0, 0x100);
    UpdateLink(&data->link, GetGridFlags(moby) | 0x10);
}
