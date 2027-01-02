/* Arena2CartKnives_Update__FP4Mobyf -- 2928 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one thrown knife: it spins along its parabola trailing a ribbon until
 * it hits something, sticks there for a while, fades out and is destroyed.
 * A knife that damages its target explodes and is destroyed at once.
 *
 * As in the retail code, a flying knife's old position is saved and never
 * read, and the height lowered after the fall test is overwritten by the next
 * parabola point.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PLAYER_SetDirection__FPC4VEC3P6PLAYER.c.
 */

typedef struct SoundHandle SoundHandle;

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

typedef struct KnifeState {
    float scale;                /* 0x00 */
    float spin;                 /* 0x04 */
    unsigned char alpha;        /* 0x08 */
    char pad_09[3];
    char parabola[0x34];        /* 0x0C */
    VEC3 velocity;              /* 0x40 */
    char pad_4C[0xC];
    char ribbon[4];             /* 0x58 */
} KnifeState;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 fwd;               /* 0x20 */
    VEC4 pos;               /* 0x30 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    KnifeState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    unsigned int color;         /* 0x68 */
    char pad_6C[4];
    float time;                 /* 0x70 */
} Moby;

enum {
    KNIFE_FLYING = 1,
    KNIFE_STUCK = 2,
    KNIFE_FADING = 3,
    KNIFE_FREE = 4
};

extern const VEC3 G_UpVector;
extern const SoundHandle D_L09_003D3770;

extern float sqrtf(float x);
extern VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(void *config, float t);
extern int GU_Fall__FP6SphereP4VEC3fii(VEC4 *sphere, VEC3 *vel, float dy, int a2, int a3);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(void *m, float x, float y, float z, float angle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void Arena2CartKnives_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(void *group, const VEC3 *a, const VEC3 *b);
extern int Arena2CartKnives_Damage__FP4Moby(Moby *self);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Copy3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Loads a basis axis from a vector and clears its fourth component. */
static __inline__ void SetAxis(VEC4 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0.0f;
}

static __inline__ void Scale3(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void AddScaled3(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Cross3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Norm3Safe(VEC3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Norm3SafeAxis(VEC3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ void ScaleBasis(Moby *m, float s)
{
    Scale3((VEC3 *)&m->right, (VEC3 *)&m->right, s);
    Scale3((VEC3 *)&m->up, (VEC3 *)&m->up, s);
    Scale3((VEC3 *)&m->fwd, (VEC3 *)&m->fwd, s);
}

/* Rebuilds an orthogonal basis around the forward axis. */
static __inline__ void Orthonormalize(Moby *m)
{
    Norm3Safe((VEC3 *)&m->fwd);
    Cross3((VEC3 *)&m->right, (VEC3 *)&m->up, (VEC3 *)&m->fwd);
    m->right.w = 0.0f;
    Norm3Safe((VEC3 *)&m->right);
    Cross3((VEC3 *)&m->up, (VEC3 *)&m->fwd, (VEC3 *)&m->right);
    m->up.w = 0.0f;
}

/* Builds an orthogonal basis from a direction and the world up vector. */
static __inline__ void SetDirection(Moby *m, const VEC3 *dir)
{
    SetAxis(&m->fwd, dir);
    Norm3SafeAxis((VEC3 *)&m->fwd);
    Cross3((VEC3 *)&m->right, &G_UpVector, (VEC3 *)&m->fwd);
    m->right.w = 0.0f;
    Norm3Safe((VEC3 *)&m->right);
    Cross3((VEC3 *)&m->up, (VEC3 *)&m->fwd, (VEC3 *)&m->right);
    m->up.w = 0.0f;
}

/* Moves a thrown knife along its parabola until it hits something. */
static __inline__ void UpdateFlying(Moby *self, KnifeState *state, float dt)
{
    VEC3 oldPos;
    VEC4 sphere;
    VEC3 step;
    float radius;
    int hit;

    self->time += dt;
    Copy3(&oldPos, (VEC3 *)&self->pos);
    radius = state->scale * 0.75f;
    Copy3((VEC3 *)&sphere, MU_Parabola__FP17MU_ParabolaConfigf(state->parabola, self->time));
    sphere.w = radius;
    sphere.y += radius;
    step.x = state->velocity.x * (1.0f / 25.0f);
    step.y = state->velocity.y * (1.0f / 25.0f);
    step.z = state->velocity.z * (1.0f / 25.0f);
    hit = GU_Fall__FP6SphereP4VEC3fii(&sphere, &step, 24.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 0x38, 0);
    sphere.y -= radius;
    Copy3((VEC3 *)&sphere, MU_Parabola__FP17MU_ParabolaConfigf(state->parabola, self->time));
    if (hit) {
        Copy3((VEC3 *)&self->pos, (VEC3 *)&sphere);
        AddScaled3((VEC3 *)&self->pos, (VEC3 *)&self->pos, &state->velocity, 0.1f);
        SetDirection(self, &state->velocity);
        ScaleBasis(self, state->scale);
        self->time = 0.0f;
        self->mode = KNIFE_STUCK;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D3770, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    } else {
        VEC3 tip;

        VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(self, self->right.x, self->right.y, self->right.z, state->spin);
        Orthonormalize(self);
        ScaleBasis(self, state->scale);
        Copy3((VEC3 *)&self->pos, (VEC3 *)&sphere);
        AddScaled3(&tip, (VEC3 *)&self->pos, (VEC3 *)&self->fwd, 0.15f);
        Arena2CartKnives_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(state->ribbon, &tip, (VEC3 *)&self->fwd);
    }
    if (Arena2CartKnives_Damage__FP4Moby(self)) {
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0xE, (VEC3 *)&self->pos);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D3770, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}

void Arena2CartKnives_Update__FP4Mobyf(Moby *self, float dt)
{
    KnifeState *state = self->state;

    switch (self->mode) {
    case KNIFE_FLYING:
        UpdateFlying(self, state, dt);
        break;
    case KNIFE_STUCK:
        self->time += dt;
        if (self->time > 1.5f) {
            self->time = 0.0f;
            self->flags |= 0x40;
            state->alpha = 0xFF;
            self->color = 0xFFFFFFFF;
            self->mode = KNIFE_FADING;
        }
        break;
    case KNIFE_FADING:
        if (state->alpha != 0) {
            state->alpha -= 0x14;
            self->color = (state->alpha << 24) | 0xFFFFFF;
        } else {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    case KNIFE_FREE:
        self->time += dt;
        if (self->time < 1.5f) {
            VEC3 tip;

            VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(self, self->right.x, self->right.y, self->right.z, state->spin);
            Orthonormalize(self);
            ScaleBasis(self, state->scale);
            Copy3((VEC3 *)&self->pos, MU_Parabola__FP17MU_ParabolaConfigf(state->parabola, self->time));
            AddScaled3(&tip, (VEC3 *)&self->pos, (VEC3 *)&self->fwd, 0.15f);
            Arena2CartKnives_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(state->ribbon, &tip, (VEC3 *)&self->fwd);
        } else {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
