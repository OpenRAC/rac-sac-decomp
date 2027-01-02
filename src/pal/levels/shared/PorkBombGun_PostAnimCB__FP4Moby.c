/* PorkBombGun_PostAnimCB__FP4Moby -- 1100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * After the gun has been animated: aims the throw and draws the reticle, keeps the
 * loaded bomb in the muzzle and fires it when asked to.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PLAYER PLAYER;
typedef struct PLAYER_AutoAimConfig PLAYER_AutoAimConfig;
typedef struct Moby Moby;

typedef struct Reticle {
    char data[0x28];
} Reticle;

typedef struct PorkBombGunState {
    PLAYER *player;                 /* 0x00 */
    Moby *bomb;                     /* 0x04 */
    Moby *target;                   /* 0x08 */
    Reticle reticle;                /* 0x0C */
    float cooldown;                 /* 0x34 */
    int unk_38;                     /* 0x38 */
    unsigned char fire;             /* 0x3C */
} PorkBombGunState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    PorkBombGunState *state;        /* 0x58 */
};

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int damage;            /* 0x5C */
} GadgetData;

extern const PLAYER_AutoAimConfig D_L03_002D7C48;
extern float g_reticle_defaultNormalOffset;

extern float sqrtf(float x);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int flag, int t);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern int MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(
    float *time, VEC3 *pos, CollSurfaceInfo *info, const VEC3 *start, const VEC3 *velocity,
    const VEC3 *acceleration, float from, float to, int mask, int flags);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern Moby *Glove_AutoAim__FP6PLAYERP4VEC3T1PC4VEC3fbPC20PLAYER_AutoAimConfig(
    PLAYER *player, VEC3 *point, VEC3 *normal, const VEC3 *from, float range, int flag,
    const PLAYER_AutoAimConfig *config);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int lock, void *target, int type);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(
    Reticle *reticle, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int color);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void PorkBomb_Fire__FP4MobyPC4VEC3Uiff(Moby *bomb, const VEC3 *dir, unsigned int damage, float speed, float time);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ unsigned char SafeNormalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSquared < 9.53674316e-07f)
        return 0;
    length = sqrtf(lengthSquared);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

void PorkBombGun_PostAnimCB__FP4Moby(Moby *self)
{
    PorkBombGunState *state = self->state;

    if (state->bomb != 0 || state->cooldown <= 0.0f || state->fire) {
        PLAYER *player = state->player;
        const MATRIX4 *aim = PLAYER_GetAimMatrix__FP6PLAYER(player);
        VEC3 muzzle;
        VEC3 dir;
        VEC3 axis;
        VEC3 heading;
        float time;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &muzzle, 9, 1, 0);
        CopyVector(&dir, (const VEC3 *)&aim->forward);
        CopyVector(&axis, (const VEC3 *)&aim->right);
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&dir, &dir, &axis, -0.3f);
        time = 0.0f;
        if (state->fire || state->cooldown <= 0.0f) {
            VEC3 gravity;
            VEC3 hitPos;
            CollSurfaceInfo surface;
            VEC3 aimPoint;
            VEC3 aimNormal;
            int hit;
            int firstPerson;

            Scale(&heading, &dir, 0.6f);
            SetVector(&gravity, 0.0f, -(20.0f * (1.0f / 25.0f) * (1.0f / 25.0f)), 0.0f);
            hit = MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(
                &time, &hitPos, &surface, &muzzle, &heading, &gravity, 0.15f, 70.0f, 0x68, 0);
            firstPerson = FIRSTPERSON_IsActive__FP6PLAYER(player);
            state->target = Glove_AutoAim__FP6PLAYERP4VEC3T1PC4VEC3fbPC20PLAYER_AutoAimConfig(
                player, &aimPoint, &aimNormal, &muzzle, 11.0f, firstPerson, &D_L03_002D7C48);
            if (state->target != 0) {
                Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, state->target, 1);
                Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&state->reticle, &aimPoint, &aimNormal,
                                                             g_reticle_defaultNormalOffset, 0);
            } else if (hit) {
                Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 0, 0, 1);
                Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&state->reticle, &hitPos, &surface.normal,
                                                             g_reticle_defaultNormalOffset, 0);
            }
        } else {
            state->target = 0;
        }
        if (state->bomb != 0) {
            CopyMatrix(&state->bomb->matrix, &self->matrix);
            CopyVector((VEC3 *)&state->bomb->matrix.pos, &muzzle);
        }
        if (state->fire) {
            GadgetData *data = GADGET_GetData__FUi(8);
            Moby *target = state->target;

            if (target != 0) {
                heading.x = target->matrix.pos.x - muzzle.x;
                heading.z = target->matrix.pos.z - muzzle.z;
                heading.y = 0.0f;
                if (SafeNormalize(&heading))
                    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&dir, &heading, &axis, -0.3f);
            }
            PorkBomb_Fire__FP4MobyPC4VEC3Uiff(state->bomb, &dir, data->damage, 0.6f, time);
            state->bomb = 0;
            state->fire = 0;
        }
    }
}
