/* ClankHoverCar_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 944 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damage handler of Clank's hover car: type 8 wears the car down with sparks, type 15
 * makes it spin out, type 18 pushes it, and the rest goes to the hover vehicle's
 * handler. The result of the sound call is not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct SoundHandle { int id; } SoundHandle;

typedef struct SPARK_Config SPARK_Config;

typedef struct SPARK_ConeEmitter {
    MATRIX3 mtx;                            /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float radius0, radius1;                 /* 0x30 */
    float angle;                            /* 0x38 */
    float field_3C;                         /* 0x3C */
    const SPARK_Config *config;             /* 0x40 */
} SPARK_ConeEmitter;

typedef struct PLAYER {
    char pad_00[0x274];
    float health;                           /* 0x274 */
} PLAYER;

typedef struct HoverCar {
    char pad_00[0x34];
    VEC3 push;                              /* 0x34 */
    char pad_40[0x34];
    int flags;                              /* 0x74 */
    char pad_78[0x160];
    int unk_1D8;                            /* 0x1D8 */
    int timer;                              /* 0x1DC */
    char pad_1E0[0x18];
    float spinTime;                         /* 0x1F8 */
    unsigned char unk_1FC;                  /* 0x1FC */
    float unk_200;                          /* 0x200 */
} HoverCar;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    HoverCar *state;                        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xA];
    unsigned char spinOuts;                 /* 0x0A */
    char pad_0B[3];
    unsigned char unk_0E;                   /* 0x0E */
} SkillPointTempData;

extern const VEC3 G_UpVector;
extern PLAYER *g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern SoundHandle g_l09rSoundHandle[];
extern const SPARK_Config D_L26_00236D40;
extern int D_L26_002037A4;
extern int rand(void);
extern int ClankHoverCar_IsCheckingGap__FP4Moby(Moby *moby);
extern int ClankHoverCar_IsOnTwoWheels__FP4Moby(Moby *moby);
extern int ClankHoverCar_IsSpinningOut__FP4Moby(Moby *moby);
extern void EmitParticles__FiPC17SPARK_ConeEmitteriff(int system, const SPARK_ConeEmitter *emitter, int count, float time, float step);
extern void ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(Moby *moby, int anim, float blend);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);
extern int ClankVehicleHover_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker);

static __inline__ const SoundHandle *GetSound(int index)
{
    return &g_l09rSoundHandle[index];
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void SetVec(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddVec(VEC3 *v, const VEC4 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

int ClankHoverCar_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    HoverCar *car = moby->state;

    if (moby->flags & 8)
        return 1;
    if (type == 2 && strength == 1 && ClankHoverCar_IsCheckingGap__FP4Moby(moby))
        return 1;

    if (type == 8) {
        car->flags &= ~1;
        if (strength == 0) {
            car->unk_200 -= 1.0f / 25.0f;
            return 1;
        }
        if (ClankHoverCar_IsOnTwoWheels__FP4Moby(moby)) {
            car->unk_1FC = 1;
            if (car->timer < 3)
                car->timer = 3;
            return 1;
        }
        if (car->unk_1FC)
            return 1;
        car->unk_200 -= 1.0f / 25.0f;
        if (car->unk_200 > 0.0f) {
            SPARK_ConeEmitter emitter;
            int count;

            SetVec(&emitter.mtx.row[2], 0.0f, 0.0f, -1.0f);
            CopyVec(&emitter.mtx.row[1], &G_UpVector);
            SetVec(&emitter.mtx.row[0], 1.0f, 0.0f, 0.0f);
            CopyVec(&emitter.center, &moby->pos);
            emitter.center.y += 0.5f;
            emitter.config = &D_L26_00236D40;
            emitter.radius0 = 0.1f;
            emitter.radius1 = 0.25f;
            emitter.angle = 0.52359879f;
            emitter.field_3C = 0.0f;
            count = RandomInt(50) + 50;
            EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L26_002037A4, &emitter, count, 0.0f, 0.0f);
            return 1;
        }
        car->unk_1FC = 1;
        {
            PLAYER *player = g_pActivePlayer;

            if (player->health > damage) {
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, 12, 0.1f);
                player->health -= damage;
                return 2;
            }
        }
        car->unk_1D8 = 0;
    } else if (car->unk_1FC) {
        return 1;
    }

    if (type == 15) {
        if (ClankHoverCar_IsSpinningOut__FP4Moby(moby))
            return 1;
        if (g_skillPointTempData.unk_0E >= 1 && g_skillPointTempData.unk_0E < 0x40)
            g_skillPointTempData.spinOuts++;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, GetSound(16), 1.0f, 1.0f, 1, 1.0f, 0, 0);
        car->flags |= 1;
        car->spinTime = 1.0f / 25.0f;
        return 2;
    }
    if (type == 18) {
        car->flags |= 1;
        AddVec(&car->push, dir);
    }
    car->timer = 0;
    car->unk_1FC = 0;
    return ClankVehicleHover_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(moby, damage, type, strength, pos, dir, attacker);
}
