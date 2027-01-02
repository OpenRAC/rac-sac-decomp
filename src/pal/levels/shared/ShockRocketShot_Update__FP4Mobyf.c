/* ShockRocketShot_Update__FP4Mobyf -- 3200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a shock rocket shot: tracks its target, explodes and shocks what is
 * around on a hit, draws the two layers of its trail, emits smoke for the
 * upgraded weapon, and keeps its shock bolts and light on the shot.
 *
 * As in the original code, damage modes 0 and 1 are tested although they give the
 * same value as the default, the camera matrix is tested twice, and zero is added
 * to the texture offset at the head of the trail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef int (*HitFn)(float damage, Moby *target, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct ShockRocketShotState {
    char pad_00[0x08];
    Moby *target;                   /* 0x08 */
    unsigned int bolts[3];          /* 0x0C */
    char pad_18[4];
    VEC3 velocity;                  /* 0x1C */
    float speed;                    /* 0x28 */
    char pad_2C[0x34 - 0x2C];
    unsigned short level;           /* 0x34 */
    char pad_36[2];
    float smokeTime;                /* 0x38 */
    float trailOffset;              /* 0x3C */
    char pad_40[4];
    float blastRadius;              /* 0x44 */
    float unk_48;                   /* 0x48 */
} ShockRocketShotState;

struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 at;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    ShockRocketShotState *state;    /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                    /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

typedef struct ShotHit {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    VEC3 pos;                       /* 0x18 */
    char pad_24[0xC];
} ShotHit;

typedef struct TrailVertex {
    float u, v;                     /* 0x00 */
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
} TrailVertex;

typedef struct SweptSphereEmitter {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    float unk_18;                   /* 0x18 */
    float radius;                   /* 0x1C */
    void *unk_20;                   /* 0x20 */
    void *unk_24;                   /* 0x24 */
} SweptSphereEmitter;

extern PLAYER *g_pActivePlayer;
extern DamageInfo g_weaponstats_damageInfo[];
extern unsigned char g_cam_HasBeenUpdated;
extern VEC4 g_cam_worldMat[4];
extern VEC4 g_identityMatrix[4];
extern unsigned int g_shockRocketShot_trail_mat;
extern unsigned int g_shockRocketShot_trail_mat2;
extern char D_L03_003DABD0[];
extern float D_L03_002D8438[];
extern char D_L03_002D84B8[];
extern char D_L03_002D8498[];
extern int D_L03_00296650;

extern float sqrtf(float x);
extern float floorf(float x);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const void *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void electricXplo_Spawn__FP4MobyP4VEC4ff(Moby *moby, VEC4 *pos, float radius, float b);
extern void ShockRocketShot_TrackTarget__FP4Mobyf(Moby *self, float dt);
extern int func_L03_122878(float speed, Moby *self, ShotHit *hit, VEC3 *velocity, Moby *ignore);
extern int SRS_ShockMoby__FP4MobyT0Sc(Moby *self, Moby *target, signed char slot);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, int gadget, Moby *moby, int result);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *m, int n);
extern unsigned int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, VEC4 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern TrailVertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);
extern void FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff(int material, const SweptSphereEmitter *emitter, int count, float first, float step);
extern void ShockBoltData_Update__FUiP4VEC3(unsigned int bolt, VEC4 *pos);
extern void LIGHT_DynamicPointLight__FPC4VEC3Uif(VEC4 *pos, unsigned int color, float radius);

