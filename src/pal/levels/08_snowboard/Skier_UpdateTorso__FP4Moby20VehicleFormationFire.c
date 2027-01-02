/* Skier_UpdateTorso__FP4Moby20VehicleFormationFire -- 1728 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the shooting states of a skier: raises the weapon to the front, to the
 * left or to the right, charges it while the torso turns towards the player,
 * fires the shots of the burst, then lowers the weapon.
 * Each change of the upper body's animation has two branches that end up making
 * the same call, because every blend time given is zero; the retail code has both.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/EnemyEliteSpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;
    const void *type;       /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47;
    char *animSet;          /* 0x48 */
    char pad_4C[8];
    void *data;             /* 0x54 */
    void *vars;             /* 0x58 */
    char pad_5C[0x14];
    float timer;            /* 0x70 */
} Moby;

typedef struct ANIM_BlendInfo { int data[4]; } ANIM_BlendInfo;
typedef struct ANIM_Instance { char pad_00[0x10]; ANIM_BlendInfo blend; } ANIM_Instance;
typedef struct ANIM_Secondary { ANIM_Instance *instance; int pad_04[2]; float weight; } ANIM_Secondary;

typedef struct Skier {
    VEC3 up;                /* 0x00 */
    char pad_0C[0x98];
    int riderAnim;          /* 0xA4 */
    ANIM_Secondary rider;   /* 0xA8 */
    char pad_B8[0x3C];
    QUAT torso;             /* 0xF4 */
    float fireAngle;        /* 0x104 */
    float pathSpeed;        /* 0x108 */
    int burst;              /* 0x10C */
    char pad_110[0x4C];
    char charge[0x68];      /* 0x15C: particles of the weapon */
    unsigned int skiSound;  /* 0x1C4 */
    Moby *link;             /* 0x1C8 */
    unsigned char bigShot;  /* 0x1CC */
} Skier;

extern Moby *g_cvPMoby;
extern const VEC3 G_AtVector;
extern int D_L08_001F0438;              /* particles in a charge */
extern const char D_L08_00224EF0[];     /* look of the charge */
extern const QUAT D_L08_003218E8;       /* no rotation */

extern float sqrtf(float x);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(void *animation, void *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned anim, float a, float b);
extern int ANIM_SecondaryHitEnd__FP4Moby(Moby *m);
extern void ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(ANIM_BlendInfo *b, int on, float time);
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(void *group, const void *config, int count);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern int GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(const VEC3 *a, const VEC3 *b);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float a, const VEC3 *axis);

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *a, float s) { out->x = a->x * s; out->y = a->y * s; out->z = a->z * s; }
static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s) { out->x = a->x + b->x * s; out->y = a->y + b->y * s; out->z = a->z + b->z * s; }
static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static __inline__ void Vec3Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.5367431640625e-7f)) {
        float len = sqrtf(len2);
        float inv = 1.0f / len;

        out->x = v->x * inv;
        out->y = v->y * inv;
        out->z = v->z * inv;
    }
}

static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) return lo;
    if (*hi < *v) return hi;
    return v;
}

/* Brings an angle back to half a turn on either side. */
static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ Skier *Vars(Moby *moby) { return (Skier *)moby->vars; }
static __inline__ int IsRiderAnim(const Skier *v, int anim) { return v->riderAnim == anim; }

/* Starts an animation of the upper body on top of the one of the skis; it
 * snaps when there was none, and blends over the given time otherwise. */
static __inline__ void SetRiderAnim(Moby *moby, int anim, float blend, float weight)
{
    Skier *v = Vars(moby);

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(0, moby->animSet + 0x88);
    if (v->riderAnim == 20)
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
    else
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, blend, 0.0f);
    v->riderAnim = anim;
    v->rider.weight = weight;
}

/* Lowers the weapon and turns the torso back to the front. */
static __inline__ void StopFire(Moby *moby)
{
    Skier *v = Vars(moby);

    if (!IsRiderAnim(v, 20)) {
        ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(&v->rider.instance->blend, 1, 0.15f);
        v->riderAnim = 20;
    }
    moby->phase = 0;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->charge))
        PAR_DestroyGroup__FP9PAR_Group(v->charge);
    v->torso = D_L08_003218E8;
}

void Skier_UpdateTorso__FP4Moby20VehicleFormationFire(Moby *moby, int fire)
{
    Skier *v = moby->vars;

    if (fire) {
        moby->phase = 1;
        v->burst = 3;
        if (fire == 1) {
            SetRiderAnim(moby, 5, 0.0f, 2.0f);
        } else if (fire == 2) {
            v->bigShot = 1;
            SetRiderAnim(moby, 8, 0.0f, 2.0f);
        } else {
            v->bigShot = 1;
            SetRiderAnim(moby, 11, 0.0f, 2.0f);
        }
    }
    switch (moby->phase) {
    case 1:
        if (ANIM_SecondaryHitEnd__FP4Moby(moby)) {
            moby->timer = 12.0f;
            v->fireAngle = 0.0f;
            SetRiderAnim(moby, v->riderAnim + 1, 0.0f, 1.0f);
            moby->phase = 2;
            EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(v->charge, D_L08_00224EF0, D_L08_001F0438);
        }
        break;
    case 2: {
        VEC3 dir, ahead;
        float angle;

        Vec3Sub(&dir, &g_cvPMoby->mat.pos, &moby->mat.pos);
        Vec3AddScaled(&dir, &dir, &v->up, -Vec3Dot(&dir, &v->up));
        Vec3Normalize(&dir, &dir);
        Vec3Scale(&ahead, &moby->mat.at, 1.6666666f);
        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&ahead, &dir, 1);
        if (!GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(&ahead, &dir))
            angle = -angle;
        /* The weapon already points to one side. */
        if (v->riderAnim == 9)
            angle = WrapAngle(angle - 1.5707964f);
        else if (v->riderAnim == 12)
            angle = WrapAngle(angle + 1.5707964f);
        {
            float lo = -0.2617994f, hi = 0.2617994f;

            angle = *ClampRef(&angle, &lo, &hi);
        }
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&v->torso, angle, &G_AtVector);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            moby->phase = 3;
            SetRiderAnim(moby, v->riderAnim + 1, 0.0f, 2.0f);
        }
        break;
    }
    case 3:
    case 4:
        if (ANIM_SecondaryHitEnd__FP4Moby(moby)) {
            if (--v->burst <= 0) {
                StopFire(moby);
            } else {
                moby->phase = 3;
                SetRiderAnim(moby, v->riderAnim, 0.0f, 2.0f);
            }
        }
        break;
    }
}
