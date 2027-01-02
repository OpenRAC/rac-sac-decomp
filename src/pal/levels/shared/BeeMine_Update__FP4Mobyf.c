/* BeeMine_Update__FP4Mobyf -- 4452 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a bee mine: flies its hive until it lands, sends the bees out one by one,
 * explodes or breaks and fades away. A landed hive hovers above the ground and
 * keeps its entry in the dynamic grid current; a poisonous one poisons what is
 * near it.
 * While hovering, a copy of the position is made that nothing reads, and the
 * result of the ground test is dropped, since the surface it fills in tells it.
 * The w of the position is copied and then written again before the explosion.
 * Only the position of the matrix copied there is read, and the result of the damage
 * call is dropped. The w of the direction given to a new bee is not set.
 * Whether the hive is a super hive is tested again for each kind of bee.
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

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct BeeMineState *state;     /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    unsigned int color;             /* 0x68 */
    char pad_6C[4];
    float timer;                    /* 0x70 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[8];
    unsigned short flags;           /* 0x0C */
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

typedef struct BeeMineState {
    struct PLAYER *player;          /* 0x000 */
    WorldGridTransientLink link;    /* 0x004 */
    VEC3 gravity;                   /* 0x01C */
    Moby *swarm;                    /* 0x028 */
    VEC3 spinAxis;                  /* 0x02C */
    unsigned int beesSpawned;       /* 0x038 */
    VEC3 velocity;                  /* 0x03C */
    float spinSpeed;                /* 0x048 */
    float alpha;                    /* 0x04C */
    unsigned int hoverFrames;       /* 0x050 */
    float scale;                    /* 0x054 */
    int buzzSound;                  /* 0x058 */
    char pad_5C[0x280];
    unsigned int fallFrames;        /* 0x2DC */
    float hoverHeight;              /* 0x2E0 */
    float hoverAngle;               /* 0x2E4 */
    unsigned int level;             /* 0x2E8 */
    float groundHeight;             /* 0x2EC */
    char pad_2F0[8];
    int beesLeft;                   /* 0x2F8 */
    unsigned char jetStarted;       /* 0x2FC */
    unsigned char scoutSent;        /* 0x2FD */
    unsigned char hasMod8;          /* 0x2FE */
    unsigned char hasMod7;          /* 0x2FF */
    unsigned char superHive;        /* 0x300 */
} BeeMineState;

typedef struct CollSurfaceInfo {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
    char pad_0E[2];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct LineSegment {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    VEC3 delta;                     /* 0x18 */
} LineSegment;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

typedef struct MobyPoisonConfig {
    int frames;                     /* 0x00 */
    float damage;                   /* 0x04 */
    int flags;                      /* 0x08 */
    int gadget;                     /* 0x0C */
    struct PLAYER *player;          /* 0x10 */
} MobyPoisonConfig;

/* The current player. */
typedef struct ActivePlayer {
    struct PLAYER *player;          /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern WorldGrid G_dynaGrid[];
extern DamageInfo g_weaponstats_damageInfo[];
extern float D_L03_00302A44;
extern const float D_L03_002D6440[];
extern const float D_L03_002D6448[];
extern const float D_L03_002D6450[];

extern int rand(void);
extern float sqrtf(float x);
extern float sinf(float x);
extern float fmodf(float x, float y);
extern int MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(
    const LineSegment *line, float *t, CollSurfaceInfo *surface);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *point, VEC3 *normal, VEC3 *a, VEC3 *b, float *t, CollSurfaceInfo *surface, const VEC3 *center,
    float radius, int mask, int c, int d, unsigned int e, int f);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *height, CollSurfaceInfo *surface, const VEC3 *pos, float length, int mask, int ignore);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC4 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in,
                                                                   const MATRIX3 *rotation);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern int GU_CheckLevelWater__FfPf(float height, float *waterHeight);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_SetOwner__FP4MobyP6PLAYER(Moby *moby, struct PLAYER *player);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC4 *pos);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
    const VEC4 *center, float radius, int damageId, Moby *source, struct PLAYER *player, unsigned int gadget,
    int formFlags, int typeFlags, int ignoreFlags, const VEC3 *direction, unsigned char *hit);
extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(unsigned int system, const VEC3 *pos,
    const VEC3 *velocity, float size, float x1, float x2, float x3, float x4, float x5, unsigned int color, float x6,
    int blend, unsigned int texture, float x7, int flag1, int flag2, int x8);
