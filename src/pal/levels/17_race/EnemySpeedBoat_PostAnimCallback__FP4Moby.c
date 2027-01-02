/* EnemySpeedBoat_PostAnimCallback__FP4Moby -- 1180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Follows the animated bones of the enemy speed boat: charges and fires its laser from the
 * muzzle, then updates the trail, the spray and the attached effects.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;                /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char index;        /* 0x44 */
    unsigned char state;        /* 0x45 */
    unsigned char fireState;    /* 0x46 */
    char pad_47[0x11];
    void *vars;                 /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct EffectCallbackManager { void *first; } EffectCallbackManager;
typedef struct BoatTrail { int data[8]; } BoatTrail;
typedef struct BoatSpray { int data; } BoatSpray;

typedef struct VehicleEnemy {
    VEC3 up;                    /* 0x00 */
    VEC3 groundNormal;          /* 0x0C */
    char pad_18[6];
    unsigned char onGround;     /* 0x1E */
    char pad_1F[0xD];
    float speed;                /* 0x2C */
    char pad_30[0x14];
    VEC3 velocity;              /* 0x44 */
    char pad_50[0xAC];
    int burst;                  /* 0xFC */
    char charge[0x3C];          /* 0x100 */
    BoatTrail trail;            /* 0x13C */
    BoatSpray spray;            /* 0x15C */
    EffectCallbackManager effects; /* 0x160 */
} VehicleEnemy;

extern const VEC3 D_L17_0022F7A8;
extern const char D_L17_0022F810[];
extern const char D_L17_0022F828[];
extern const VEC3 D_L17_0022F838;
extern char D_L17_0032D0E0[];
extern SoundHandle g_l06rSoundHandle[];
extern float sqrtf(float x);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(void *group, const void *config, float amount, const VEC3 *pos);
extern Moby *EnemySpeedBoat_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *moby, VEC3 *pos, VEC3 *dir);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(const VEC3 *pos, const VEC3 *dir, Moby *owner, Moby *target);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern void BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(BoatTrail *trail, const VEC3 *pos, const VEC3 *normal, const VEC3 *dir, const void *config, float alpha, int reset);
extern void BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(BoatSpray *spray, const MATRIX4 *mat, const VEC3 *velocity, float speed, const VEC3 *offset, const void *config);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

static __inline__ const SoundHandle *Sound(int i) { return &g_l06rSoundHandle[i]; }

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

/* Fills the unused column of a transform. */
static __inline__ void SetLastColumn(MATRIX4 *m)
{
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

/* A vector that is too short gives the fallback direction. */
static __inline__ void Vec3NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float len2 = Vec3Dot(v, v);

    if (len2 < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float len = sqrtf(len2);
        float inv = 1.0f / len;

        Vec3Scale(out, v, inv);
    }
}

static __inline__ void Vec3Normalize(VEC3 *out, const VEC3 *v)
{
    float len = sqrtf(Vec3Dot(v, v));
    float inv = 1.0f / len;

    Vec3Scale(out, v, inv);
}

/* Finds the muzzle in the world; bone receives the matrix of the gun. */
static __inline__ void GetMuzzle(const Moby *moby, MATRIX4 *bone, VEC3 *pos)
{
    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, bone, 13);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, bone, &D_L17_0022F7A8);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &moby->mat, pos);
}

void EnemySpeedBoat_PostAnimCallback__FP4Moby(Moby *moby)
{
    VehicleEnemy *v = moby->vars;

    if (moby->fireState == 2) {
        {
            VEC3 muzzle;
            MATRIX4 bone;

            GetMuzzle(moby, &bone, &muzzle);
            EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(v->charge,
                D_L17_0022F810, moby->timer / 12.0f, &muzzle);
        }
    } else if (moby->fireState == 3) {
        if (moby->timer <= 1.0f / 25.0f) {
            {
                VEC3 muzzle;
                VEC3 dir;
                MATRIX4 bone;
                Moby *target;

                GetMuzzle(moby, &bone, &muzzle);
                Vec3NormalizeOr(&dir, (VEC3 *)&bone.row[2], (VEC3 *)&moby->mat.row[2]);
                target = EnemySpeedBoat_AdjustDirToHitTarget__FP4MobyP4VEC3T1(moby, &muzzle, &dir);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(9), 1.0f, 1.0f, 1, 1.0f, 0, 0);
                SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(&muzzle, &dir, moby, target);
                if (v->burst == 3) {
                    PAR_DestroyGroup__FP9PAR_Group(v->charge);
                }
                moby->fireState = 4;
            }
        } else if (v->burst == 3) {
            {
                VEC3 muzzle;
                MATRIX4 bone;

                GetMuzzle(moby, &bone, &muzzle);
                EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(v->charge,
                    D_L17_0022F810, 1.0f, &muzzle);
            }
        }
    }

    if (v->onGround) {
        MATRIX4 hull;
        MATRIX4 frame;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &hull, 1, 1, 0);
        Vec3Normalize((VEC3 *)&frame.row[1], (VEC3 *)&hull.row[2]);
        Vec3Normalize((VEC3 *)&frame.row[0], (VEC3 *)&hull.row[1]);
        Vec3Normalize((VEC3 *)&frame.row[2], (VEC3 *)&hull.row[0]);
        Vec3Copy((VEC3 *)&frame.row[3], (VEC3 *)&hull.row[3]);
        SetLastColumn(&frame);
        BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(&v->trail, (VEC3 *)&moby->mat.row[3],
            &v->groundNormal, (VEC3 *)&moby->mat.row[2], D_L17_0022F828, 1.0f, 0);
        BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(&v->spray, &frame,
            &v->velocity, v->speed, &D_L17_0022F838, D_L17_0032D0E0);
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&v->effects, moby);
}
