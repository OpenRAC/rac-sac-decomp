/* Lvl01GuardProp_Attack__FP4Mobyf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack animation of the guard and keeps it attacking for the given time.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;                             /* 0x3C */
    void *type;                             /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);

void Lvl01GuardProp_Attack__FP4Mobyf(Moby *self, float time)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
    self->timer = time;
    self->mode = 5;
    self->phase = 0;
}
