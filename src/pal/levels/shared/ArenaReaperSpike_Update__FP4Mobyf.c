/* ArenaReaperSpike_Update__FP4Mobyf -- 1428 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a spike: it flies along its parabola drawing two ribbons until it hits something,
 * sinks to the floor when it hit an object, then waits for its delay and explodes.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct RibbonGroup {
    char pad_00[0x1C];
} RibbonGroup;

typedef struct ParabolaConfig {
    char pad_00[0x4C];
} ParabolaConfig;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    int unk_40;
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[2];
    void *object; /* 0x48 */
    char pad_4C[0xC];
    struct ArenaReaperSpikeContent *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
    char pad_68[8];
    float timer; /* 0x70 */
} Moby;

typedef struct ArenaReaperSpikeContent {
    Moby *owner;        /* 0x00 */
    const void *vtable; /* 0x04 */
    float angularSpeed; /* 0x08 */
    float angle;        /* 0x0C */
    ParabolaConfig parabola; /* 0x10 */
    float time;              /* 0x5C */
    float floorY;            /* 0x60 */
    float explodeDelay;      /* 0x64 */
    RibbonGroup ribbonX;     /* 0x68 */
    RibbonGroup ribbonY;     /* 0x84 */
    unsigned int sound;      /* 0xA0 */
} ArenaReaperSpikeContent;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
    int kind;   /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct SpringParams SpringParams;

extern const VEC3 G_UpVector;
extern float D_L03_00302A44;
extern const SpringParams D_L03_002D59B8[];
extern const SoundHandle D_L03_003D7720;

extern float sqrtf(float x);
extern const VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(ParabolaConfig *config, float time);
extern void ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(RibbonGroup *group, const VEC3 *pos, const VEC3 *side);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *hit, CollSurfaceInfo *info, const VEC3 *from, float minY, int a, int b);
extern void ArenaReaperSpike_Explode__FP4Moby(Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int sound);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetXYZ(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *in)
{
    float x = scale * in->x;
    float y = scale * in->y;
    float z = scale * in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void PointAlong(VEC4 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->y = from->y + dir->y * distance;
    out->z = from->z + dir->z * distance;
}

static __inline__ void CopyPoint(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ArenaReaperSpike_Update__FP4Mobyf(Moby *moby, float dt)
{
    ArenaReaperSpikeContent *content = moby->state;
    VEC3 position;

    switch (moby->mode) {
    case 0: {
        VEC3 tail;
        CollSurfaceInfo info;
        VEC3 dir;
        VEC3 step;
        VEC4 point;
        float hit;
        float length;
        const Moby *ignore;

        Copy(&position, &moby->matrix.pos);
        content->time += 5.0f * (1.0f / 50.0f);
        SetXYZ(&moby->matrix.pos, MU_Parabola__FP17MU_ParabolaConfigf(&content->parabola, content->time));
        AddScaled(&tail, &moby->matrix.pos, &moby->matrix.forward, -0.5f);
        ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&content->ribbonX, &tail, (const VEC3 *)&moby->matrix.right);
        ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&content->ribbonY, &tail, (const VEC3 *)&moby->matrix.up);
        Subtract(&step, &moby->matrix.pos, &position);
        length = Length(&step);
        Scale(&dir, 1.0f / length, &step);
        SetXYZ(&moby->matrix.forward, &dir);
        BuildBasis(&moby->matrix, &G_UpVector);
        ignore = content->owner;
        if ((ignore->flags & 0xF) != 1)
            ignore = 0;
        if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit, &info, &position, &dir, length, 0x28, 0, ignore, 0, 0)) {
            PointAlong(&point, &position, &dir, hit);
            point.w = 1.0f;
            CopyPoint(&moby->matrix.pos, &point);
            if (info.kind == 2 && info.moby->object != 0) {
                const VEC3 *start = (const VEC3 *)&point;

                if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&hit, &info, start, start->y - D_L03_00302A44, 0x29, 0)) {
                    content->floorY = point.y - hit;
                    moby->mode = 1;
                } else {
                    ArenaReaperSpike_Explode__FP4Moby(moby);
                    MOBY_StopSound__FUi(content->sound);
                    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
                }
            } else {
                moby->timer = 0.0f;
                moby->mode = 2;
                MOBY_StopSound__FUi(content->sound);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003D7720, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }
        break;
    }
    case 1:
        moby->matrix.pos.y -= 0.1f;
        Set(&position, moby->matrix.pos.x, content->floorY, moby->matrix.pos.z);
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix, &content->angularSpeed, &content->angle, &position, D_L03_002D59B8);
        if (moby->matrix.pos.y <= content->floorY) {
            moby->matrix.pos.y = content->floorY;
            moby->mode = 2;
            MOBY_StopSound__FUi(content->sound);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003D7720, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        break;
    case 2:
        moby->timer += dt;
        if (moby->timer > content->explodeDelay) {
            ArenaReaperSpike_Explode__FP4Moby(moby);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
        break;
    }
}