extern void MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(Moby *moby, const MobyPoisonConfig *config);
extern int BeeMine_CreateSwarmManager__FP4Moby(Moby *self);
extern void BeeMine_LandHive__FP4Moby(Moby *self);
extern void BeeMine_PlayBuzzSound__FP4Moby(Moby *self);
extern void BeeMine_DrawJet__FP4Moby(Moby *self);
extern void BeeMine_EmitPoison__FP4Moby(Moby *self);
extern void SwarmManager_SetBeeHQ__FP4MobyP4VEC4(Moby *swarm, VEC4 *pos);
extern void SwarmManager_SetBeeHQOnPlayer__FP4Moby(Moby *swarm);
extern void SwarmManager_StartSearching__FP4Moby(Moby *swarm);
extern int SwarmManager_FindNextEmptySlot__FP4Moby(Moby *swarm);
extern int SwarmManager_DoesAgentExist__FP4Moby(Moby *swarm);
extern void SwarmManager_AddBee__FP4MobyT0Ui(Moby *swarm, Moby *bee, unsigned int slot);
extern void SwarmManager_NoMoreBeesMate__FP4Moby(Moby *swarm);
extern Moby *ExplosiveBee_Spawn__FP4MobyT0P4VEC4T2UiUi16ExplosiveBeeType(
    Moby *hive, Moby *swarm, VEC4 *pos, VEC4 *direction, unsigned int slot, unsigned int level, int type);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void RemoveLink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                  unsigned int attributes, int grid)
{
    RemoveLink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

/* Moves the entry to the cells the moby covers now. */
static __inline__ void UpdateLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        RemoveLink(link);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ const VEC3 *CopyPoint(VEC3 *out, const VEC3 *in)
{
    Copy(out, in);
    return out;
}

/* Keeps an entry's owner out of its own collision tests. */
static __inline__ void SetIgnored(WorldGridTransientLink *link)
{
    link->flags |= 8;
}

static __inline__ void ClearIgnored(WorldGridTransientLink *link)
{
    link->flags &= ~8;
}

static __inline__ unsigned char IsAboveGround(float *height, CollSurfaceInfo *surface, const VEC3 *pos, float floor,
                                              int mask)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
        height, surface, pos, pos->y - floor, mask, 0);
}

