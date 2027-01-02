/* Level08Turret_Update__FP4Mobyf -- 5380 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the ceiling turret: updates its alert level, lowers and raises it,
 * turns it toward the player or the last alerted point, and fires its shots.
 *
 * The retail code itself performs these redundant operations: it moves the aim
 * point along the up axis by a factor of zero, stores the normalized forward x
 * before replacing it with the target direction's, and clears the w of the shot
 * matrix's right axis twice.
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
    VEC4 right;
    VEC4 up;
    VEC4 fwd;
    VEC4 pos;
} MATRIX4;

typedef struct SoundHandle {
    void *object;
    unsigned int id;
} SoundHandle;

typedef struct Alert_Data {
    char pad_00[0x8];
    float lastX;                /* 0x08 */
    float lastZ;                /* 0x0C */
    int level;                  /* 0x10 */
} Alert_Data;

typedef struct TurretVars {
    char pad_00[0x20];
    Alert_Data alert;           /* 0x20 */
    float yawSpeed;             /* 0x34 */
    float yaw;                  /* 0x38 */
    float pitch;                /* 0x3C */
    unsigned char side;         /* 0x40 */
    float cooldown;             /* 0x44 */
    unsigned char disabled;     /* 0x48 */
    int alertConfig[11];        /* 0x4C */
    unsigned int sound;         /* 0x78 */
    unsigned char hasTarget;    /* 0x7C */
    VEC3 target;                /* 0x80 */
    VEC3 offset;                /* 0x8C */
} TurretVars;

struct Moby;

typedef struct TurretParams {
    float range;                /* 0x00 */
    struct Moby *controller;    /* 0x04 */
    struct Moby *link;          /* 0x08 */
    unsigned char alwaysOn;     /* 0x0C */
} TurretParams;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 fwd;                   /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    unsigned char state;        /* 0x46 */
    char pad_47[0xD];
    TurretParams *params;       /* 0x54 */
    TurretVars *vars;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0xA78];
    void *activeState;          /* 0xAB8 */
    char pad_ABC[0x1FC];
    char hiddenState[4];        /* 0xCB8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_LeftVector;
extern const VEC3 G_UpVector;
extern unsigned int G_invalidSoundHandle;
extern const VEC4 D_L22_002BB1F0;
extern const VEC4 D_L22_002BB200;
extern const VEC4 D_L22_002BB210;
extern const SoundHandle D_L22_003C2020;
extern const SoundHandle D_L22_003C2038;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float fabsf(float x);
extern void Level08Turret_BurnWithinSphere__FPC4VEC3P4MobyUiUiUi(const VEC3 *center, Moby *moby, unsigned int a, unsigned int b, unsigned int c);
extern void Level08Turret_UpdateExplosionFlame__FP4Moby(Moby *moby);
extern Moby *ENEMYTARGET_GetTargetMoby__FUi(unsigned int index);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int a, int b);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(MATRIX4 *out, float x, float y, float z, float angle);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(void *m, float x, float y, float z, float angle);
extern void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(void *m, float angle);
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *controller, Moby *moby, const void *config, Alert_Data *data, const MATRIX4 *eye, unsigned int flags);
extern int Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(Moby *controller, Moby *moby, const MATRIX4 *eye, const VEC3 *target, const void *config, int alerted, unsigned int flags);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *controller, Moby *moby, Alert_Data *data, int level, const VEC3 *pos);
extern int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *controller, VEC3 *out);
extern int Alert_IsPlayerEngaged__Fv(void);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void PlayerTurretShot_Spawn__FP4MobyP7MATRIX4fff(Moby *moby, MATRIX4 *m, float a, float b, float c);

#define V3(v) ((VEC3 *)&(v))

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int IsNearZero(float x)
{
    return fabsf(x) <= 0.00001f;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* out = a - b * scale */
static __inline__ void SubScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x - b->x * scale;
    out->y = a->y - b->y * scale;
    out->z = a->z - b->z * scale;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

