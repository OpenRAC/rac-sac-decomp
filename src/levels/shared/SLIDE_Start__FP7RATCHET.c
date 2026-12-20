/* SLIDE_Start__FP7RATCHET -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the ratchet's slide: blends the moby into its slide animation, zeroes
 * the slide timer record and the ratchet's slide velocity words, sets the next
 * weapon and plays the slide sound.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_051808.c.
 */

typedef struct Moby Moby;

extern char D_L03_003DDE38[];
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float speed);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(char *self, unsigned int next);
extern void SLIDE_StartSound__FP7RATCHET(char *self);

void SLIDE_Start__FP7RATCHET(char *self)
{
    char *slide = D_L03_003DDE38;
    char *info;

    info = *(char **)(*(char **)(slide + 0x2C) + 0x54);
    *(unsigned short *)(self + 0xABA) = 1;
    *(int *)(self + 0x3BC) = 0x22;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(*(Moby **)(self + 0x260), 0x22, 0.4f, 0, 1, 0.0f);
    *(float *)(slide + 0x14) = 0.0f;
    *(float *)(slide + 0x18) = 0.0f;
    *(float *)(slide + 0x1C) = 0.0f;
    *(int *)(slide + 0x10) = 0;
    *(float *)(slide + 0x34) = *(float *)(info + 0x20);
    *(float *)(slide + 0x28) = 0.0f;
    *(float *)(slide + 0x24) = 0.0f;
    *(float *)(slide + 0x20) = 0.0f;
    *(float *)(self + 0x120) = 0.0f;
    *(float *)(self + 0x11C) = 0.0f;
    *(float *)(self + 0x118) = 0.0f;
    WEAPON_SetNextWeapon__FP6PLAYERUi(self, 1);
    SLIDE_StartSound__FP7RATCHET(self);
}
