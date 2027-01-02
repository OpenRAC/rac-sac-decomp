/* Mine_UpdateLaunch__FP4Moby -- 1100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a launched mine along its velocity: bounces it off walls, blows it up on a
 * target, and settles it on the ground, where it waits or starts a chase.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct {
    Moby *launcher;             /* 0x000 */
    Moby *target;               /* 0x004 */
    VEC3 velocity;              /* 0x008 */
    char pad_14[0x3C - 0x14];
    float unk_3C;               /* 0x03C */
    unsigned int level;         /* 0x040 */
    float launchFrame;          /* 0x044 */
    unsigned char hasMod22;     /* 0x048 */
    unsigned char hasMod23;     /* 0x049 */
    char pad_4A[0x1D0 - 0x4A];
    unsigned int sound;         /* 0x1D0 */
} MineState;

typedef struct {
    char pad_00[0x4B];
    unsigned char category;     /* 0x4B */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[4];
    MobyType *type;             /* 0x40 */
    char pad_44;
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    MineState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
};

typedef struct {
    VEC3 normal;                /* 0x00 */
    char pad_0C[4];
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct {
    Moby *moby;                 /* 0x00 */
    float distSq;               /* 0x04 */
} MobyCollResult;

extern const float D_L03_002D76B8[];
extern const float D_L03_002D76D8[];
extern const float D_L03_00302A44;
extern const float D_L03_002D1C18;
extern SOUND_ASSET_HANDLE D_L03_003DA698;

extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void DEBUGDRAW_DrawArrow__FPC4VEC3T0fUi(const VEC3 *origin, const VEC3 *dir, float length, unsigned int color);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern unsigned char MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, float bottom, int flags, int arg6);
extern int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(MobyCollResult *results, int max, const VEC3 *center, float radius, int include, int exclude, int form, int category);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int flag);
extern void Mine_Detonate__FP4Mobyf(Moby *self, float radius);
extern void Mine_UpdateMeshGroup__FP4MobyUi(Moby *self, unsigned int mode);
extern void Mine_Rotate__FP4MobyPC4VEC3(Moby *self, const VEC3 *up);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(Dot(v, v));
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

/* Turns a velocity away from the surface it hit. */
static __inline__ void Deflect(VEC3 *velocity, const VEC3 *normal)
{
    float speed = Dot(velocity, normal);

    if (speed <= 0.0f)
        speed = -speed;
    AddScaled(velocity, normal, speed);
}

/* Looks for the world below a point and gives the distance to it. */
static __inline__ unsigned char FindGround(float *distance, CollSurfaceInfo *info, const VEC3 *pos)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(distance, info, pos, pos->y - D_L03_00302A44, 0x28, 0);
}

void Mine_UpdateLaunch__FP4Moby(Moby *self)
{
    MineState *state;
    VEC3 dir;
    CollSurfaceInfo info;
    VEC3 origin;
    MobyCollResult results[10];
    float distance;
    float speed;
    int landed;

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    state = self->state;
    speed = Length(&state->velocity);
    Scale(&dir, &state->velocity, 1.0f / speed);
    speed += 0.25f;
    Copy(&origin, &self->pos);
    landed = 0;
    DEBUGDRAW_DrawArrow__FPC4VEC3T0fUi(&origin, &dir, speed, 0xFF00FF00);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &origin, &dir, speed, 0x28, 0, 0, 0)) {
        AddScaled(&self->pos, &dir, distance);
        if (info.type == 2 && info.moby->type->category == 1) {
            Mine_Detonate__FP4Mobyf(self, D_L03_002D76B8[state->level]);
            return;
        }
        Deflect(&state->velocity, &info.normal);
    }
    if (FindGround(&distance, &info, &self->pos) && distance <= 0.75f) {
        landed = 1;
        state->velocity.y = 0.0f;
        Add(&self->pos, &state->velocity);
        self->pos.y += 0.75f - distance;
    }
    if (landed) {
        if (MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(results, 10, &self->pos, D_L03_002D76D8[state->level], 0x69, 1, 2, 1) > 0) {
            state->target = results[0].moby;
            self->timer = 125.0f;
            self->mode = 3;
            state->unk_3C = 6.0f * (1.0f / 50.0f);
            MOBY_StopSound__FUi(state->sound);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA698, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            Mine_UpdateMeshGroup__FP4MobyUi(self, self->mode);
        } else {
            self->mode = 1;
            self->timer = 1500.0f;
        }
    } else {
        Add(&self->pos, &state->velocity);
        Mine_Rotate__FP4MobyPC4VEC3(self, &state->velocity);
        state->velocity.y -= D_L03_002D1C18;
    }
}
