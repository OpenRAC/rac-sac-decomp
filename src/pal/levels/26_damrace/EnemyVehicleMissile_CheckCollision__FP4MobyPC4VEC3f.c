/* EnemyVehicleMissile_CheckCollision__FP4MobyPC4VEC3f -- 1140 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blows the missile up when it touches another enemy or the world. A player
 * who rides on two wheels lets it pass underneath. Returns whether the
 * missile is gone.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct MobyType { char pad00[0x30]; unsigned id; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;   /* 0x40 */
    char pad44[0x14];
    void *vars;             /* 0x58 */
} Moby;

struct VehicleEnemy;
typedef struct EnemyMethod { short offset, pad02; int (*call)(void *self); } EnemyMethod;
typedef struct VehicleEnemyTable { EnemyMethod slots[3], expectFriendlyFire; } VehicleEnemyTable;

typedef struct VehicleEnemy {
    char pad00[0x90];
    const VehicleEnemyTable *table; /* 0x90 */
} VehicleEnemy;

typedef struct EnemyVehicleMissile {
    int pad00;
    Moby *owner;                /* 0x04 */
    char pad08[0xC];
    unsigned char canPassUnder; /* 0x14 */
    unsigned char passingUnder; /* 0x15 */
    VEC3 velocity;              /* 0x18 */
    unsigned sound;             /* 0x24 */
} EnemyVehicleMissile;

typedef struct CollSurfaceInfo {
    VEC3 normal;
    int pad0C;
    Moby *moby; /* 0x10 */
    int type;   /* 0x14 */
} CollSurfaceInfo;

typedef struct SoundHandle { int data[2]; } SoundHandle;

extern const char D_L26_00235CF0[];
extern SoundHandle g_l09rSoundHandle[];
extern void VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section, Moby **support);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern VehicleEnemy *VehicleFormation_GetVehicleFormationEnemy__FP4Moby(Moby *m);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int rand(void);
extern void GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags, unsigned int damageAmount, int type, int strength, unsigned int extra);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int sections);
extern int ClankHoverCar_IsOnTwoWheels__FP4Moby(Moby *m);

static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3Add(VEC3 *out, const VEC3 *v) { out->x += v->x; out->y += v->y; out->z += v->z; }
static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *v, float s) { out->x = s * v->x; out->y = s * v->y; out->z = s * v->z; }
static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *v, float s) { out->x += v->x * s; out->y += v->y * s; out->z += v->z * s; }

static __inline__ float RandF(void) { return rand() * 4.65661287e-10f; }
static __inline__ int Chance(float p) { return RandF() <= p; }
static __inline__ int IsType(const Moby *moby, unsigned id) { return moby->type->id == id; }

/* A C++ bool result: a single byte. */
typedef struct Bool { unsigned char value; } Bool;

static __inline__ int EnemyExpects(VehicleEnemy *enemy) { return enemy->table->expectFriendlyFire.call((char *)enemy + enemy->table->expectFriendlyFire.offset) != 0; }

/* Whether a vehicle is an enemy that can be hit by the others. */
static __inline__ Bool ExpectsFriendlyFire(Moby *moby)
{
    VehicleEnemy *enemy = VehicleFormation_GetVehicleFormationEnemy__FP4Moby(moby);
    Bool expects;

    expects.value = 0;
    if (enemy)
        expects.value = EnemyExpects(enemy);
    return expects;
}

static __inline__ void Explode(Moby *moby)
{
    EnemyVehicleMissile *v = moby->vars;

    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&moby->mat.pos, 0.5f, 8.0f, moby, 0x29, 1, 0xAE3E, 0, 2, 0);
    MOBY_StopSound__FUi(v->sound);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(21), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(4, &moby->mat.pos);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}

int EnemyVehicleMissile_CheckCollision__FP4MobyPC4VEC3f(Moby *moby, const VEC3 *dir, float length)
{
    EnemyVehicleMissile *v = moby->vars;
    CollSurfaceInfo info;
    VEC3 pos;
    Moby *found[5];
    VEC3 step;
    int section;
    float distance;
    Moby *hit = 0;
    int i, count, isMoby;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&pos, &moby->mat.pos, &section, 0);
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 5, &pos, 0.5f, 0x29, 1, 2, 1);
    for (i = 0; i < count; i++) {
        if (found[i] != v->owner) {
            if (ExpectsFriendlyFire(found[i]).value) {
                if (!HUDHELP_IsHelpShowing__Fv()) {
                    unsigned char show = Chance(0.105572812f);

                    if (show)
                        HUDHELP_showHelp__FPCciUibT3(D_L26_00235CF0, -0x181, 0xFFFFFFFF, 0, 0);
                }
                hit = found[i];
                break;
            }
        }
    }
    if (hit) {
        Explode(moby);
        return 1;
    }
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &moby->mat.pos, dir, length, 0x28, 0, 0, 1 << section)) {
        Moby *target = info.moby;

        isMoby = info.type == 2;
        if (isMoby && IsType(target, 0x8C087747)) {
            if (v->passingUnder || (v->canPassUnder && ClankHoverCar_IsOnTwoWheels__FP4Moby(info.moby))) {
                v->passingUnder = 1;
                v->canPassUnder = 0;
                Vec3AddScaled(&v->velocity, &moby->mat.at, 1.0f / 25.0f);
            } else {
                Vec3Copy(&moby->mat.pos, &info.moby->mat.pos);
                Explode(moby);
                return 1;
            }
        } else {
            if (target == v->owner || (isMoby && IsType(target, 0x3AFB994F)))
                return 0;
            Vec3Scale(&step, &moby->mat.at, distance);
            Vec3Add(&moby->mat.pos, &step);
            Explode(moby);
            return 1;
        }
    }
    return 0;
}
