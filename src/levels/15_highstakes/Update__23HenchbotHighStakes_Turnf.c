/* Update__23HenchbotHighStakes_Turnf -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the offset from the turn object to its target, normalises it when it
 * is long enough, and rotates the turn about Y with the normalised offset.
 *
 * Adapted from rac5-sm-decomp src/levels/18_multiplayer_03/LEVEL_18_17D9E8.c.
 */

extern int HenchbotShared_GetTurnConfig__Fv(void);
extern float sqrtf(float x);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(void *m, float *a, float *b, float *d, void *sp);

void Update__23HenchbotHighStakes_Turnf(char *self, float unused)
{
    char *node;
    char *turn;
    char *link;
    char *tgt;
    char *aux;
    int cfg;
    float *tp;
    float *tt;
    float d[3];
    float len2;
    float inv;

    node = *(char **)(self + 4);
    turn = *(char **)(node + 0x10);
    link = *(char **)(turn + 0x58);
    aux = *(char **)(turn + 0x54);
    cfg = HenchbotShared_GetTurnConfig__Fv();
    tgt = *(char **)(link + 0x54);
    tp = (float *)(tgt + 0x30);
    tt = (float *)(turn + 0x30);
    d[0] = tp[0] - tt[0];
    d[1] = tp[1] - tt[1];
    d[2] = tp[2] - tt[2];
    len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (!(len2 < 9.5367431640625e-07f)) {
        inv = 1.0f / sqrtf(len2);
        d[0] = d[0] * inv;
        d[1] = d[1] * inv;
        d[2] = d[2] * inv;
    }
    GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(turn, (float *)(aux + 8), (float *)(aux + 0xC), d, *(void **)(cfg + 8));
}
