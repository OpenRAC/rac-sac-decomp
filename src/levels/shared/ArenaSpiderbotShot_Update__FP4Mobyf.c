/* ArenaSpiderbotShot_Update__FP4Mobyf -- 1816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a shot. While it charges it grows and smokes; once fired it flies on
 * until it hits something, its owner is gone or its time is over, and then bursts.
 * The orbiting parts and the core are drawn as cards.
 * As in the retail code, the charging flag is tested again for a shot known to be
 * fired, the owner is tested again after its use, the constant colour channels are still
 * scaled by a factor of zero, and the last components of the smoke matrix's axes are
 * written twice.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct OrbitPart {
    VEC3 axisA; /* 0x00 */
    VEC3 axisB; /* 0x0C */
    float sine; /* 0x18 */
    float cosine; /* 0x1C */
    float stepSine; /* 0x20 */
    float stepCosine; /* 0x24 */
} OrbitPart;

typedef struct ShotState {
    struct Moby *owner; /* 0x00 */
    const void *unk_04; /* 0x04 */
    OrbitPart parts[3]; /* 0x08 */
    float charge; /* 0x80 */
    unsigned char charging; /* 0x84 */
} ShotState;

typedef struct MobyType {
    char pad_00[0x20];
    void *hit; /* 0x20 */
    char pad_24[0xC];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44[0x14];
    ShotState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
    int kind; /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

struct SOUND_ASSET_HANDLE;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_ASBShotBullet_mat;
extern unsigned int g_ASBShotCore_mat;
extern const char D_L03_003D8050[];
extern int rand(void);
extern float sqrtf(float x);
extern void ArenaSpiderbotShot_EmitSmoke__FfPC7MATRIX4(float offset, const MATRIX4 *matrix);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *target, unsigned int source, unsigned int damage, VEC3 *direction, VEC3 *at, Moby *attacker);
extern void ArenaSpiderBot_ModAccuracy__FP4MobyUib(Moby *moby, unsigned int shot, int hit);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *position);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *position, unsigned int material, float width, float height, unsigned int color, int a, float angle, int b);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Builds a matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->y = from->y + dir->y * distance;
    out->z = from->z + dir->z * distance;
}

static __inline__ void Rotate(OrbitPart *part)
{
    float cosine = part->cosine * part->stepCosine - part->sine * part->stepSine;
    float sine = part->sine * part->stepCosine + part->cosine * part->stepSine;

    part->cosine = cosine;
    part->sine = sine;
}

static __inline__ VEC3 *GetForward(Moby *self)
{
    return (VEC3 *)&self->matrix.forward;
}

static __inline__ unsigned int Select(int test, unsigned int a, unsigned int b)
{
    return test ? a : b;
}

/* Gives the moby a link points to. */
static __inline__ Moby *GetLinked(Moby *const *link)
{
    return *link;
}

static __inline__ int IsTimeOver(Moby *self, float deltaTime)
{
    self->timer += deltaTime;
    return self->timer >= 2.0f;
}

static __inline__ int RandomInt(int from, int range)
{
    return from + rand() % range;
}

static __inline__ unsigned int RandomColor(void)
{
    float r = rand();
    unsigned int color;
    float red = r * 1.18743628e-07f + 0.0f;
    float green = r * 0.0f + 0.0f;
    float blue = r * 6.33299351e-08f + 119.0f;
    float alpha = r * 0.0f + 255.0f;

    color = (int)alpha << 24;
    color |= (int)blue << 16;
    color |= (int)green << 8;
    color |= (int)red;
    return color;
}

void ArenaSpiderbotShot_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    ShotState *state = self->state;
    unsigned int color;
    unsigned int i;

    if (state->charging) {
        state->charge += 0.00999999978f;
        if (state->charge > 0.200000003f) {
            state->charge = 0.200000003f;
        }
        {
            MATRIX4 matrix;

            BuildBasis(&matrix, &self->matrix.up, (const VEC3 *)&self->matrix.forward);
            Copy3((VEC3 *)&matrix.pos, (const VEC3 *)&self->matrix.pos);
            SetAffine(&matrix);
            ArenaSpiderbotShot_EmitSmoke__FfPC7MATRIX4(2.0f, &matrix);
        }
    } else {
        int expired = IsTimeOver(self, deltaTime);

        {
            CollSurfaceInfo info;
            float distance = 0.0f;
            Moby *owner = GetLinked(&state->owner);

            if ((owner->flags & 0xF) != 1) {
                owner = 0;
                expired = 1;
            }
            if (expired || MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
                    &distance, &info, (const VEC3 *)&self->matrix.pos, GetForward(self),
                    MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 0.400000006f, 40, 0, owner, 0, 0)) {
                VEC4 hitPos;
                unsigned int damage;
                unsigned int shot;

                PointAlong((VEC3 *)&hitPos, (const VEC3 *)&self->matrix.pos, GetForward(self), distance);
                hitPos.w = 1.0f;
                damage = Select(state->charging, 0x9CDD92B0, 0x9D998694);
                shot = Select(state->charging, 1, 0);
                if (!expired && info.kind == 2 && info.moby->type->hit != 0) {
                    if (ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(info.moby, owner->type->id, damage,
                            GetForward(self), (VEC3 *)&hitPos, self) == 5) {
                        goto draw;
                    }
                    if (owner != 0 && owner->type->id != 0x24446D92) {
                        if (info.moby == g_pActivePlayer->moby) {
                            ArenaSpiderBot_ModAccuracy__FP4MobyUib(owner, shot, 1);
                        } else {
                            ArenaSpiderBot_ModAccuracy__FP4MobyUib(owner, shot, 0);
                        }
                    }
                } else if (owner != 0 && (owner->flags & 1) && owner->type->id != 0x24446D92) {
                    ArenaSpiderBot_ModAccuracy__FP4MobyUib(owner, shot, 0);
                }
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(9, (const VEC3 *)&hitPos);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
                    (const struct SOUND_ASSET_HANDLE *)D_L03_003D8050, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
            AddScaled((VEC3 *)&self->matrix.pos, GetForward(self),
                MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 0.400000006f);
        }
    }

draw:
    for (i = 0; i < 3; i++) {
        VEC3 partPos;
        OrbitPart *part = &state->parts[i];

        Copy3(&partPos, (const VEC3 *)&self->matrix.pos);
        AddScaled(&partPos, &part->axisB, part->cosine * (state->charge + 0.25f));
        AddScaled(&partPos, &part->axisA, part->sine * (state->charge + 0.25f));
        Rotate(part);
        color = RandomColor();
        DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&partPos, g_ASBShotBullet_mat, state->charge + 0.200000003f,
            state->charge + 0.200000003f, color, 0, 0.0f, 0);
    }
    color = RandomInt(0xFF770000, 0x8800FF);
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb((const VEC3 *)&self->matrix.pos, g_ASBShotCore_mat,
        (state->charge + 0.200000003f) * 2.0f, (state->charge + 0.200000003f) * 2.0f, color, 0, 0.0f, 0);
}