static __inline__ VEC4 *CamMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Set4(VEC4 *out, const VEC3 *v, float w)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = w;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled3(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Cross3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSq3(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void SetLength3(VEC3 *out, const VEC3 *v, float length)
{
    float k;

    k = length / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void SetLengthSafe3(VEC3 *out, const VEC3 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (!(len2 < 9.5367431640625e-07f)) {
        k = length / sqrtf(len2);
        out->x = k * v->x;
        out->y = k * v->y;
        out->z = k * v->z;
    }
}

static __inline__ int DispatchHit(Moby *target, int index, VEC4 *pos, VEC4 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *info;
    float damage;

    type = target->type;
    if (type->hit == 0)
        return -1;
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 0:
    case 1:
        damage = info->value;
        break;
    case 2:
        damage = info->value * 0.5f;
        break;
    default:
        damage = info->value;
        break;
    }
    return type->hit(damage, target, info->type, info->strength, pos, dir, source);
}

/* Shocks every moby that can be hit within a radius of the shot. */
#define SHOCK_AROUND(self, radius, ignoreFlags) \
    ({ \
        Moby *found_[3]; \
        unsigned int count_; \
        unsigned int i_; \
        count_ = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory( \
            found_, 3, &(self)->pos, radius, 0x169, 0x101, ignoreFlags, 1); \
        for (i_ = 0; i_ < count_; i_++) { \
            if (found_[i_]->type->hit != 0) { \
                SRS_ShockMoby__FP4MobyT0Sc(self, found_[i_], -1); \
            } \
        } \
    })

/* Shocks the moby the shot ran into, or damages it for gadget experience when no bolt takes. */
#define SHOCK_HIT_MOBY(self, state, player, hit) \
    ({ \
        VEC4 pos_; \
        VEC4 dir_; \
        Moby *target_; \
        pos_.x = (hit).pos.x; \
        pos_.y = (hit).pos.y; \
        pos_.z = (hit).pos.z; \
        pos_.w = 1.0f; \
        target_ = (hit).moby; \
        Set4(&dir_, &(state)->velocity, 0.0f); \
        if (target_->type->hit != 0 && !SRS_ShockMoby__FP4MobyT0Sc(self, target_, -1)) { \
            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 5, target_, \
                DispatchHit(target_, (state)->level + 0x21, &pos_, &dir_, self)); \
        } \
    })

#define PUT_VERTEX(vert, tu, tv, argb, point) \
    do { \
        TrailVertex *vert_ = (vert); \
        vert_->u = (tu); \
        vert_->v = (tv); \
        vert_->color = (argb); \
        vert_->pos.x = (point).x; \
        vert_->pos.y = (point).y; \
        vert_->pos.z = (point).z; \
    } while (0)

static __inline__ void EmitSmoke(int material, const SweptSphereEmitter *emitter, float *time, float step, float rate, float minimum)
{
    float old = *time;
    float now = old + step;
    float count = floorf(now);

    if (count > minimum) {
        FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff(material, emitter, (int)count, (1.0f - old) * rate, rate);
        *time = now - count;
    } else {
        *time = now;
    }
}

static __inline__ void UpdateBolts(ShockRocketShotState *state, VEC4 *pos)
{
    unsigned int i;

    for (i = 0; i < 3; i++) {
        ShockBoltData_Update__FUiP4VEC3(state->bolts[i], pos);
    }
}

void ShockRocketShot_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    ShockRocketShotState *state = self->state;

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        if (self->mode == 0) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L03_003DABD0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            electricXplo_Spawn__FP4MobyP4VEC4ff(self, &self->pos, state->blastRadius, state->unk_48);
        }
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    if (self->mode == 0) {
        ShotHit hit;

        ShockRocketShot_TrackTarget__FP4Mobyf(self, dt);
        if (func_L03_122878(state->speed, self, &hit, &state->velocity, player->moby)) {
            if (hit.kind == 2) {
                SHOCK_HIT_MOBY(self, state, player, hit);
            }
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L03_003DABD0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            electricXplo_Spawn__FP4MobyP4VEC4ff(self, &self->pos, state->blastRadius, state->unk_48);
            if (GADGET_GetData__FUi(5)->level >= 2) {
                MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x924159D1, 0x924159D1, self, 0);
            }
            SHOCK_AROUND(self, state->blastRadius, 0xAE3E);
            self->mode = 1;
            self->timer = 0.5f * 25.0f;
            self->flags |= 0x20;
        }
        if (D_L03_002D8438[state->level] != 0.0f) {
            SHOCK_AROUND(self, D_L03_002D8438[state->level], 2);
        }

        if (DRAW_GetVertexBufferSpace__Fv() < 0x120) {
            return;
        }
        {
            TrailVertex *vert;
            VEC4 *cam;
            float u;
            float u0;
            float u1;
            unsigned int headColor;
            unsigned int tailColor;
            VEC3 side;
            VEC3 width;
            VEC3 headLeft;
            VEC3 headRight;
            VEC3 tailLeft;
            VEC3 tailRight;
            VEC3 tail;

            vert = DRAW_GetVertexBuffer__Fv();
            if (CamMatrix() != 0) {
                cam = CamMatrix();
            } else {
                cam = g_identityMatrix;
            }
            u = state->trailOffset;

            Cross3(&side, (VEC3 *)&cam[2], (VEC3 *)&self->at);
            if (LengthSq3(&side) < 9.5367431640625e-07f) {
                Copy3(&side, (VEC3 *)&self->up);
            }
            SetLength3(&width, &side, 0.7f);
            Add3(&headLeft, (VEC3 *)&self->pos, &width);
            Sub3(&headRight, (VEC3 *)&self->pos, &width);
            SetLength3(&tail, (VEC3 *)&self->at, -3.0f);
            Add3(&tail, &tail, (VEC3 *)&self->pos);
            Add3(&tailLeft, &tail, &width);
            Sub3(&tailRight, &tail, &width);
            u0 = u + 0.0f;
            u1 = u + 1.0f;
            headColor = 0xFFFF8080;
            tailColor = 0x00FF8080;
            PUT_VERTEX(&vert[0], u0, 0.0f, headColor, headLeft);
            PUT_VERTEX(&vert[1], u0, 0.0f, headColor, headLeft);
            PUT_VERTEX(&vert[2], u0, 1.0f, headColor, headRight);
            PUT_VERTEX(&vert[3], u1, 0.0f, tailColor, tailLeft);
            PUT_VERTEX(&vert[4], u1, 1.0f, tailColor, tailRight);
            PUT_VERTEX(&vert[5], u1, 1.0f, tailColor, tailRight);
            state->trailOffset += -0.2f;
            if (state->trailOffset < 0.0f) {
                state->trailOffset += 1.0f;
            } else if (state->trailOffset > 1.0f) {
                state->trailOffset -= 1.0f;
            }
            DRAW_PushMesh__FiUii(6, g_shockRocketShot_trail_mat, 0);
            vert += 6;

            SetLengthSafe3(&width, &side, 0.2f);
            Add3(&headLeft, (VEC3 *)&self->pos, &width);
            Sub3(&headRight, (VEC3 *)&self->pos, &width);
            SetLengthSafe3(&tail, (VEC3 *)&self->at, -2.5f);
            Add3(&tail, &tail, (VEC3 *)&self->pos);
            Add3(&tailLeft, &tail, &width);
            Sub3(&tailRight, &tail, &width);
            headColor = 0xFFFFFFFF;
            tailColor = 0x00FFFFFF;
            PUT_VERTEX(&vert[0], u0, 0.0f, headColor, headLeft);
            PUT_VERTEX(&vert[1], u0, 0.0f, headColor, headLeft);
            PUT_VERTEX(&vert[2], u0, 1.0f, headColor, headRight);
            PUT_VERTEX(&vert[3], u1, 0.0f, tailColor, tailLeft);
            PUT_VERTEX(&vert[4], u1, 1.0f, tailColor, tailRight);
            PUT_VERTEX(&vert[5], u1, 1.0f, tailColor, tailRight);
            DRAW_PushMesh__FiUii(6, g_shockRocketShot_trail_mat2, 0);

            if (GADGET_GetData__FUi(5)->level >= 2) {
                SweptSphereEmitter emitter;

                emitter.unk_18 = 0.0f;
                emitter.radius = 0.05f;
                emitter.unk_20 = D_L03_002D84B8;
                emitter.unk_24 = D_L03_002D8498;
                AddScaled3(&emitter.start, (VEC3 *)&self->pos, (VEC3 *)&self->at, -0.15f);
                AddScaled3(&emitter.end, &emitter.start, (VEC3 *)&self->at, -state->speed);
                EmitSmoke(D_L03_00296650, &emitter, &state->smokeTime, 0.1f, 10.0f, 0.0f);
            }
        }
    }

    UpdateBolts(state, &self->pos);
    if (state->target != 0 && (state->target->flags & 6)) {
        state->target = 0;
    }
    LIGHT_DynamicPointLight__FPC4VEC3Uif(&self->pos, 0xFFFFC080, 10.0f);
}
