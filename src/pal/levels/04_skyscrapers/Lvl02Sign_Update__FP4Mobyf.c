/* Lvl02Sign_Update__FP4Mobyf -- 2136 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the falling sign.  It waits until both supports are broken, then tips
 * over with growing speed while carrying the player standing on it, and when it
 * reaches the ground it opens its door, throws sparks and shrapnel, shakes the
 * camera and hides itself.
 *
 * The retail code itself computes and stores two points that are never read, the
 * one before the turn and the one after it, and stores the x and y of the sparks'
 * normal before replacing them with their negated values.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    unsigned char count; /* 0x00 */
    char pad_01[3];
    void *prims;         /* 0x04 */
} CollPrims;

typedef struct {
    char pad_00[0xC];
    CollPrims *coll; /* 0x0C */
    char pad_10[0x24];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct Moby Moby;

typedef struct {
    Moby *supports[2]; /* 0x00 */
} SignParams;

typedef struct {
    unsigned short slot; /* 0x00 */
    char pad_02;
    unsigned char grid;  /* 0x03 */
} GridHandle;

typedef struct {
    GridHandle handle;       /* 0x00 */
    char pad_04[4];
    float speed;             /* 0x08 */
    float angle;             /* 0x0C */
    char pad_10[4];
    unsigned int crashSound; /* 0x14 */
    unsigned int fallSound;  /* 0x18 */
    unsigned int tipSound;   /* 0x1C */
} SignState;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[4];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    SignParams *params;         /* 0x54 */
    SignState *state;           /* 0x58 */
    unsigned int door;          /* 0x5C */
    char pad_60[4];
    unsigned int flags;         /* 0x64 */
    char pad_68[4];
    unsigned int color;         /* 0x6C */
    int target;                 /* 0x70 */
    unsigned short drawFlags;   /* 0x74 */
    unsigned char drawDistance; /* 0x76 */
};

typedef struct {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} PLAYER;

typedef struct {
    char pad_00[8];
    unsigned short flags; /* 0x08 */
    char pad_0A[6];
} GridNode;

typedef struct {
    char pad_00[0x64];
    GridNode *nodes; /* 0x64 */
} WorldGrid;

typedef struct {
    VEC3 normal;        /* 0x00 */
    VEC3 left;          /* 0x0C */
    VEC3 up;            /* 0x18 */
    VEC3 pos;           /* 0x24 */
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    const void *config; /* 0x48 */
} SPARK_WedgeEmitter;

typedef struct {
    char pad_00[0x34];
} ShrapnelModel;

typedef struct {
    char pad_00[0x20];
    ShrapnelModel *models; /* 0x20 */
    char pad_24[4];
    int count;             /* 0x28 */
} LWSHRAPNEL_Group;

extern PLAYER *g_pActivePlayer;
extern WorldGrid G_dynaGrid[];
extern int D_L04_0028A858;
extern char D_L04_002CD778[];
extern LWSHRAPNEL_Group D_L04_003D3248;

extern int rand(void);
extern void Lvl02Sign_GetSoundPos__FP4MobyP4VEC3(Moby *moby, VEC3 *out);
extern void Lvl02Sign_Rotate__FP4Mobyf(Moby *moby, float angle);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const void *m);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const void *a, const void *b);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(float *dist, VEC3 *hit, const VEC3 *start, const void *prims, int count, const void *matrix);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void GLOBALVARS_SetDoorOpen__FUi(unsigned int door);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int system, const SPARK_WedgeEmitter *e, int wanted, float age, float step);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(const VEC3 *v);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *model, const void *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

#define CARRY_PLAYER(local, moby) \
    ({ \
        MATRIX4 world; \
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&world, local, moby); \
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &world); \
    })

static __inline__ void AddScaled(VEC3 *out, const VEC3 *p, const VEC4 *dir, float s)
{
    out->x = p->x + dir->x * s;
    out->y = p->y + dir->y * s;
    out->z = p->z + dir->z * s;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->x = -out->x;
    out->y = -out->y;
    out->z = -out->z;
}

static __inline__ void Copy(float *out, const float *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + rand() * (1.0f / 2147483648.0f) * range;
}

static __inline__ GridNode *NodeAt(GridNode *nodes, int slot)
{
    return nodes + slot;
}

static __inline__ void SetNodeFlags(const GridHandle *handle, int flags)
{
    if (handle->slot != 0xFFFF) {
        GridNode *nodes = G_dynaGrid[handle->grid].nodes;

        if (nodes != 0) {
            NodeAt(nodes, handle->slot)->flags |= flags;
        }
    }
}

static __inline__ void ClearNodeFlags(const GridHandle *handle, int flags)
{
    if (handle->slot != 0xFFFF) {
        GridNode *nodes = G_dynaGrid[handle->grid].nodes;

        if (nodes != 0) {
            NodeAt(nodes, handle->slot)->flags &= ~flags;
        }
    }
}

static __inline__ void EmitSmoke(const LWSHRAPNEL_Group *group, const VEC3 **pieces)
{
    int i;

    for (i = 0; i < group->count; i++) {
        const VEC3 *piece = pieces[i];

        if (piece != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(piece, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&group->models[i], 0)->w);
        }
    }
}

