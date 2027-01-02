/* EnemyCycle_PostAnimCallback__FP4Moby -- 676 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Follows the gun of the enemy cycle: grows the energy charge at its muzzle, fires the
 * laser when the time is up, then updates the attached effects. The handle of the shot's
 * sound is not kept.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;                            /* 0x00 */
    void *type;                             /* 0x40 */
    unsigned char index;                    /* 0x44 */
    unsigned char state;                    /* 0x45 */
    unsigned char fireState;                /* 0x46 */
    char pad_47[0xD];
    void *data;                             /* 0x54 */
    void *vars;                             /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct EffectCallbackManager { void *first; } EffectCallbackManager;

typedef struct EnergyChargeGroup { int data[10]; } EnergyChargeGroup;

typedef struct EnemyCycle {
    char pad_000[0x118];
    int shotKind;                           /* 0x118 */
    EnergyChargeGroup charge;               /* 0x11C */
    char pad_144[0xC];
    EffectCallbackManager effects;          /* 0x150 */
} EnemyCycle;

extern const VEC3 D_L26_00237360;
extern const char D_L26_002373E0[];
extern SoundHandle g_l09rSoundHandle[];
extern float sqrtf(float x);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const void *config, float strength, const VEC3 *pos);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern Moby *EnemyCycle_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *moby, VEC3 *pos, VEC3 *dir);
extern void SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(const VEC3 *pos, const VEC3 *dir, Moby *owner, Moby *target);

static __inline__ const SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }

static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Normalizes a vector, given its squared length; a vector without length gives the fallback. */
static __inline__ void Vec3NormalizeOr(VEC3 *out, const VEC3 *v, float len2, const VEC3 *fallback)
{
    if (len2 < 9.5367431640625e-7f) {
        Vec3Copy(out, fallback);
    } else {
        float len = sqrtf(len2);
        float inv = 1.0f / len;

        Vec3Scale(out, v, inv);
    }
}

static __inline__ const VEC3 *Left(const MATRIX4 *m)
{
    return &m->left;
}

/* Finds the world position of the muzzle. */
static __inline__ void GetMuzzlePos(const Moby *moby, VEC3 *pos)
{
    MATRIX4 bone;

    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &bone, 8);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &bone, &D_L26_00237360);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &moby->mat, pos);
}

/* Finds the muzzle and where it points. */
static __inline__ void GetMuzzle(const Moby *moby, VEC3 *pos, VEC3 *dir)
{
    MATRIX4 bone;

    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &bone, 8);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &bone, &D_L26_00237360);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &moby->mat, pos);
    Vec3NormalizeOr(dir, Left(&bone), Vec3Dot(&bone.left, &bone.left), &moby->mat.at);
}

void EnemyCycle_PostAnimCallback__FP4Moby(Moby *moby)
{
    EnemyCycle *v = moby->vars;
    VEC3 muzzle;

    if (moby->fireState == 2) {
        GetMuzzlePos(moby, &muzzle);
        EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&v->charge, D_L26_002373E0, moby->timer / 12.0f, &muzzle);
    } else if (moby->fireState == 3) {
        if (moby->timer <= 1.0f / 25.0f) {
            {
                VEC3 dir;
                Moby *target;

                GetMuzzle(moby, &muzzle, &dir);
                target = EnemyCycle_AdjustDirToHitTarget__FP4MobyP4VEC3T1(moby, &muzzle, &dir);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(19), 1.0f, 1.0f, 1, 1.0f, 0, 0);
                SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(&muzzle, &dir, moby, target);
                if (v->shotKind == 3)
                    PAR_DestroyGroup__FP9PAR_Group(&v->charge);
                moby->fireState = 4;
            }
        } else if (v->shotKind == 3) {
            GetMuzzlePos(moby, &muzzle);
            EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&v->charge, D_L26_002373E0, 1.0f, &muzzle);
        }
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&v->effects, moby);
}
