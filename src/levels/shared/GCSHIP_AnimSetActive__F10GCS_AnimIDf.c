/* GCSHIP_AnimSetActive__F10GCS_AnimIDf -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Snaps the ship to an animation and takes over that animation's speed and
 * its two other settings from the table.
 */

typedef struct {
    char pad_00[0x10];
    float speed;            /* 0x10 */
} ANIM_State;

typedef struct Moby {
    char pad_00[0x48];
    ANIM_State *anim;       /* 0x48 */
} Moby;

typedef struct {
    float speed;            /* 0x00 */
    int unk_04;             /* 0x04 */
    float unk_08;           /* 0x08 */
} GCSHIP_AnimInfo;

typedef struct {
    Moby *moby;             /* 0x000 */
    char pad_004[0x13C];
    int anim;               /* 0x140 */
    int unk_144;            /* 0x144 */
    float unk_148;          /* 0x148 */
} GCSHIP;

extern GCSHIP g_gcship;
extern const GCSHIP_AnimInfo D_L24_0025C850[];

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

void GCSHIP_AnimSetActive__F10GCS_AnimIDf(int anim, float time)
{
    MOBY_SnapMobyAnim__FP4MobyUif(g_gcship.moby, anim, time);
    g_gcship.anim = anim;
    g_gcship.moby->anim->speed = D_L24_0025C850[anim].speed;
    g_gcship.unk_144 = D_L24_0025C850[anim].unk_04;
    g_gcship.unk_148 = D_L24_0025C850[anim].unk_08;
}
