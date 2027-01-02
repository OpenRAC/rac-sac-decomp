/* Level06Box_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 408 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the box's hit sound; a strong blow by the player on a small resting box also
 * sends it sliding the way the player faces. The box itself never takes damage.
 * What the two sound calls return is not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Level06Box {
    char pad_000[0x1B8];
    VEC3 velocity;                  /* 0x1B8 */
    char pad_1C4[4];
    unsigned char size;             /* 0x1C8 */
    unsigned char sliding;          /* 0x1C9 */
} Level06Box;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[0x14];
    MobyType *type;                 /* 0x40 */
    char pad_44[2];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    Level06Box *box;                /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x22C];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x30];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct SoundHandle SoundHandle;

extern PLAYER *g_pActivePlayer;
extern const SoundHandle D_L16_003BC840;
extern const SoundHandle D_L16_003BC848;

extern float sqrtf(float x);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound,
    float volume, float pitch, int b, float dist, unsigned char c, int d);

/* Gives a direction on the ground plane the length asked for. */
static __inline__ void LateralSetLength(VEC3 *out, const VEC3 *in, float length)
{
    float scale = in->x * in->x + in->z * in->z;

    if (scale < 9.5367431640625e-7f)
        return;
    scale = length / sqrtf(scale);
    out->x = scale * in->x;
    out->z = scale * in->z;
}

int Level06Box_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage,
    int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *attacker)
{
    Level06Box *box = self->box;

    if (g_pActivePlayer->ground == self)
        return 0;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003BC840, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    if (box->size == 0 && self->phase == 3 && attacker != 0 && attacker->type->id == 0x9B5CFBD6 && type == 2) {
        LateralSetLength(&box->velocity, &g_pActivePlayer->moby->up, 15.0f * (1.0f / 25.0f));
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003BC848, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        box->sliding = 1;
    }
    return 0;
}
