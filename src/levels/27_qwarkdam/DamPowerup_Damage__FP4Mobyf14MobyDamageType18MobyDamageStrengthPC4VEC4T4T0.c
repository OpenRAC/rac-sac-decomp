/* DamPowerup_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the player collect the powerup by hitting it with the right kind of
 * attack: its kind counts as gone, a sound plays and the powerup starts to vanish.
 * Returns 3 when it was collected and -1 otherwise.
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

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[8];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x29];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int D_L27_003424C8[];            /* powerup kind of each form */
extern unsigned char D_L27_003424D8[4]; /* kinds that are in the level now */

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
    float volume, float pitch, int flag, float f2, float f3, float f4);

static __inline__ int IsType(int type, int wanted)
{
    return type == wanted;
}

int DamPowerup_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source)
{
    if (source != 0 && source == g_pActivePlayer->moby && IsType(type, 2)) {
        D_L27_003424D8[D_L27_003424C8[self->form]] = 0;
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x17B5041D, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        self->mode = 3;
        self->timer = 0.0f;
        self->phase = 0;
        return 3;
    }
    return -1;
}
