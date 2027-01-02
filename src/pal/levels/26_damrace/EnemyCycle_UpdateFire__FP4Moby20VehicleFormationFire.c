/* EnemyCycle_UpdateFire__FP4Moby20VehicleFormationFire -- 2076 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the attacks of the enemy cycle: the gunner charges, turns towards the
 * player and fires a burst, or the rider draws a sticky bomb and throws it.
 * Adapted from rac-sac-decomp src/levels/17_race/EnemyEliteSpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;                /* 0x00 */
    const void *type;           /* 0x40 */
    unsigned char index;        /* 0x44 */
    unsigned char state;        /* 0x45 */
    unsigned char fireState;    /* 0x46 */
    unsigned char pad47;
    char *animSet;              /* 0x48 */
    char pad4C[8];
    void *data;                 /* 0x54 */
    void *vars;                 /* 0x58 */
    char pad5C[8];
    unsigned flags;             /* 0x64 */
    char pad68[8];
    float timer;                /* 0x70 */
} Moby;

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct ANIM_BlendInfo { int data[4]; } ANIM_BlendInfo;
typedef struct ANIM_Instance { char pad00[0x10]; ANIM_BlendInfo blend; } ANIM_Instance;
typedef struct ANIM_Secondary { ANIM_Instance *instance; int pad04[2]; float weight; } ANIM_Secondary;
typedef struct EnergyChargeGroup { char data[0x28]; } EnergyChargeGroup;
typedef struct EnergyChargeConfig EnergyChargeConfig;

typedef struct Formation {
    char pad00[0xD];
    unsigned char singleFile;   /* 0x0D */
} Formation;

/* State of an enemy cycle. */
typedef struct VehicleEnemy {
    VEC3 up;                    /* 0x000 */
    char pad00C[0x98];
    int riderAnim;              /* 0x0A4 */
    ANIM_Secondary rider;       /* 0x0A8 */
    char pad0B8[0x3C];
    QUAT torso;                 /* 0x0F4 */
    float fireAngle;            /* 0x104 */
    char pad108[0x10];
    int burst;                  /* 0x118 */
    EnergyChargeGroup charge;   /* 0x11C */
    Moby *link;                 /* 0x144 */
    unsigned char bigShot;      /* 0x148 */
    Moby *bomb;                 /* 0x14C */
} VehicleEnemy;

extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(void *animation, void *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned anim, float a, float b);
extern void ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(ANIM_BlendInfo *b, int on, float time);
extern int ANIM_SecondaryHitEnd__FP4Moby(Moby *m);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *m, int b);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(EnergyChargeGroup *group, const EnergyChargeConfig *config, int count);
extern Moby *StickyBomb_Create__FP4Mobyb(Moby *owner, int b);
extern void StickyBomb_Throw__FP4VEC3P4MobyT1(VEC3 *dir, Moby *bomb, Moby *target);
extern Moby *EnemyCycle_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *m, VEC3 *pos, VEC3 *dir);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern int GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(const VEC3 *a, const VEC3 *b);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float a, const VEC3 *axis);
extern float sqrtf(float);
extern Moby *g_cvPMoby;
extern const VEC3 G_AtVector;
extern SoundHandle g_l09rSoundHandle[];
extern int D_L26_002039DC;                          /* particles in a charge */
extern const VEC3 D_L26_00237370;                   /* aim offset */
extern const EnergyChargeConfig D_L26_002373B0;
extern const QUAT D_L26_003367A0;                   /* no rotation */

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->y + b->y; out->z = a->z + b->z; }
static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *a, float s) { out->x = a->x * s; out->y = a->y * s; out->z = a->z * s; }
static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s) { out->x = a->x + b->x * s; out->y = a->y + b->y * s; out->z = a->z + b->z * s; }
static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static __inline__ void Vec3Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.5367431640625e-7f)) {
        float inv = 1.0f / sqrtf(len2);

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

/* Direction from one point to another in the ground plane. */
static __inline__ void FlatDirection(VEC3 *out, const VEC3 *from, const VEC3 *to)
{
    float len, scale;

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    out->y = 0.0f;
    len = sqrtf(out->x * out->x + out->z * out->z);
    scale = 1.0f / len;
    out->x = scale * out->x;
    out->z = scale * out->z;
}

static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }
static __inline__ VehicleEnemy *Vars(Moby *moby) { return (VehicleEnemy *)moby->vars; }