void Lvl02Sign_Update__FP4Mobyf(Moby *self, float dt)
{
    SignState *state = self->state;
    SignParams *params = self->params;
    VEC3 soundPos;

    if (state->tipSound == 0) {
        Lvl02Sign_GetSoundPos__FP4MobyP4VEC3(self, &soundPos);
    }
    if (self->mode == 0) {
        unsigned int i;

        for (i = 0; i < 2.0f; i++) {
            if (params->supports[i] != 0 && params->supports[i]->mode != 2) {
                return;
            }
        }
        self->mode = 1;
        self->target = 0;
        state->speed = 1.0f / 50.0f;
        state->angle = 0.0f;
    } else if (self->mode == 1) {
        VEC3 before;
        MATRIX4 local;
        MATRIX4 inverse;
        VEC3 after;
        VEC3 hit;
        VEC3 start;
        float dist;
        CollPrims *coll;
        unsigned char standing;
        int landed;

        Lvl02Sign_GetSoundPos__FP4MobyP4VEC3(self, &soundPos);
        if (!SOUND_IsHandleValid__FUi(state->fallSound)) {
            state->fallSound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x18825D43, &soundPos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        } else {
            SOUND_SetPosition__FUiPC4VEC3(state->fallSound, &soundPos);
        }
        if (state->tipSound != 0) {
            AddScaled(&before, &self->pos, &self->forward, 8.5f);
            SOUND_SetPosition__FUiPC4VEC3(state->tipSound, &before);
        }

        landed = 0;
        state->angle += state->speed;
        if (state->angle >= 1.57079637f) {
            state->speed -= state->angle - 1.57079637f;
            landed = 1;
        }

        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, self);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&local, g_pActivePlayer, &inverse);
        AddScaled(&before, &self->pos, &self->forward, 5.0f);
        Lvl02Sign_Rotate__FP4Mobyf(self, state->speed);
        AddScaled(&after, &self->pos, &self->forward, 5.0f);
        SetNodeFlags(&state->handle, 8);

        dist = 10.0f;
        Copy(&start.x, &g_pActivePlayer->pos.x);
        start.y += 2.0f;
        coll = self->type->forms[self->form].coll;
        standing = MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(&dist, &hit, &start, coll->prims, coll->count, self);
        if (standing) {
            CARRY_PLAYER(&local, self);
        }

        if (landed) {
            VEC3 crashPos;
            VEC3 shake;
            SPARK_WedgeEmitter sparks;
            const VEC3 *pieces[16];
            LWSHRAPNEL_Group *group;
            int n;

            Lvl02Sign_GetSoundPos__FP4MobyP4VEC3(self, &crashPos);
            if (!SOUND_IsHandleValid__FUi(state->crashSound)) {
                state->crashSound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x1293CA83, &crashPos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            }
            self->drawDistance = 20;
            self->mode = 2;
            self->target = 0;
            GLOBALVARS_SetDoorOpen__FUi(self->door);

            sparks.config = D_L04_002CD778;
            Negate(&sparks.normal, &self->up);
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&sparks.up, &sparks.left, &sparks.normal);
            sparks.field_3C = sparks.field_38 = 0.52359879f;
            sparks.field_30 = 0.05f;
            sparks.field_34 = 0.1f;
            sparks.field_44 = 1.0f;
            sparks.field_40 = self->pos.y;
            for (n = 0; n < 100; n++) {
                AddScaled(&sparks.pos, &self->pos, &self->forward, RandRange(0.0f, 17.0f));
                AddScaled(&sparks.pos, &sparks.pos, &self->right, RandRange(-1.75f, 1.75f));
                EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L04_0028A858, &sparks, 1, 0.0f, 0.0f);
            }

            shake.x = RandRange(100.0f, 250.0f);
            shake.y = RandRange(300.0f, 500.0f);
            shake.z = 0.0f;
            CAMSHAKE_VelocityImpulse__FPC4VEC3(&shake);

            group = &D_L04_003D3248;
            LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, self, pieces);
            EmitSmoke(group, pieces);
            ClearNodeFlags(&state->handle, 8);
            self->drawFlags |= 2;
        }

        state->speed += 0.2f * (1.0f / 50.0f) * (1.0f / 50.0f);
        if (state->speed > 1.0f / 25.0f) {
            state->speed = 1.0f / 25.0f;
        }
    } else if (self->mode == 2) {
        self->color = 0xFF555555;
        self->flags |= 0x40;
    } else if (self->mode == 3) {
        unsigned int i;

        Lvl02Sign_GetSoundPos__FP4MobyP4VEC3(self, &soundPos);
        if (SOUND_IsHandleValid__FUi(state->crashSound)) {
            SOUND_SetPosition__FUiPC4VEC3(state->crashSound, &soundPos);
        }
        for (i = 0; i < 2.0f; i++) {
            MOBY_DestroyMoby__FP4MobybN21(params->supports[i], 1, 1, 1);
        }
        self->drawDistance = 20;
        self->mode = 2;
        self->target = 0;
        self->drawFlags |= 2;
    }
}
