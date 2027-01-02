/* EnemyEliteCar_UpdateFire__FP4Moby20VehicleFormationFire -- 1108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the shooting states of the elite car: raises the gun, turns the gunner towards the player,
 * then fires a burst at a fixed pace and returns to rest when it is spent.
 * Adapted from rac-sac-decomp src/levels/17_race/EnemyEliteSpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct MobyModel { char pad00[0x20]; unsigned id; char pad24[0x10]; } MobyModel;
typedef struct MobyType { int pad00; const MobyModel *models; int pad08[2]; const void *funcs; char pad14[0x1C]; unsigned id; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;
    unsigned char index, state, fireState, pad47;
    char *animSet;
    char pad4C[8];
    void *data;
    void *vars;
    char pad5C[8];
    unsigned flags;
    char pad68[8];
    float timer;
} Moby;

typedef struct SoundHandle { int data[2]; } SoundHandle;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *m, int b);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *m, int a, int b, int c);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern int GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(const VEC3 *a, const VEC3 *b);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float a, const VEC3 *axis);
extern float sqrtf(float);
extern Moby *g_cvPMoby;
extern const VEC3 G_AtVector;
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

typedef struct ANIM_Manipulator { char pad00[0x14]; QUAT turn; char pad24[0x10]; } ANIM_Manipulator;

/* State of the elite car; only the part that the shooting uses is known here. */
typedef struct VehicleEnemy {
    VEC3 up;                /* 0x00 */
    char pad0C[0x94];
    ANIM_Manipulator turret; /* 0xA0 */
    QUAT torso;             /* 0xD4 */
    float fireAngle;        /* 0xE4 */
    VEC3 lastPos;           /* 0xE8 */
    float pathSpeed;        /* 0xF4 */
    int burst;              /* 0xF8 */
    Moby *link;             /* 0xFC */
    unsigned char missile;  /* 0x100 */
    unsigned char rammed;   /* 0x101 */
    char pad102[0x4A];
    Moby *rocket;           /* 0x14C */
} VehicleEnemy;

extern const VEC3 D_L26_00237418;
extern const QUAT D_L26_003367A0;
extern SoundHandle g_l09rSoundHandle[];
static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }
static __inline__ VehicleEnemy *Vars(Moby *moby) { return (VehicleEnemy *)moby->vars; }

static __inline__ void StopFire(Moby *moby)
{
    VehicleEnemy *v = Vars(moby);

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 1) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == 7) {
        if (v->rocket)
            MOBY_DestroyMoby__FP4MobybN21(v->rocket, 1, 1, 1);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
    }
    moby->fireState = 0;
    v->torso = D_L26_003367A0;
}

static __inline__ void StartShot(Moby *moby)
{
    moby->fireState = 4;
    moby->timer = 0.2f;
}

void EnemyEliteCar_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire)
{
    VehicleEnemy *v = moby->vars;

    if (fire) {
        moby->fireState = 1;
        v->burst = 1;
        if (fire == 2 || fire == 3)
            v->missile = 1;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
    }
    switch (moby->fireState) {
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(13), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            moby->timer = 12.0f;
            v->fireAngle = 0.0f;
            moby->fireState = 3;
        }
        break;
    case 3: {
        VEC3 dir, target, ahead;
        float angle;

        Vec3Add(&target, &g_cvPMoby->mat.pos, &D_L26_00237418);
        Vec3Sub(&dir, &target, &moby->mat.pos);
        Vec3AddScaled(&dir, &dir, &v->up, -Vec3Dot(&dir, &v->up));
        Vec3Normalize(&dir, &dir);
        Vec3Scale(&ahead, &moby->mat.at, 5.0f);
        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&ahead, &dir, 1);
        if (!GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(&ahead, &dir))
            angle = -angle;
        {
            float lo = -2.0944998f, hi = 2.0944998f;

            angle = *ClampRef(&angle, &lo, &hi);
        }
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&v->torso, angle, &G_AtVector);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f)
            StartShot(moby);
        break;
    }
    case 4:
    case 5:
        moby->timer -= 1.0f / 25.0f;
        if (moby->timer <= 0.0f) {
            if (--v->burst <= 0)
                StopFire(moby);
            else
                StartShot(moby);
        }
        break;
    }
}
