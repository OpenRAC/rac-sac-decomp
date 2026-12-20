/* Ryno_Init__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the object's record header, initialises its seven reticle slots,
 * clears the flag byte, sets the first-person gun and the weapon group mask.
 * Always returns 1.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1A30B8.c.
 */

typedef struct {
    int w0;
    int w4;
    char slots[7][0x28];
    unsigned char flag_120;
} Rec;

typedef struct {
    char pad_00[0x58];
    Rec *rec_58;
    char pad_5C[0x18];
} Moby;

extern char g_reticleDefaultParams[];
extern void *g_pActivePlayer;
extern char D_L03_002D8090[];
extern char D_L03_002D8078[];

extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type, unsigned int a, unsigned int b, const void *params);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(void *player, const void *a, const void *b, float f0, float f1, float f2, int flag);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);

int Ryno_Init__FP4Moby(Moby *self)
{
    Rec *rec;
    unsigned int i;

    rec = self->rec_58;
    rec->w0 = 0;
    rec->w4 = 0;
    for (i = 0; i < 7; i++) {
        Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(rec->slots[i], 0, 0x19, 0x1A, g_reticleDefaultParams);
    }
    rec->flag_120 = 0;
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, D_L03_002D8090, D_L03_002D8078, 0.6f, 0.4f, 20.0f, 1);
    WEAPON_GetGroupMask__FRUsUii((unsigned short *)((char *)self + 0x74), 10, -1);
    return 1;
}
