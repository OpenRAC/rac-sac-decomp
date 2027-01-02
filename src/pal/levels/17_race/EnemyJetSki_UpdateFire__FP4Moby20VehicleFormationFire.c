/* EnemyJetSki_UpdateFire__FP4Moby20VehicleFormationFire -- 2088 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the shooting states of the enemy jet ski: the rider draws a sticky
 * bomb and throws it at the player, or charges the gun while turning and
 * leaning towards the player and fires a burst. As in the retail code, both
 * branches of the rider animation make the same call when the blend time is 0,
 * and state 5 is stored a second time when the formation is not in single file.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/EnemyEliteSpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct AnimList { char (*anims)[0x40]; } AnimList;

typedef struct AnimSet {
    char pad_00[0x88];
    char instance[0x44];        /* 0x88 */
    const AnimList *list;       /* 0xCC */
} AnimSet;

typedef struct Moby {
    MATRIX4 mat;                /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char fireState;    /* 0x46 */
    AnimSet *animSet;           /* 0x48 */
    char pad_4C[8];
    void *params;               /* 0x54 */
    void *vars;                 /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct ANIM_Secondary { void *instance; int pad_04[2]; float weight; } ANIM_Secondary;
typedef struct ANIM_Manipulator { char pad_00[0x14]; QUAT turn; char pad_24[0x10]; } ANIM_Manipulator;

typedef struct Formation {
    char pad_00[0xD];
    unsigned char singleFile;   /* 0x0D */
} Formation;

typedef struct EnemyJetSkiContent {
    VEC3 up;                    /* 0x00 */
    char pad_0C[0x94];
    int bodyAnim;               /* 0xA0 */
    int riderAnim;              /* 0xA4 */
    ANIM_Secondary rider;       /* 0xA8 */
    char pad_B8[8];
    ANIM_Manipulator body;      /* 0xC0 */
    ANIM_Manipulator gunner;    /* 0xF4 */
    QUAT torso;                 /* 0x128 */
    QUAT lean;                  /* 0x138 */
    float fireAngle;            /* 0x148 */
    float leanAngle;            /* 0x14C */
    VEC3 lastPos;               /* 0x150 */
    float pathSpeed;            /* 0x15C */
    int burst;                  /* 0x160 */
    char charge[0x28];          /* 0x164 */
    Moby *link;                 /* 0x18C */
    unsigned char bigShot;      /* 0x190 */
    Moby *bomb;                 /* 0x194 */
} EnemyJetSkiContent;

typedef struct SoundHandle { int data[2]; } SoundHandle;

extern SoundHandle g_l06rSoundHandle[];
extern Moby *g_cvPMoby;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const VEC3 D_L17_0022F718;
extern const char D_L17_0022F740[];
extern const QUAT D_L17_0032CDA0;
extern int D_L17_001FA2D4;

extern float sqrtf(float x);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(void *animation, void *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned anim, float a, float b);
extern int ANIM_HitEnd__FPC13ANIM_Instance(const void *instance);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *m, int b);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern int GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(const VEC3 *a, const VEC3 *b);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float a, const VEC3 *axis);
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(void *group, const void *config, int count);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern Moby *StickyBomb_Create__FP4Mobyb(Moby *owner, int big);
extern void StickyBomb_Throw__FP4VEC3P4MobyT1(VEC3 *dir, Moby *bomb, Moby *target);
extern Moby *EnemyJetSki_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *moby, VEC3 *pos, VEC3 *dir);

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

/* Level direction from one point to another, one unit long. */
static __inline__ void FlatDirection(VEC3 *out, const VEC3 *to, const VEC3 *from)
{
    float len;
    float inv;

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    len = sqrtf(out->x * out->x + out->z * out->z);
    inv = 1.0f / len;
    out->x = inv * out->x;
    out->y = 0.0f;
    out->z = inv * out->z;
}

static __inline__ SoundHandle *Sound(int i) { return &g_l06rSoundHandle[i]; }
static __inline__ EnemyJetSkiContent *Vars(Moby *moby) { return (EnemyJetSkiContent *)moby->vars; }

/* Starts an animation of the rider on top of the one of the jet ski; it
 * snaps when the rider had none, and blends over the given time otherwise. */
static __inline__ void SetRiderAnim(Moby *moby, int anim, float blend, float weight)
{
    EnemyJetSkiContent *v = Vars(moby);

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(&moby->animSet->list->anims[anim], moby->animSet->instance);
    if (v->riderAnim == 8)
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
    else
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, blend, 0.0f);
    v->riderAnim = anim;
    v->rider.weight = weight;
}

static __inline__ void StopFire(Moby *moby)
{
    EnemyJetSkiContent *v = Vars(moby);

    if (v->riderAnim == 1)
        SetRiderAnim(moby, 2, 0.0f, 1.0f);
    moby->fireState = 5;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->charge))
        PAR_DestroyGroup__FP9PAR_Group(v->charge);
    v->torso = D_L17_0032CDA0;
}

void EnemyJetSki_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire)
{
    EnemyJetSkiContent *v = moby->vars;
    VEC3 from, dir;

    if (fire) {
        v->bigShot = 1;
        if (fire == 2) {
            SetRiderAnim(moby, 3, 0.0f, 1.0f);
            v->bomb = StickyBomb_Create__FP4Mobyb(moby, 0);
        } else {
            SetRiderAnim(moby, 5, 0.0f, 1.0f);
            v->bomb = StickyBomb_Create__FP4Mobyb(moby, 1);
        }
        if (v->bomb)
            moby->fireState = 6;
        else
            moby->fireState = 5;
    }
    switch (moby->fireState) {
    case 1:
        if (ANIM_HitEnd__FPC13ANIM_Instance(v->rider.instance)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(14), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            moby->timer = 12.0f;
            v->fireAngle = 0.0f;
            moby->fireState = 2;
            EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(v->charge, D_L17_0022F740, D_L17_001FA2D4);
        }
        break;
    case 2: {
        VEC3 target, ahead;
        float angle;

        Vec3Add(&target, &g_cvPMoby->mat.pos, &D_L17_0022F718);
        Vec3Sub(&from, &target, &moby->mat.pos);
        Vec3AddScaled(&dir, &from, &v->up, -Vec3Dot(&from, &v->up));
        Vec3Normalize(&dir, &dir);
        Vec3Scale(&ahead, &moby->mat.at, 5.5555553f);
        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&ahead, &dir, 1);
        if (!GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(&ahead, &dir))
            angle = -angle;
        {
            float lo = -2.0944998f, hi = 2.0944998f;

            angle = *ClampRef(&angle, &lo, &hi);
        }
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&v->torso, angle, &G_AtVector);
        Vec3Normalize(&from, &from);
        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&dir, &from, 1);
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&v->lean, angle, &G_UpVector);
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
                if (!((Formation *)v->link->params)->singleFile)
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
            Moby *target;
            int anim;

            Vec3Copy(&from, &v->bomb->mat.pos);
            FlatDirection(&dir, &g_cvPMoby->mat.pos, &from);
            target = EnemyJetSki_AdjustDirToHitTarget__FP4MobyP4VEC3T1(moby, &from, &dir);
            anim = 4;
            if (v->bomb->mode)
                anim = 6;
            SetRiderAnim(moby, anim, 0.0f, 1.0f);
            StickyBomb_Throw__FP4VEC3P4MobyT1(&dir, v->bomb, target);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(15), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            moby->fireState = 5;
        }
        break;
    }
}
