/* Lvl03Plant_Activate__FP4Mobyb -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Wakes the plant: blends into its first animation, slows the animation
 * down when asked to, and enters mode 1.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x1];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0x18];
    int flags;                  /* 0x64 */
    char pad_68[0x8];
    float timer;                /* 0x70 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void Lvl03Plant_Activate__FP4Mobyb(Moby *self, int slow)
{
    if (!(self->flags & 0x10) || self->mode != 0) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
        if (slow) {
            self->anim->speed = 0.7f;
        }
        self->timer = 0.0f;
        self->mode = 1;
        self->phase = 0;
        self->flags &= ~0x10;
    }
}
