/* Amoeboid_Explode__FP4Moby -- 1008 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts an amoeboid. A burning one hurts everything near it but its own kind
 * and goes up in fire; any other just splashes.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct GooSplashConfig { int data[6]; } GooSplashConfig;

struct Moby;

typedef int (*DamageFunc)(struct Moby *moby, float damage, int type, int strength, const VEC4 *pos,
                          const VEC4 *dir, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc onDamage;    /* 0x20 */
    char pad_24[0xC];
    unsigned int id;        /* 0x30 */
} MobyType;

typedef struct AmoeboidParams {
    char pad_00[0x51];
    unsigned char burning;  /* 0x51 */
} AmoeboidParams;

typedef struct Moby {
    VEC4 left;              /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 at;                /* 0x20 */
    VEC4 pos;               /* 0x30 */
    MobyType *type;         /* 0x40 */
    char pad_44[0x10];
    AmoeboidParams *params; /* 0x54 */
} Moby;

extern int G_levelId;
extern const SoundHandle D_L16_003B74C8;
extern const GooSplashConfig D_L16_002B70D8;
extern const GooSplashConfig D_L16_002B70C0;
extern const char D_L16_002B2BC8[]; /* "ht_amoeboid_explode" */

extern float sqrtf(float x);
extern int rand(void);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC4 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC4 *pos);
extern void Amoeboid_FireExplode__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(Moby *matrix, const GooSplashConfig *config);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

#define AMOEBOID 0xD1054DAD
#define AMOEBOID_SMALL 0xFD30C5D1
#define EXPLOSION 0xA8842807
#define ATTACK_DAMAGE() ENEMYSTATS_GetAttackDamage__FUiUiUib(AMOEBOID, EXPLOSION, G_levelId, GLOBALVARS_IsInReplayMode__Fv())
#define ATTACK_TYPE() ENEMYSTATS_GetAttackType__FUiUiUib(AMOEBOID, EXPLOSION, G_levelId, GLOBALVARS_IsInReplayMode__Fv())
#define ATTACK_STRENGTH() ENEMYSTATS_GetAttackStrength__FUiUiUib(AMOEBOID, EXPLOSION, G_levelId, GLOBALVARS_IsInReplayMode__Fv())
#define SHOW_HELP(text, id)                                       \
    do {                                                          \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ void Copy(VEC4 *out, const VEC4 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Add(VEC4 *out, const VEC4 *v) { out->x += v->x; out->y += v->y; out->z += v->z; }

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.65661287e-10f);
}

void Amoeboid_Explode__FP4Moby(Moby *self)
{
    if (self->params->burning) {
        Moby *found[12];
        int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 12, &self->pos, 2.0f, 0x29, 1, 0xAE3E, 1);
        VEC4 vector;
        VEC4 pos;

        {
            int i;

            for (i = 0; i < count; i++) {
                if (found[i]->type->id != AMOEBOID && found[i]->type->id != AMOEBOID_SMALL && found[i]->type->onDamage != 0) {
                    Subtract(&vector, &found[i]->pos, &self->pos);
                    Normalize(&vector);
                    found[i]->type->onDamage(found[i], ATTACK_DAMAGE(), ATTACK_TYPE(), ATTACK_STRENGTH(), &self->pos, &vector, self);
                }
            }
        }

        Copy(&vector, &self->pos);
        vector.y += 0.6f;
        {
            int i;

            for (i = 0; i < 3; i++) {
                float width;

                pos.y = 0.0f;
                pos.z = RandomRange(-2.0f, 2.0f);
                width = sqrtf(4.0f - pos.z * pos.z);
                pos.x = RandomRange(-width, width);
                Add(&pos, &vector);
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &pos);
                Amoeboid_FireExplode__FP4Moby(self);
            }
        }
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B74C8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(self, &D_L16_002B70D8);
        SHOW_HELP(D_L16_002B2BC8, -0x165);
    } else {
        GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(self, &D_L16_002B70C0);
    }
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