/* Leaves a vector that is too short unchanged. */
static __inline__ void NormalizeSafe(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (lengthSquared < 1.0f / 1048576.0f)
        return;
    inv = 1.0f / sqrtf(lengthSquared);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 1.0f / 1048576.0f) {
        Copy3(out, fallback);
    } else {
        float inv = 1.0f / sqrtf(lengthSquared);

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 1.0f / 1048576.0f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ int IsEngaged(int level)
{
    return level == 3;
}

static __inline__ int IsAbove(int level, int other)
{
    return level > other;
}

static __inline__ int HasLostPlayer(Moby *moby, TurretParams *params, TurretVars *vars)
{
    return IsAbove(vars->alert.level, 1) &&
           DistanceSquaredXZ(V3(g_pActivePlayer->pos), V3(moby->pos)) > Square(params->range);
}

/* Gives the axis and the angle of the turn from one direction to another. */
static __inline__ float AngleBetween(VEC3 *axis, const VEC3 *from, const VEC3 *to)
{
    Cross(axis, from, to);
    return atan2f(Length(axis), Dot(from, to));
}

/* Builds the matrix of an object at a position that looks along a direction. */
static __inline__ void LookAlong(MATRIX4 *m, const VEC3 *pos, const VEC3 *dir, const VEC3 *up)
{
    Copy3(V3(m->fwd), dir);
    Cross(V3(m->right), up, V3(m->fwd));
    m->right.w = 0.0f;
    NormalizeSafe(V3(m->right));
    Cross(V3(m->up), V3(m->fwd), V3(m->right));
    Copy3(V3(m->pos), pos);
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->fwd.w = 0.0f;
    m->pos.w = 1.0f;
}

void Level08Turret_Update__FP4Mobyf(Moby *moby, float dt)
{
    TurretVars *vars = moby->vars;
    TurretParams *params = moby->params;
    VEC4 heroPos;
    MATRIX4 eye;
    VEC3 vec;                   /* the point aimed at, or the axis the turret tilts about */
    PLAYER *player;
    int noticed;
    unsigned char seen;
    unsigned char lost;
    unsigned char expired;

    if (moby->state == 6) {
        Level08Turret_BurnWithinSphere__FPC4VEC3P4MobyUiUiUi(V3(moby->pos), moby, 0x29, 1, 0xAE3E);
        Level08Turret_UpdateExplosionFlame__FP4Moby(moby);
        return;
    }
    if (moby->state == 0 && vars->disabled)
        return;
    if (params->link != 0 && !vars->disabled && params->link->mode == 2) {
        if (moby->state != 0)
            moby->state = 4;
        vars->disabled = 1;
        return;
    }

    MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(ENEMYTARGET_GetTargetMoby__FUi(0), &heroPos, 0, 1);
    eye.fwd.x = moby->fwd.x;
    eye.fwd.y = moby->fwd.y;
    eye.fwd.z = moby->fwd.z;
    eye.fwd.w = moby->fwd.w;
    eye.right.x = moby->right.x;
    eye.right.y = moby->right.y;
    eye.right.z = moby->right.z;
    eye.right.w = moby->right.w;
    eye.up.x = moby->up.x;
    eye.up.y = moby->up.y;
    eye.up.z = moby->up.z;
    eye.up.w = moby->up.w;
    eye.pos.x = moby->pos.x;
    eye.pos.y = moby->pos.y;
    eye.pos.z = moby->pos.z;
    eye.pos.w = moby->pos.w;
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&eye.pos, moby, &D_L22_002BB1F0);
    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(params->controller, moby, vars->alertConfig, &vars->alert, &eye, 2);

    player = g_pActivePlayer;
    noticed = !IsEngaged(vars->alert.level) &&
              ((params->alwaysOn &&
                DistanceSquaredXZ(V3(moby->pos), V3(heroPos)) <= Square(params->range) &&
                !CLANK_IsDisguised__FP6PLAYER(player) &&
                player->activeState != player->hiddenState) ||
               Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
                   params->controller, moby, &eye, V3(heroPos), vars->alertConfig, vars->alert.level != 0, 2));
    seen = noticed;
    if (seen) {
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->controller, moby, &vars->alert, 3, 0);
    } else {
        lost = HasLostPlayer(moby, params, vars);
        if (lost)
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->controller, moby, &vars->alert, 1, 0);
    }

    if (!params->alwaysOn && vars->alert.level == 1) {
        expired = IsNearZero(moby->timer);
        if (expired || Alert_IsPlayerEngaged__Fv()) {
            moby->timer = 10.0f;
        } else {
            moby->timer -= dt;
            if (moby->timer <= 0.0f) {
                Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->controller, moby, &vars->alert, 0, 0);
                moby->timer = 0.0f;
            }
        }
    }

    switch (vars->alert.level) {
    case 0:
        if (!params->alwaysOn) {
            if (moby->state != 0 && moby->state != 4)
                moby->state = 4;
        } else if (moby->state == 0) {
            moby->state = 1;
        }
        break;
    case 1:
    case 2:
        if (moby->state == 0) {
            moby->state = 1;
        } else if (moby->state == 3) {
            vars->hasTarget = 0;
            moby->state = 2;
        }
        break;
    case 3:
        if (moby->state == 0)
            moby->state = 1;
        break;
    }

    if (moby->state != 0 && !SOUND_IsHandleValid__FUi(vars->sound))
        vars->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L22_003C2038, 1.0f, 1.0f, 1, 1.0f, 0, 0);

    switch (moby->state) {
    case 1: {
        float step = dt * -1.3962635f;

        if (vars->pitch + step <= 0.0f)
            step = -vars->pitch;
        vars->pitch += step;
        NormalizeOr(&vec, V3(moby->right), &G_LeftVector);
        VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(moby, vec.x, vec.y, vec.z, step);
        if (vars->pitch <= 0.0f) {
            vars->yawSpeed = 0.0f;
            vars->hasTarget = 0;
            moby->state = 2;
        }
        break;
    }
    case 2:
    case 3: {
        VEC3 dir;
        VEC3 fwd;
        VEC3 axis;
        VEC4 delta;
        VEC3 pivot;
        VEC4 shotDir;
        MATRIX4 shot;
        float dot;
        float turn;
        float angle;
        float step;
        float facing;
        unsigned char aligned;

        if (vars->alert.level == 3) {
            Copy3(&vec, ENEMYTARGET_GetTargetPos__FUi(0));
        } else if (!vars->hasTarget) {
            if (Alert_CheckAlerted__FP4MobyP4VEC3(params->controller, &vec)) {
                Sub(&vars->offset, &vec, V3(moby->pos));
            } else if (vars->alert.level == 2) {
                vec.x = vars->alert.lastX;
                vec.z = vars->alert.lastZ;
                vec.y = moby->pos.y;
                Sub(&vars->offset, &vec, V3(moby->pos));
            } else {
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&fwd, moby, V3(D_L22_002BB1F0));
                CopyXZ(&vars->offset, V3(moby->fwd));
                SetLengthXZ(&vars->offset, params->range);
                vars->offset.y = 0.0f;
                Add(&vec, &vars->offset, &fwd);
            }
            Copy3(&vars->target, &vec);
            vars->hasTarget = 1;
        } else {
            Copy3(&vec, &vars->target);
        }

        SubScaled(&vec, &vec, V3(moby->up), 0.0f);
        Sub(&dir, &vec, V3(moby->pos));
        Normalize(&dir, &dir);
        dot = Dot(&dir, V3(moby->right));
        if (dot >= 0.0f)
            vars->yawSpeed += dt * 0.2617994f;
        else
            vars->yawSpeed -= dt * 0.2617994f;
        {
            float low = -0.34906587f;
            float high = 0.34906587f;

            vars->yawSpeed = *Clamp(&vars->yawSpeed, &low, &high);
        }
        turn = vars->yawSpeed * dt;
        vars->yaw += turn;
        VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(moby, turn);

        if (vars->hasTarget) {
            Copy3(&fwd, V3(moby->fwd));
            Sub(V3(delta), &vec, V3(moby->pos));
            NormalizeSafe(&fwd);
            NormalizeSafe(V3(delta));
            if (Dot(&fwd, V3(delta)) >= 0.9659258f) {
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pivot, moby, V3(D_L22_002BB1F0));
                if (dot >= 0.0f)
                    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&vars->target, &vars->offset, -1.0471976f);
                else
                    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&vars->target, &vars->offset, 1.0471976f);
                Add(&vars->target, &vars->target, &pivot);
            }
        }

        Normalize(&fwd, V3(moby->fwd));
        fwd.x = dir.x;
        fwd.z = dir.z;
        NormalizeOr(&fwd, &fwd, &dir);
        angle = AngleBetween(&axis, &fwd, &dir);
        aligned = IsNearZero(angle);
        if (aligned) {
            angle = 0.0f;
        } else {
            float low;

            dot = Dot(&dir, V3(moby->up));
            step = dt * (dot >= 0.0f ? -0.08726647f : 0.08726647f);
            low = -angle;
            step = *Clamp(&step, &low, &angle);
            if (dot < 0.0f && vars->pitch + step > 0.34906587f)
                step = 0.34906587f - vars->pitch;
            vars->pitch += step;
            NormalizeOr(&axis, V3(moby->right), &G_LeftVector);
            VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(moby, axis.x, axis.y, axis.z, step);
        }

        Normalize(&axis, V3(moby->fwd));
        facing = Dot(&dir, &axis);
        if (moby->state == 3) {
            vars->cooldown -= dt;
            if (vars->cooldown <= 0.0f) {
                Copy4(&shotDir, &moby->fwd);
                if (vars->side) {
                    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&delta, moby, &D_L22_002BB200);
                    VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&shot, moby->up.x, moby->up.y, moby->up.z, -0.005235988f);
                    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&shotDir, &shot, &shotDir);
                } else {
                    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&delta, moby, &D_L22_002BB210);
                    VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&shot, moby->up.x, moby->up.y, moby->up.z, 0.005235988f);
                    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&shotDir, &shot, &shotDir);
                }
                Normalize(V3(shotDir), V3(shotDir));
                LookAlong(&shot, V3(delta), V3(shotDir), &G_UpVector);
                PlayerTurretShot_Spawn__FP4MobyP7MATRIX4fff(moby, &shot, (float)(int)(params->range * 25.0f), 20.0f, 0.5f);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L22_003C2020, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                vars->side ^= 1;
                vars->cooldown = 0.15f;
            }
        } else if (vars->alert.level == 3 && facing >= 0.8660254f) {
            moby->state = 3;
        }
        break;
    }
    case 4: {
        float step = dt * 1.3962635f;

        if (vars->pitch + step >= 0.34906587f)
            step = 0.34906587f - vars->pitch;
        vars->pitch += step;
        NormalizeOr(&vec, V3(moby->right), &G_LeftVector);
        VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(moby, vec.x, vec.y, vec.z, step);
        if (vars->pitch >= 0.34906587f) {
            vars->yawSpeed = 0.0f;
            moby->state = 0;
            if (SOUND_IsHandleValid__FUi(vars->sound)) {
                MOBY_StopSound__FUi(vars->sound);
                vars->sound = G_invalidSoundHandle;
            }
        }
        break;
    }
    }
}