/* Starts an animation of the rider on top of the one of the cycle. */
static __inline__ void SetRiderAnim(Moby *moby, int anim, float weight)
{
    VehicleEnemy *v = Vars(moby);

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(0, moby->animSet + 0x88);
    if (v->riderAnim == 8) {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
        ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(&v->rider.instance->blend, 0, 0.15f);
    } else {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
    }
    v->riderAnim = anim;
    v->rider.weight = weight;
}

static __inline__ void StopFire(Moby *moby)
{
    VehicleEnemy *v = Vars(moby);

    if (v->riderAnim == 1)
        SetRiderAnim(moby, 2, 1.0f);
    moby->fireState = 0;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(&v->charge))
        PAR_DestroyGroup__FP9PAR_Group(&v->charge);
    v->torso = D_L26_003367A0;
}

void EnemyCycle_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire)
{
    VehicleEnemy *v = moby->vars;

    if (fire) {
        if (moby->fireState == 0) {
            moby->fireState = 1;
            v->burst = 3;
            v->bigShot = 1;
            SetRiderAnim(moby, 1, 1.0f);
        } else {
            v->bigShot = 1;
            if (fire == 2) {
                SetRiderAnim(moby, 3, 1.0f);
                v->bomb = StickyBomb_Create__FP4Mobyb(moby, 0);
            } else {
                SetRiderAnim(moby, 5, 1.0f);
                v->bomb = StickyBomb_Create__FP4Mobyb(moby, 1);
            }
            if (!v->bomb)
                moby->fireState = 0;
            else
                moby->fireState = 6;
        }
    }
    switch (moby->fireState) {
    case 1:
        if (ANIM_SecondaryHitEnd__FP4Moby(moby)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(18), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            moby->timer = 12.0f;
            v->fireAngle = 0.0f;
            moby->fireState = 2;
            EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(&v->charge, &D_L26_002373B0, D_L26_002039DC);
        }
        break;
    case 2: {
        float angle;

        /* Turn towards the player, up to 120 degrees to either side. */
        {
            {
                VEC3 dir, target, ahead;

                Vec3Add(&target, &g_cvPMoby->mat.pos, &D_L26_00237370);
                Vec3Sub(&dir, &target, &moby->mat.pos);
                Vec3AddScaled(&dir, &dir, &v->up, -Vec3Dot(&dir, &v->up));
                Vec3Normalize(&dir, &dir);
                Vec3Scale(&ahead, &moby->mat.at, 4.0f);
                angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&ahead, &dir, 1);
                if (!GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(&ahead, &dir))
                    angle = -angle;
            }
            {
                float lo = -2.0944998f, hi = 2.0944998f;

                angle = *ClampRef(&angle, &lo, &hi);
            }
        }
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&v->torso, angle, &G_AtVector);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            moby->fireState = 3;
            moby->timer = 0.2f;
        }
        break;
    }
    case 3:
    case 4:
        moby->timer -= 1.0f / 25.0f;
        if (moby->timer <= 0.0f) {
            if (--v->burst <= 0) {
                StopFire(moby);
                if (!((Formation *)v->link->data)->singleFile)
                    moby->fireState = 5;
            } else {
                moby->fireState = 3;
                moby->timer = 0.2f;
            }
        }
        break;
    case 6:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->fireState = 7;
            moby->timer = 12.0f;
        }
        break;
    case 7:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            VEC3 pos, dir;
            Moby *target;
            int anim;

            Vec3Copy(&pos, &v->bomb->mat.pos);
            FlatDirection(&dir, &pos, &g_cvPMoby->mat.pos);
            target = EnemyCycle_AdjustDirToHitTarget__FP4MobyP4VEC3T1(moby, &pos, &dir);
            anim = v->bomb->state ? 6 : 4;
            SetRiderAnim(moby, anim, 1.0f);
            StickyBomb_Throw__FP4VEC3P4MobyT1(&dir, v->bomb, target);
            moby->fireState = 0;
        }
        break;
    }
}
