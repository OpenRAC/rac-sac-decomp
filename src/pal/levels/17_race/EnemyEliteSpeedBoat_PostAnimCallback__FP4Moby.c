/* EnemyEliteSpeedBoat_PostAnimCallback__FP4Moby -- 1544 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Follows the animated bones of the elite speed boat: holds, aims and fires its torpedo from the
 * launcher, then updates the trail, the spray and the attached effects.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/EnemySpeedBoat_PostAnimCallback__FP4Moby.c.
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
    char pad_47[0xD];
    void *data;                 /* 0x54 */
    void *vars;                 /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct EffectCallbackManager { void *first; } EffectCallbackManager;
typedef struct Reticle { int data[10]; } Reticle;
typedef struct Formation { char pad_00[0xD]; unsigned char singleFile; } Formation;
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
    Moby *link;                 /* 0xFC */
    char pad_100[0x10];
    Moby *torpedo;              /* 0x110 */
    EffectCallbackManager effects; /* 0x114 */
    Reticle reticle;            /* 0x118 */
    BoatTrail trail;            /* 0x140 */
    BoatSpray spray;            /* 0x160 */
} VehicleEnemy;

extern const VEC3 D_L17_0022F690;
extern const char D_L17_0022F6D8[];
extern const VEC3 D_L17_0022F6E8;
extern char D_L17_0032D090[];
extern const VEC3 G_BackVector;
extern Moby *g_cvPMoby;
extern SoundHandle g_l06rSoundHandle[];
extern float sqrtf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern Moby *EnemyEliteSpeedBoat_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *moby, VEC3 *pos, VEC3 *dir);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void EnemyVehicleTorpedo_UpdateHeld__FP4MobyPC4VEC3T1(Moby *torpedo, const VEC3 *pos, const VEC3 *dir);
extern void EnemyVehicleTorpedo_Fire__FP4MobyN20bP4VEC3(Moby *torpedo, Moby *target, Moby *owner, int straight, VEC3 *velocity);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *reticle, const VEC3 *pos, const VEC3 *normal, float size, unsigned int flags);
extern void Reticle_Blink__FP7Reticle(Reticle *reticle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(BoatTrail *trail, const VEC3 *pos, const VEC3 *normal, const VEC3 *dir, const void *config, float width, int visible);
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

static __inline__ void Vec3Normalize(VEC3 *out, const VEC3 *v)
{
    float len = sqrtf(Vec3Dot(v, v));
    float inv = 1.0f / len;

    Vec3Scale(out, v, inv);
}

static __inline__ const VEC3 *Row(const MATRIX4 *m, int i)
{
    return (const VEC3 *)&m->row[i];
}

/* Normalizes a vector, given its squared length. */
static __inline__ void Vec3NormalizeBy(VEC3 *out, const VEC3 *v, float len2)
{
    float len = sqrtf(len2);
    float inv = 1.0f / len;

    Vec3Scale(out, v, inv);
}

/* Finds where the torpedo hangs and where it points. */
static __inline__ void GetMuzzle(const Moby *moby, MATRIX4 *bone, VEC3 *pos, VEC3 *dir)
{
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, bone, 5, 1, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, bone, &D_L17_0022F690);
    Vec3NormalizeBy(dir, Row(bone, 0), Vec3Dot((VEC3 *)&bone->row[0], (VEC3 *)&bone->row[0]));
}

/* Keeps the torpedo in the launcher. */
static __inline__ void HoldTorpedo(Moby *moby)
{
    VehicleEnemy *v = moby->vars;
    VEC3 muzzle;
    VEC3 dir;
    MATRIX4 bone;

    GetMuzzle(moby, &bone, &muzzle, &dir);
    EnemyVehicleTorpedo_UpdateHeld__FP4MobyPC4VEC3T1(v->torpedo, &muzzle, &dir);
}

void EnemyEliteSpeedBoat_PostAnimCallback__FP4Moby(Moby *moby)
{
    VehicleEnemy *v = moby->vars;

    if (moby->fireState == 1) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.06666667f)
            HoldTorpedo(moby);
    } else if (moby->fireState == 2) {
        {
            VEC3 aim;

            Vec3Copy(&aim, (VEC3 *)&g_cvPMoby->mat.row[3]);
            aim.y += 0.5f;
            Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&v->reticle, &aim, &G_BackVector, 1.5f, 0);
            if (moby->timer <= 20.0f)
                Reticle_Blink__FP7Reticle(&v->reticle);
            if (moby->timer <= 0.0f) {
                {
                    VEC3 muzzle;
                    VEC3 dir;
                    MATRIX4 bone;
                    Moby *target;
                    int straight;

                    GetMuzzle(moby, &bone, &muzzle, &dir);
                    target = EnemyEliteSpeedBoat_AdjustDirToHitTarget__FP4MobyP4VEC3T1(moby, &muzzle, &dir);
                    EnemyVehicleTorpedo_UpdateHeld__FP4MobyPC4VEC3T1(v->torpedo, &muzzle, &dir);
                    straight = ((Formation *)v->link->data)->singleFile != 0;
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(12), 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    if (straight)
                        EnemyVehicleTorpedo_Fire__FP4MobyN20bP4VEC3(v->torpedo, target, moby, 1, 0);
                    else
                        EnemyVehicleTorpedo_Fire__FP4MobyN20bP4VEC3(v->torpedo, target, moby, 0, &v->velocity);
                    v->torpedo = 0;
                    moby->timer = 5.0f;
                    moby->fireState = 3;
                }
            } else {
                HoldTorpedo(moby);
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
            &v->groundNormal, (VEC3 *)&moby->mat.row[2], D_L17_0022F6D8, 1.0f, 0);
        BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(&v->spray, &frame,
            &v->velocity, v->speed, &D_L17_0022F6E8, D_L17_0032D090);
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&v->effects, moby);
}
