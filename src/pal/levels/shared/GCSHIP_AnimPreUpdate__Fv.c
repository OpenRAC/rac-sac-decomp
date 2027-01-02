/* GCSHIP_AnimPreUpdate__Fv -- 288 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the follow-up animation when the active one is about to end, or
 * leaves the ship without an active animation if there is none.
 */

typedef struct GCSHIP {
    void *moby;      /* 0x000 */
    char pad_004[0x13C];
    int activeAnim;  /* 0x140 */
    int nextAnim;    /* 0x144 */
    float blendTime; /* 0x148 */
} GCSHIP;

extern GCSHIP g_gcship;
extern int GCSHIP_AnimGetActive__Fv(void);
extern float GCSHIP_AnimGetTime__Fv(void);
extern float GCSHIP_AnimGetDuration__F10GCS_AnimID(int anim);
extern int GCSHIP_AnimIsLooping__Fv(void);
extern void GCSHIP_AnimBlendActive__F10GCS_AnimIDff(int anim, float start, float blend);
extern void GCSHIP_AnimSetActive__F10GCS_AnimIDf(int anim, float start);

static __inline__ int IsValidAnim(const int *anim)
{
    return *anim != -1;
}

void GCSHIP_AnimPreUpdate__Fv(void)
{
    int anim = GCSHIP_AnimGetActive__Fv();
    float time;
    float duration;

    if (anim == -1) {
        time = duration = 0.0f;
    } else {
        time = GCSHIP_AnimGetTime__Fv();
        duration = GCSHIP_AnimGetDuration__F10GCS_AnimID(anim);
    }

    if (IsValidAnim(&g_gcship.nextAnim)) {
        if (time + 1.0f / 25.0f >= duration - g_gcship.blendTime) {
            if (g_gcship.blendTime > 0.0f) {
                GCSHIP_AnimBlendActive__F10GCS_AnimIDff(g_gcship.nextAnim, 0.0f, g_gcship.blendTime);
            } else if (g_gcship.activeAnim != g_gcship.nextAnim || !GCSHIP_AnimIsLooping__Fv()) {
                GCSHIP_AnimSetActive__F10GCS_AnimIDf(g_gcship.nextAnim, 0.0f);
            }
        }
    } else if (time + 1.0f / 25.0f >= duration) {
        g_gcship.activeAnim = -1;
    }
}
