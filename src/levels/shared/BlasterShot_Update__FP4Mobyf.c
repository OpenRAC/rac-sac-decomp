/* BlasterShot_Update__FP4Mobyf -- 2088 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies a blaster shot forward for one frame. A hit damages the target,
 * may send a ricochet toward another enemy and ends the shot; the flash,
 * the trail and the streaks are drawn every frame.
 *
 * The retail code also works out a step along the flight and copies the previous
 * position without ever reading either, and it tests twice whether the camera has
 * been updated; all of this is kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct Moby;

typedef int (*DamageFunc)(struct Moby *self, int kind, int flags, const VEC3 *point, const VEC3 *dir,
                          struct Moby *source, float damage);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc damage;                      /* 0x20 */
} MobyType;

typedef struct PLAYER {
    char pad_000[0x260];
    struct Moby *moby;                      /* 0x260 */
    char pad_264[0x124];
    float rangeScale;                       /* 0x388 */
} PLAYER;

typedef struct BlasterShotState {
    struct Moby *owner;                     /* 0x00 */
    char pad_04[4];
    PLAYER *player;                         /* 0x08 */
    int damageId;                           /* 0x0C */
    float speed;                            /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    int ricochets;                          /* 0x20 */
    char pad_24[4];
    unsigned char fromPlayer;               /* 0x28 */
    char pad_29[0x83];
    unsigned char hit;                      /* 0xAC */
} BlasterShotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    BlasterShotState *state;                /* 0x58 */
    char pad_5C[0x14];
    float age;                              /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    float unk_0C;
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct DamageInfo {
    int type;                               /* 0x00 */
    float damage;                           /* 0x04 */
    int kind;                               /* 0x08 */
    int flags;                              /* 0x0C */
} DamageInfo;

typedef struct SoundHandle {
    int id;
} SoundHandle;

typedef struct PLAYER_AutoAimConfig {
    char pad_00[0x1C];
} PLAYER_AutoAimConfig;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;
extern const DamageInfo g_weaponstats_damageInfo[];
extern float g_blasterShot_range;
extern const PLAYER_AutoAimConfig D_L03_002D6618;
extern SoundHandle D_L03_003D8898;

extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void LIGHT_DynamicPointLight__FPC4VEC3Uif(const VEC4 *pos, unsigned int color, float radius);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern Moby *PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player, VEC3 *dir, const MATRIX4 *aim, const VEC3 *from, float range, int firstPerson, const PLAYER_AutoAimConfig *config);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int predict, int useBone);
extern Moby *BlasterShot_Spawn__FP4MobyPC4VEC4T1f17WEAPSTAT_DamageIDUsUcf(Moby *owner, const VEC4 *pos, const VEC4 *dir, float speed, int damageId, unsigned short ricochets, unsigned char gun, float scale);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);
extern void BlasterShot_Explosion__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void BlasterShot_DrawBulletFlash__FP4Moby(Moby *self);
extern void BlasterShot_DrawBulletTrail__FP4Moby(Moby *self);
extern void BlasterShot_EmitStreaks__FP4MobyP4VEC4(Moby *self, VEC4 *previous);

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    Set(out, from->x + dir->x * distance, from->y + dir->y * distance, from->z + dir->z * distance);
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Writes the unit vector of v and returns its length; a tiny one is copied. */
static __inline__ float GetUnit(VEC3 *out, const VEC3 *v)
{
    float sum = Dot(v, v);
    float len;

    if (sum < 9.5367431640625e-07f) {
        Copy3(out, v);
        return 0.0f;
    }
    len = sqrtf(sum);
    Scale(out, v, 1.0f / len);
    return len;
}

