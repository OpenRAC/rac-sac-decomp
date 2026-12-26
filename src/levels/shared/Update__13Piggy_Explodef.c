/* Update__13Piggy_Explodef -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the pig up: effect, sound and damage around it, pieces of meat when the
 * gadget mod is installed, and the pig itself is removed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct PiggyData {
    char pad_00[0x64];
    int unk_64;                     /* 0x64 */
    Moby *target;                   /* 0x68 */
    int size;                       /* 0x6C */
    unsigned char scripted;         /* 0x70 */
} PiggyData;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC3 up;                        /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    PiggyData *data;                /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Piggy_Explode {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Piggy_Explode;

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern float D_L03_002D7930[];

extern int rand(void);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(const VEC3 *center, float radius, int damageId, Moby *source, PLAYER *player, unsigned int flags, int include, int exclude, int form, const VEC3 *direction, unsigned char *hit);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *out, const VEC3 *axis, float cosine, float turn);
extern int PiggyMeat_Spawn__FP4MobyPC4VEC3f13PiggyMeatType(Moby *moby, const VEC3 *velocity, float height, int type);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

#define RAND_SCALE(value, min, max) ((value) * (((max) - (min)) * (1.0f / 2147483648.0f)) + (min))

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ int RandBool(void)
{
    return rand() & 1;
}

static __inline__ void DamageAround(const VEC3 *center, float radius, int damageId, Moby *source, PLAYER *player, unsigned int flags)
{
    WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(center, radius, damageId, source, player, flags, 0x129, 0x101, 0x36, 0, 0);
}

void Update__13Piggy_Explodef(Piggy_Explode *self, float dt)
{
    Moby *moby = self->machine->moby;
    PiggyData *data = moby->data;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &moby->pos);
    DamageAround(&moby->pos, D_L03_002D7930[data->size], data->size + 0x79, moby, g_pActivePlayer, 8);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xAA2CD93E, 0xE7D50F73, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    if (GADGET_IsModInstalled__FUiUi(8, 0x14)) {
        float random = rand();
        unsigned int i;

        for (i = 0; i < 5; i++) {
            VEC3 direction;
            VEC3 velocity;
            float speedRandom = rand();
            float turnRandom = rand();
            float cosine = RAND_SCALE(random, 0.45f, 1.0f);
            float speed = RAND_SCALE(speedRandom, 0.2f, 0.3f);

            MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&direction, &moby->up, cosine, RAND_SCALE(turnRandom, -3.14159274f, 3.14159274f));
            random = turnRandom;
            Scale(&velocity, &direction, speed);
            PiggyMeat_Spawn__FP4MobyPC4VEC3f13PiggyMeatType(moby, &velocity, moby->pos.y, !RandBool());
        }
    }
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