static __inline__ unsigned char TouchesWorld(VEC3 *point, VEC3 *normal, const VEC3 *center, float radius, int mask)
{
    VEC3 a;
    VEC3 b;
    CollSurfaceInfo surface;
    float t;

    return MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
        point, normal, &a, &b, &t, &surface, center, radius, mask, 0, 0, 0, 1);
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void NormalizeAxis(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Makes the axes of a matrix perpendicular again, keeping its forward axis. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    NormalizeAxis(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    NormalizeAxis(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC4 *out, const VEC3 *in)
{
    float length = Length(in);
    float scale = 1.0f / length;

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    float forwardX = in->forward.x;
    float forwardY = in->forward.y;
    float forwardZ = in->forward.z;
    float forwardW = in->forward.w;
    float rightX = in->right.x;
    float rightY = in->right.y;
    float rightZ = in->right.z;
    float rightW = in->right.w;
    float upX = in->up.x;
    float upY = in->up.y;
    float upZ = in->up.z;
    float upW = in->up.w;
    float posX = in->pos.x;
    float posY = in->pos.y;
    float posZ = in->pos.z;
    float posW = in->pos.w;

    out->forward.x = forwardX;
    out->forward.y = forwardY;
    out->forward.z = forwardZ;
    out->forward.w = forwardW;
    out->right.x = rightX;
    out->right.y = rightY;
    out->right.z = rightZ;
    out->right.w = rightW;
    out->up.x = upX;
    out->up.y = upY;
    out->up.z = upZ;
    out->up.w = upW;
    out->pos.x = posX;
    out->pos.y = posY;
    out->pos.z = posZ;
    out->pos.w = posW;
}

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656612873e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + RandomUnit() * range;
}

static __inline__ void SpawnPuff(const VEC3 *pos, const VEC4 *velocity, float size, float life, float fade, int blend)
{
    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(1, pos, (const VEC3 *)velocity, size, 0.0f,
        life, life - fade, 0.02f, 0.01f, 0x80808080, 0.98f, blend, 0x7D, 0.0f, 1, 0, 0);
}

/* Notes that the bee with the special job has been sent out. */
static __inline__ void SetScoutSent(BeeMineState *state, int sent)
{
    state->scoutSent = sent;
}

static __inline__ const DamageInfo *GetDamageInfo(int index)
{
    return &g_weaponstats_damageInfo[index];
}

static __inline__ void ClearSurface(CollSurfaceInfo *surface)
{
    surface->kind = 0;
    surface->moby = 0;
}

static __inline__ void SetFloat(float *out, float value)
{
    *out = value;
}

static __inline__ float RandomBetween(float min, float max)
{
    float range = max - min;

    return min + range * RandomUnit();
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < 0.0f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned char NearlyEqual(float a, float b)
{
    if (!(__builtin_fabsf(a - b) <= 0.00001f))
        return 0;
    return 1;
}

/* Lets the hive hover above the ground. */
static __inline__ void Hover(Moby *self, BeeMineState *state)
{
    CollSurfaceInfo surface;
    VEC3 pos;
    float height;
    float startHeight = 0.0f;

    ClearSurface(&surface);
    SetFloat(&height, startHeight);
    Copy(&pos, (VEC3 *)&self->matrix.pos);
    pos.y += 0.25f;
    SetIgnored(&state->link);
    IsAboveGround(&height, &surface, &pos, G_dynaGrid[0].floorHeight, 0x828);
    ClearIgnored(&state->link);
    if (surface.kind != 0) {
        VEC3 start;
        int size;
        float limit;
        float drop;

        height -= 0.25f;
        pos.y -= height;
        state->groundHeight = pos.y;
        Copy(&start, (VEC3 *)&self->matrix.pos);
        size = state->level >= 3;
        state->hoverFrames++;
        state->hoverAngle += RandomBetween(D_L03_002D6448[size], D_L03_002D6450[size]);
        state->hoverAngle = WrapAngle(state->hoverAngle);
        height -= state->hoverHeight + sinf(state->hoverAngle) * D_L03_002D6440[size];
        state->hoverHeight += 0.1f;
        if (state->hoverHeight > 0.7f)
            state->hoverHeight = 0.7f;
        limit = state->hoverFrames * (10.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
        drop = *Min(&height, &limit);
        self->matrix.pos.y -= drop;
        if (state->swarm != 0) {
            if (state->superHive) {
                SwarmManager_SetBeeHQOnPlayer__FP4Moby(state->swarm);
            } else {
                SwarmManager_SetBeeHQ__FP4MobyP4VEC4(state->swarm, &self->matrix.pos);
            }
        }
        UpdateLink(&state->link, GetCollisionAttributes(self) | 0x10);
        if (NearlyEqual(drop, height))
            state->hoverFrames = 0;
    }
}

void BeeMine_Update__FP4Mobyf(Moby *self, float dt)
{
    BeeMineState *state = self->state;

    switch (self->mode) {
    case 0:
        if (BeeMine_CreateSwarmManager__FP4Moby(self)) {
            self->mode = 1;
            self->flags &= ~0x20;
        }
        break;

    case 1:
    case 2: {
        SetIgnored(&state->link);
        {
            float t;

            {
                LineSegment line;
                CollSurfaceInfo surface;
                VEC3 normal;
                VEC3 point;
                const VEC3 *start = CopyPoint(&line.start, (VEC3 *)&self->matrix.pos);
                const VEC3 *velocity = &state->velocity;

                line.end.x = start->x + velocity->x;
                line.end.y = start->y + velocity->y;
                line.end.z = start->z + velocity->z;
                line.delta.x = line.end.x - start->x;
                line.delta.y = line.end.y - start->y;
                line.delta.z = line.end.z - start->z;
                if (MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&line, &t, &surface)) {
                    if (surface.flags & 8) {
                        MOBY_DestroyMoby__FP4MobybN21(state->swarm, 1, 1, 1);
                        return;
                    }
                    BeeMine_LandHive__FP4Moby(self);
                } else if (TouchesWorld(&point, &normal, &line.end, 0.4f, 0x28)) {
                    BeeMine_LandHive__FP4Moby(self);
                } else {
                    MATRIX3 rotation;

                    if (self->mode == 2 ||
                        !IsAboveGround(&t, &surface, start, D_L03_00302A44, 0x28)) {
                        self->mode = 2;
                        if (++state->fallFrames >= 30) {
                            MOBY_DestroyMoby__FP4MobybN21(state->swarm, 1, 1, 1);
                            return;
                        }
                    }
                    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &state->spinAxis, state->spinSpeed);
                    Orthonormalize(&self->matrix);
                    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
                    if (state->scale < 1.0f) {
                        state->scale += 0.25f;
                        if (state->scale > 1.0f)
                            state->scale = 1.0f;
                        SetLength(&self->matrix.up, state->scale);
                        SetLength(&self->matrix.forward, state->scale);
                        SetLength(&self->matrix.right, state->scale);
                    }
                    Add(&state->velocity, &state->velocity, &state->gravity);
                    Copy((VEC3 *)&self->matrix.pos, &line.end);
                }
            }
        }
        SwarmManager_SetBeeHQ__FP4MobyP4VEC4(state->swarm, &self->matrix.pos);
        ClearIgnored(&state->link);
        if (GU_CheckLevelWater__FfPf(self->matrix.pos.y, 0)) {
            MOBY_DestroyMoby__FP4MobybN21(state->swarm, 1, 1, 1);
            return;
        }
        break;
    }

    case 3:
        if (state->superHive) {
            SwarmManager_SetBeeHQOnPlayer__FP4Moby(state->swarm);
        } else {
            SwarmManager_SetBeeHQ__FP4MobyP4VEC4(state->swarm, &self->matrix.pos);
        }
        SwarmManager_StartSearching__FP4Moby(state->swarm);
        BeeMine_PlayBuzzSound__FP4Moby(self);
        self->mode = 4;
        break;

    case 4:
        BeeMine_DrawJet__FP4Moby(self);
        self->timer += 1.0f / 25.0f;
        if (state->beesLeft != 0 && self->timer >= 4.0f / 25.0f) {
            int slot = SwarmManager_FindNextEmptySlot__FP4Moby(state->swarm);

            if (slot >= 0) {
                int superHive = state->superHive != 0;
                int type = superHive ? 5 : 0;
                short isFree = superHive;
                VEC4 direction;
                Moby *bee;

                if (!superHive && state->hasMod7 && (state->beesSpawned + 1) % 5 == 0) {
                    type = 2;
                } else if (!superHive && state->level >= 2 && !SwarmManager_DoesAgentExist__FP4Moby(state->swarm)) {
                    type = 3;
                    isFree = 1;
                } else if (!superHive && state->level != 0 && !state->scoutSent) {
                    SetScoutSent(state, 1);
                    type = 1;
                    isFree = 1;
                }
                Normalize(&direction, &state->velocity);
                bee = ExplosiveBee_Spawn__FP4MobyT0P4VEC4T2UiUi16ExplosiveBeeType(
                    self, state->swarm, &self->matrix.pos, &direction, slot, state->level, type);
                if (bee != 0) {
                    MOBY_SetOwner__FP4MobyP6PLAYER(bee, state->player);
                    SwarmManager_AddBee__FP4MobyT0Ui(state->swarm, bee, slot);
                    state->beesSpawned++;
                    if (!isFree)
                        state->beesLeft--;
                    self->timer = 0.0f;
                    if (state->beesLeft == 0)
                        SwarmManager_NoMoreBeesMate__FP4Moby(state->swarm);
                }
            }
        }
        break;

    case 7: {
        struct PLAYER *player = g_pActivePlayer.player;

        {
            MATRIX4 matrix;

            CopyMatrix(&matrix, &self->matrix);
            matrix.pos.w = 1.0f;
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &self->matrix.pos);
            WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
                &matrix.pos, 3.0f, state->level + 0x49, self, player, 4, 0x129, 0x101, 0x36, 0, 0);
            state->swarm = 0;
            self->mode = 8;
            self->flags |= 0x20;
        }
        break;
    }

    case 6: {
        unsigned int i;

        self->color = 0xFFFFFFFF;
        self->flags |= 0x40;
        state->swarm = 0;
        state->jetStarted = 0;
        for (i = 0; i < 8; i++) {
            VEC3 pos;
            float size;
            float life;

            pos.x = self->matrix.pos.x + RandomRange(-0.2f, 0.2f);
            pos.y = self->matrix.pos.y + RandomRange(-0.2f, 0.2f);
            pos.z = self->matrix.pos.z + RandomRange(-0.2f, 0.2f);
            size = RandomRange(0.75f, 1.0f);
            life = RandomRange(25.0f, 35.0f);
            {
                float rise = 0.03f;
                VEC4 velocity = {0.0f, rise, 0.0f, 0.0f};

                SpawnPuff(&pos, &velocity, size, life, 8.0f, i < 2 ? 3 : 1);
            }
        }
        self->mode = 8;
        break;
    }

    case 8:
        if (state->alpha != 0.0f) {
            state->alpha -= 510.0f * (1.0f / 25.0f);
            if (state->alpha < 0.0f)
                state->alpha = 0.0f;
            self->color = ((unsigned int)state->alpha << 24) | (self->color & 0xFFFFFF);
        } else {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        break;
    }

    if (self->mode >= 4)
        Hover(self, state);

    if (state->hasMod8) {
        Moby *mobys[32];
        int count;

        BeeMine_EmitPoison__FP4Moby(self);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            mobys, 32, &self->matrix.pos, 1.6f, 0x129, 0x101, 2, 1);
        if (count != 0) {
            const DamageInfo *info = GetDamageInfo(state->level + 0x51);
            MobyPoisonConfig config;
            int i;

            config.frames = 75;
            config.damage = info->value;
            config.flags = info->b;
            config.player = state->player;
            config.gadget = 4;
            for (i = 0; i < count; i++)
                MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(mobys[i], &config);
        }
    }
}
