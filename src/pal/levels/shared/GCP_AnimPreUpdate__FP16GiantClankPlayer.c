/* GCP_AnimPreUpdate__FP16GiantClankPlayer -- 280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Chooses the next animation entry from the timing values and applies it
 * to the Giant Clank player.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_173440.c.
 */
typedef struct GiantClankPlayer {
    char pad_000[0xBBC];
    int animState;      /* 0xBBC */
    int animCur;        /* 0xBC0 */
    float blendSpan;    /* 0xBC4 */
} GiantClankPlayer;

extern int GCP_AnimGetActive__FP16GiantClankPlayer(GiantClankPlayer *self);
extern float GCP_AnimGetTime__FP16GiantClankPlayer(GiantClankPlayer *self);
extern float GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(GiantClankPlayer *self, int anim);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *self, int anim, float a, float b);
extern int GCP_AnimIsLooping__FP16GiantClankPlayer(GiantClankPlayer *self);
extern void GCP_AnimSetActive__FP16GiantClankPlayer10GCP_AnimIDf(GiantClankPlayer *self, int anim, float t);

void GCP_AnimPreUpdate__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    int idx = GCP_AnimGetActive__FP16GiantClankPlayer(self);
    float a, b;
    int cur;

    if (idx == -1) {
        a = 0.0f;
        b = 0.0f;
    } else {
        a = GCP_AnimGetTime__FP16GiantClankPlayer(self);
        b = GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(self, idx);
    }
    cur = self->animCur;
    if (~cur) {
        float g = self->blendSpan;
        if (b - g <= a) {
            if (0.0f < g) {
                GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(self, cur, 0.0f, g);
            } else {
                if (self->animState == cur && GCP_AnimIsLooping__FP16GiantClankPlayer(self))
                    return;
                GCP_AnimSetActive__FP16GiantClankPlayer10GCP_AnimIDf(self, self->animCur, 0.0f);
            }
        }
    } else {
        if (b <= a + 1.0f / 25.0f)
            self->animState = -1;
    }
}
