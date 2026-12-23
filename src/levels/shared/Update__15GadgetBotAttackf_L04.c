/* Update__15GadgetBotAttackf -- 1244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the bot towards its target and, during the striking part of the
 * animation, damages every moby in front of it once.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MobyType {
    char pad_00[0x20];
    void *damageFunc;       /* 0x20 */
    char pad_24[0x27];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct GadgetBotParams {
    char pad_00[8];
    float turnSpeed;        /* 0x08 */
    float turnAngle;        /* 0x0C */
} GadgetBotParams;

typedef struct Moby {
    VEC3 right;             /* 0x00 */
    float rightW;
    VEC3 up;                /* 0x10 */
    float upW;
    VEC3 forward;           /* 0x20 */
    float forwardW;
    VEC3 pos;               /* 0x30 */
    float posW;
    MobyType *type;         /* 0x40 */
    char pad_44[0x10];
    GadgetBotParams *params; /* 0x54 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;            /* 0x00 */
    int unk_0C;
    Moby *moby;             /* 0x10 */
    int type;               /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo;

typedef struct AttackData {
    Moby *hit[8];           /* 0x00 */
    unsigned int hitCount;  /* 0x20 */
} AttackData;

typedef struct GadgetBotContent {
    char pad_00[0xC];
    AttackData *data;       /* 0x0C */
    Moby *moby;             /* 0x10 */
} GadgetBotContent;

typedef struct GadgetBotAttack {
    void *vtable;           /* 0x00 */
    GadgetBotContent *content; /* 0x04 */
    char pad_08[8];
    Moby *target;           /* 0x10 */
} GadgetBotAttack;

extern Moby *D_L04_00289A14;
extern int D_L04_002CCCC4[];

extern float sqrtf(float x);
extern float fabsf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const void *spring);
extern void GadgetBot_DisableCollision__FP4Moby(Moby *moby);
extern void GadgetBot_EnableCollision__FP4Moby(Moby *moby);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Makes v a unit vector and returns its old length (0 if it is too short). */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

/* Gives v the horizontal length size and returns the one it had. */
static __inline__ float SetFlatLength(VEC3 *v, float size)
{
    float k = v->x * v->x + v->z * v->z;
    float length;

    if (k < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(k);
    k = size / length;
    v->x = k * v->x;
    v->z = k * v->z;
    return length;
}

static __inline__ int WasHit(const AttackData *data, const Moby *moby)
{
    int found = 0;
    unsigned int i;

    for (i = 0; i < data->hitCount; i++) {
        if (data->hit[i] == moby) {
            found = 1;
        }
    }
    return found;
}

static __inline__ float DotFlat(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

void Update__15GadgetBotAttackf(GadgetBotAttack *self, float elapsed)
{
    Moby *moby = self->content->moby;
    AttackData *data = self->content->data;
    GadgetBotParams *params = moby->params;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (self->target != 0 && moby != D_L04_00289A14 && time >= 0.06666667f && time <= 0.6f) {
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &params->turnSpeed, &params->turnAngle, &self->target->pos, D_L04_002CCCC4);
    }
    if (time >= 0.366666675f && time <= 0.466666669f) {
        Moby *found[8] = { 0 };
        unsigned int count;
        unsigned int i;

        GadgetBot_DisableCollision__FP4Moby(moby);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 8, &moby->pos, 1.4f, 0x29, 1, 0xFFFB, 1);
        for (i = 0; i < count; i++) {
            Moby *other = found[i];
            VEC3 delta __attribute__((aligned(16)));
            float distance;
            float minDot;

            if (other == moby) {
                continue;
            }
            Subtract(&delta, &other->pos, &moby->pos);
            if (other->type->damageFunc == 0) {
                continue;
            }
            if (other->type->category == 2 && fabsf(delta.y) > 0.3f) {
                continue;
            }
            distance = SetFlatLength(&delta, 1.0f);
            minDot = distance < 1.5f ? 0.0f : 0.78f;
            if (DotFlat(&delta, &moby->forward) >= minDot && !WasHit(data, other)) {
                CollSurfaceInfo info __attribute__((aligned(16)));
                VEC3 start __attribute__((aligned(16)));
                VEC3 dir __attribute__((aligned(16)));
                float range;
                float length;

                Copy(&start, &moby->pos);
                start.y += 0.55f;
                Subtract(&dir, &other->pos, &moby->pos);
                dir.y += 0.1f;
                length = Normalize(&dir);
                range = length;
                if (!MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&range, &info, &start, &dir, length, 0x829, 0, 0, 0)
                    || (info.type == 2 && info.moby == other)) {
                    data->hit[data->hitCount] = other;
                    data->hitCount++;
                    MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(other, 1.0f, 2, 2, &moby->pos, &moby->forward, moby);
                }
            }
        }
        GadgetBot_EnableCollision__FP4Moby(moby);
    }
}
