/* GCSHIP_AnimGetDuration__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the duration of the active ship animation, or zero when none is active.
 */

typedef struct GCSHIP {
    char pad_000[0x140];
    int animation;                          /* 0x140 */
} GCSHIP;

extern GCSHIP g_gcship;
extern float GCSHIP_AnimGetDuration__F10GCS_AnimID(int animation);

float GCSHIP_AnimGetDuration__Fv(void)
{
    if (g_gcship.animation != -1) {
        return GCSHIP_AnimGetDuration__F10GCS_AnimID(g_gcship.animation);
    }
    return 0.0f;
}
