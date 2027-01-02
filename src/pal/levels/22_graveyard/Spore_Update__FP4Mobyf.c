/* Spore_Update__FP4Mobyf -- 2088 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Floating spore: drifts towards the player when he is near, slows down
 * otherwise, bounces off the world while it is thrown, and bursts as soon
 * as it touches another object.
 * When a thrown spore stops while it bursts, the retail code tests again that it
 * was thrown, although that is already known; the second test is kept.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct AnimSet {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} AnimSet;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0xC];
    AnimSet *animSet;           /* 0x48 */
    char pad_4C[8];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct SporeParams {
    const void *area;           /* 0x00 */
    unsigned char fixed;        /* 0x04 */
} SporeParams;

typedef struct SporeState {
    char pad_00[0x20];
    VEC3 velocity;              /* 0x20 */
    unsigned char thrown;       /* 0x2C */
    unsigned char attracted;    /* 0x2D */
} SporeState;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    float pad_0C;
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct SoundHandle { int data[2]; } SoundHandle;

extern const SoundHandle D_L22_003C2B28;
extern const SoundHandle D_L22_003C2B30;
extern const VEC3 G_ZeroVector;

extern float sqrtf(float x);
extern int HUDHELP_WasShown__Fi(int id);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *out, VEC3 *p1, VEC3 *p2, VEC3 *p3, float *depth, CollSurfaceInfo *hit, const VEC3 *centre, float radius, int a, int b, int c, unsigned int d, int e);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *m, int check_loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *m, int flag1, int flag2, int flag3);
extern void Spore_Moved__FP4Moby(Moby *m);

#define SHOW_HELP(text, id) \
    do { HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); } while (0)

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3Neg(VEC3 *out, const VEC3 *v) { out->x = -v->x; out->y = -v->y; out->z = -v->z; }
static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->y + b->y; out->z = a->z + b->z; }
static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *a, float s) { out->x = a->x * s; out->y = a->y * s; out->z = a->z * s; }
static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* Makes a vector one unit long and returns its former length. */
static __inline__ float Vec3Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.5367431640625e-7f)
        return 0.0f;
    len = sqrtf(len2);
    inv = 1.0f / len;
    out->x = v->x * inv;
    out->y = v->y * inv;
    out->z = v->z * inv;
    return len;
}

static __inline__ void Vec3SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.5367431640625e-7f)) {
        float len = sqrtf(len2);
        float scale = length / len;

        out->x = v->x * scale;
        out->y = v->y * scale;
        out->z = v->z * scale;
    }
}

typedef struct Bool { unsigned char value; } Bool;

static __inline__ Bool Vec3IsZero(const VEC3 *v)
{
    Bool zero;

    zero.value = __builtin_fabsf(Vec3Dot(v, v)) <= 0.00001f;
    return zero;
}

/* A thrown spore that has stopped may be drawn to the player again. */
static __inline__ void Land(SporeState *state)
{
    if (state->thrown)
        state->thrown = 0;
}

/* Mirrors the velocity at a surface. */
static __inline__ void Bounce(VEC3 *velocity, const VEC3 *normal)
{
    VEC3 along;

    float twice = 2.0f * Vec3Dot(velocity, normal);

    along.x = twice * normal->x;
    along.y = twice * normal->y;
    along.z = twice * normal->z;
    Vec3Sub(velocity, velocity, &along);
}

void Spore_Update__FP4Mobyf(Moby *self, float dt)
{
    SporeParams *params = self->params;
    SporeState *state = self->state;

    if (!HUDHELP_WasShown__Fi(-370) && GU_IsOnScreen__FPC4VEC3(&self->pos))
        SHOW_HELP("ht_fascinating", -370);

    if (MOBY_GetMobyAnim__FPC4Moby(self) == 0) {
        {
            Moby *found[12];
            VEC3 dir;
            VEC3 step;
            float distance;
            int count;
            int i;

            count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 12, &self->pos, 0.8f, 0x29, 1, 0xAE3E, 1);
            for (i = 0; i < count; i++) {
                if (found[i] != self) {
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C2B30, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 37.0f * (1.0f / 25.0f));
                    self->animSet->speed = 1.5f;
                    return;
                }
            }
            if (params->fixed)
                return;

            Vec3Sub(&dir, ENEMYTARGET_GetTargetPos__FUi(0), &self->pos);
            dir.y += 0.5f;
            distance = Vec3Normalize(&dir, &dir);
            if (distance <= 5.0f && !state->thrown) {
                Vec3Scale(&state->velocity, &dir, 2.0f / 25.0f);
                if (!state->attracted) {
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C2B28, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    state->attracted = 1;
                }
            } else if (Vec3IsZero(&state->velocity).value) {
                Vec3Copy(&state->velocity, &G_ZeroVector);
                state->attracted = 0;
                Land(state);
            } else {
                Vec3Neg(&step, &state->velocity);
                Vec3SetLength(&step, &step, 0.4f * (1.0f / 25.0f));
                Vec3Add(&state->velocity, &state->velocity, &step);
            }

            Vec3Add(&step, &self->pos, &state->velocity);
            if (!params->area || TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->area, &step))
                Vec3Copy(&self->pos, &step);
            if (state->thrown) {
                VEC3 p1, p2, p3;
                CollSurfaceInfo hit;
                float depth;

                if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(&self->pos, &p1, &p2, &p3, &depth, &hit, &self->pos, 0.8f, 0x2E, 6, 0, 0, 1)) {
                    float speed = Vec3Normalize(&state->velocity, &state->velocity);

                    Bounce(&state->velocity, &hit.normal);
                    Vec3Scale(&state->velocity, &state->velocity, speed);
                }
            }
            Spore_Moved__FP4Moby(self);
        }
    } else {
        if (state->thrown) {
            if (Vec3IsZero(&state->velocity).value) {
                Vec3Copy(&state->velocity, &G_ZeroVector);
                Land(state);
            } else {
                VEC3 brake;

                Vec3Neg(&brake, &state->velocity);
                Vec3SetLength(&brake, &brake, 0.4f * (1.0f / 25.0f));
                Vec3Add(&state->velocity, &state->velocity, &brake);
            }
            Vec3Add(&self->pos, &self->pos, &state->velocity);
            Spore_Moved__FP4Moby(self);
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            self->flags |= 8;
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
