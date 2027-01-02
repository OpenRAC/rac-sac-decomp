/* EnemyEliteCar_PostAnimCallback__FP4Moby -- 1572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Follows the bones of the elite car: keeps the missile on the launcher and makes a new one, marks
 * the player while the car takes aim, and fires the missile.
 *
 * The helper that points a transform along a direction is given the direction that already stands in
 * the transform and copies it onto itself. The compiler removes this copy; what shows it is the
 * address of the direction, which is kept in a saved register over the call in front of the copy and
 * not used behind it.
 *
 * As in the retail code, the height of the reticle is stored as copied and stored again with half a
 * unit added before anything reads it.
 *
 * After the sources of EnemyCar_PostAnimCallback and EnemyEliteSpeedBoat_PostAnimCallback.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct EffectCallbackManager { void *first; } EffectCallbackManager;
typedef struct Reticle { int data[10]; } Reticle;

typedef struct Formation {
    char pad_00[0xD];
    unsigned char singleFile;               /* 0x0D */
} Formation;

typedef struct Moby {
    MATRIX4 mat;                            /* 0x00 */
    char pad_40[6];
    unsigned char fireState;                /* 0x46 */
    char pad_47[0xD];
    Formation *data;                        /* 0x54 */
    struct EnemyEliteCar *vars;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct EnemyEliteCar {
    char pad_00[0x44];
    VEC3 velocity;                          /* 0x44 */
    char pad_50[0xAC];
    Moby *link;                             /* 0xFC, the formation */
    char pad_100[0xC];
    Reticle reticle;                        /* 0x10C */
    EffectCallbackManager effects;          /* 0x134 */
    char pad_138[0x14];
    Moby *rocket;                           /* 0x14C */
} EnemyEliteCar;

extern "C" {
extern const VEC3 D_L26_002373F8;                 /* where the launcher sits on its bone */
extern const VEC3 G_BackVector;
extern Moby *g_cvPMoby;
extern SoundHandle g_l09rSoundHandle[];
extern float sqrtf(float x);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *upHint, const VEC3 *leftHint);
extern Moby *EnemyEliteCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *self, VEC3 *pos, VEC3 *dir);
extern Moby *EnemyVehicleMissile_Spawn__FP4MobyP4VEC3T1(Moby *owner, const VEC3 *pos, const VEC3 *dir);
extern void EnemyVehicleMissile_Scale__FP4Moby(Moby *self);
extern void EnemyVehicleMissile_Emit__FP4MobyfPC4VEC3(Moby *self, float strength, const VEC3 *velocity);
extern void EnemyVehicleMissile_Fire__FP4MobyT0bP4VEC3(Moby *self, Moby *target, int straight, const VEC3 *velocity);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *reticle, const VEC3 *pos, const VEC3 *normal, float size, unsigned int flags);
extern void Reticle_Blink__FP7Reticle(Reticle *reticle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
}

static inline SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }

static inline void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

/* Normalizes a vector; one that is too short is replaced. Returns the length. */
static inline float NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float scale = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, inverse;

    if (scale < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
        return 0.0f;
    }
    length = sqrtf(scale);
    inverse = 1.0f / length;
    out->x = inverse * v->x;
    out->y = inverse * v->y;
    out->z = inverse * v->z;
    return length;
}

/* Position and direction of the launcher in the world. */
static inline void GetMuzzle(const Moby *self, VEC3 *pos, VEC3 *dir)
{
    MATRIX4 bone;

    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(self, &bone, 5);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &bone, &D_L26_002373F8);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &self->mat, pos);
    NormalizeOr(dir, &bone.left, &self->mat.at);
}

/* Points a transform along a direction. */
static inline void PointAlong(MATRIX4 *m, const VEC3 *at, const VEC3 *up, const VEC3 *left)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->left, &m->up, at, up, left);
    Copy(&m->at, at);
}

extern "C" void EnemyEliteCar_PostAnimCallback__FP4Moby(Moby *self)
{
    EnemyEliteCar *car = self->vars;

    PostAnimCallback__21EffectCallbackManagerP4Moby(&car->effects, self);
    if (car->rocket != 0) {
        VEC3 pos;
        VEC3 dir;
        Moby *rocket;

        GetMuzzle(self, &pos, &dir);
        EnemyEliteCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1(self, &pos, &dir);
        Copy(&car->rocket->mat.pos, &pos);
        Copy(&car->rocket->mat.at, &dir);
        rocket = car->rocket;
        PointAlong(&rocket->mat, &rocket->mat.at, &rocket->mat.up, &rocket->mat.left);
        EnemyVehicleMissile_Scale__FP4Moby(car->rocket);
    }
    if (self->fireState == 1) {
        if (car->rocket == 0) {
            VEC3 pos;
            VEC3 dir;

            GetMuzzle(self, &pos, &dir);
            car->rocket = EnemyVehicleMissile_Spawn__FP4MobyP4VEC3T1(self, &pos, &dir);
            EnemyVehicleMissile_Scale__FP4Moby(car->rocket);
        }
    } else if (self->fireState == 3) {
        if (car->rocket == 0) {
            self->fireState = 0;
        } else {
            VEC3 pos;
            VEC3 wind;

            Copy(&pos, &g_cvPMoby->mat.pos);
            pos.y += 0.5f;
            Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&car->reticle, &pos, &G_BackVector, 1.5f, 0);
            if (self->timer <= 5.0f)
                Reticle_Blink__FP7Reticle(&car->reticle);
            Negate(&wind, &car->velocity);
            EnemyVehicleMissile_Emit__FP4MobyfPC4VEC3(car->rocket, 1.0f - self->timer / 12.0f, &wind);
        }
    } else if (self->fireState == 4) {
        if (car->rocket == 0) {
            self->fireState = 0;
        } else {
            VEC3 pos;
            VEC3 wind;

            Copy(&pos, &g_cvPMoby->mat.pos);
            pos.y += 0.5f;
            Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&car->reticle, &pos, &G_BackVector, 1.5f, 0);
            Reticle_Blink__FP7Reticle(&car->reticle);
            Negate(&wind, &car->velocity);
            EnemyVehicleMissile_Emit__FP4MobyfPC4VEC3(car->rocket, 1.0f, &wind);
            if (self->timer <= 1.0f / 25.0f) {
                VEC3 muzzle;
                VEC3 aim;
                Moby *target;
                int straight;

                GetMuzzle(self, &muzzle, &aim);
                target = EnemyEliteCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1(self, &muzzle, &aim);
                straight = car->link->data->singleFile != 0;
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, Sound(14), 1.0f, 1.0f, 1, 1.0f, 0, 0);
                if (straight)
                    EnemyVehicleMissile_Fire__FP4MobyT0bP4VEC3(car->rocket, target, 1, 0);
                else
                    EnemyVehicleMissile_Fire__FP4MobyT0bP4VEC3(car->rocket, target, 0, &car->velocity);
                car->rocket = 0;
                self->fireState = 5;
            }
        }
    }
}