static __inline__ void Normalize(VEC3 *v)
{
    float sum = Dot(v, v);

    if (!(sum < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(sum);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

/* As Normalize, but a tiny vector becomes the given one. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float sum = Dot(v, v);

    if (sum < 9.5367431640625e-07f)
        Copy3(v, fallback);
    else
        Scale(v, v, 1.0f / sqrtf(sum));
}

/* Fills in the side rows of a matrix that looks along a direction. */
static __inline__ void LookUpLeft(MATRIX4 *m, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&m->row[0], (VEC3 *)&m->row[1], forward);
}

/* Fills in the forward and position rows of a matrix and its last column. */
static __inline__ void SetTail(MATRIX4 *m, const VEC3 *forward, const VEC3 *pos)
{
    Copy3((VEC3 *)&m->row[2], forward);
    Copy3((VEC3 *)&m->row[3], pos);
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ Moby *GetOwner(const BlasterShotState *state)
{
    return state->owner;
}

/* Casts a bullet's ray along a direction; true when it meets anything. */
static __inline__ unsigned char FindBulletHit(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir,
                                              float length)
{
    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
        hit, info, from, dir, length, 0x28, 0, 0, 0, 0);
}

static __inline__ MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ float GetDamage(const DamageInfo *info)
{
    switch (info->type) {
    case 2:
        return info->damage * 0.5f;
    case 0:
    case 1:
    default:
        return info->damage;
    }
}

static __inline__ int DamageMoby(Moby *moby, int damageId, const VEC3 *point, const VEC3 *dir, Moby *source)
{
    const DamageInfo *info;

    if (moby->type->damage == 0)
        return -1;
    info = &g_weaponstats_damageInfo[damageId];
    return moby->type->damage(moby, info->kind, info->flags, point, dir, source, GetDamage(info));
}

void BlasterShot_Update__FP4Mobyf(Moby *self, float dt)
{
    BlasterShotState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    float age = self->age;
    VEC4 previous;
    VEC4 lightPos;
    CollSurfaceInfo info;
    VEC3 dir;
    MATRIX4 *camera;
    float hit;
    float length;

    self->age = age + 1.0f;
    if (self->age >= player->rangeScale * 10.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    Copy4(&previous, &self->pos);
    AddTo((VEC3 *)&self->pos, &state->velocity);
    Copy4(&lightPos, &self->pos);
    if (CameraMatrix()) {
        camera = CameraMatrix();
    } else {
        camera = &g_identityMatrix;
    }
    LIGHT_DynamicPointLight__FPC4VEC3Uif(&lightPos, 0xFF3FCCFF, 10.0f);
    state->hit = 0;
    length = GetUnit(&dir, &state->velocity);
    if (FindBulletHit(&hit, &info, (VEC3 *)&previous, &dir, length)) {
        if (info.moby != player->moby) {
            VEC3 point;

            PointAlong(&point, (VEC3 *)&previous, &dir, hit * 0.85f);
            state->hit = 1;
            if (info.type == 2 && info.moby != GetOwner(state) && info.moby->type->damage != 0) {
                VEC3 travel;
                int result;

                Sub(&travel, (VEC3 *)&self->pos, (VEC3 *)&previous);
                Normalize(&travel);
                result = DamageMoby(info.moby, state->damageId, (VEC3 *)&previous, &travel, self);
                if (state->fromPlayer) {
                    if (state->ricochets != 0) {
                        VEC4 bounce;

                        Copy3((VEC3 *)&bounce, &dir);
                        bounce.w = 0.0f;
                        if (GADGET_IsModInstalled__FUiUi(2, 1)) {
                            MATRIX4 aim;
                            Moby *target;

                            LookUpLeft(&aim, &dir);
                            SetTail(&aim, &dir, (VEC3 *)&self->pos);
                            target = PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
                                player, &dir, &aim, (VEC3 *)&self->pos, g_blasterShot_range, 0, &D_L03_002D6618);
                            if (target != 0) {
                                MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(target, &bounce, 1, 0);
                                Sub((VEC3 *)&bounce, (VEC3 *)&bounce, (VEC3 *)&self->pos);
                                NormalizeOr((VEC3 *)&bounce, &dir);
                            }
                        }
                        BlasterShot_Spawn__FP4MobyPC4VEC4T1f17WEAPSTAT_DamageIDUsUcf(info.moby, &self->pos, &bounce,
                            state->speed, state->damageId, state->ricochets, 0, 1.0f);
                    }
                }
                GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(state->player, 2, info.moby, result);
            }
            BlasterShot_Explosion__FP4MobyPC4VEC3(self, &point);
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003D8898, &point, 1.0f, 1.0f, 1,
                1.0f, 1.0f, 1.0f);
        }
    }

    {
        VEC3 forward;
        VEC3 step;
        VEC4 position;
        unsigned int count;
        float facing;

        Scale(&forward, &state->velocity, 1.0f / sqrtf(Dot(&state->velocity, &state->velocity)));
        facing = Dot(&forward, (VEC3 *)&camera->row[2]);
        if (age < 2.0f && facing < 0.7f)
            count = 12;
        else if (facing < 0.5f)
            count = 2;
        else
            count = 6;
        Scale(&step, &state->velocity, 1.0f / count);
        Copy4(&position, &previous);
    }

    BlasterShot_DrawBulletFlash__FP4Moby(self);
    BlasterShot_DrawBulletTrail__FP4Moby(self);
    BlasterShot_EmitStreaks__FP4MobyP4VEC4(self, &previous);
    if (state->hit)
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
