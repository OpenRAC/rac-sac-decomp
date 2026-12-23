/* Countess_UpdateHair__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the lowest draw flag of the countess while the time of her animation
 * lies in the range listed for it.
 */

typedef struct Moby {
    char pad_00[0x74];
    unsigned short drawFlags;        /* 0x74 */
} Moby;

typedef struct HairFrames {
    float start;                     /* 0x00 */
    float end;                       /* 0x04 */
} HairFrames;

extern HairFrames g_c_hair_frames[];

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

void Countess_UpdateHair__FP4Moby(Moby *moby)
{
    int anim = MOBY_GetMobyAnim__FPC4Moby(moby);
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (time >= g_c_hair_frames[anim].start && time <= g_c_hair_frames[anim].end) {
        moby->drawFlags &= ~1;
    }
}
