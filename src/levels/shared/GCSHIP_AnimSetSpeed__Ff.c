/* GCSHIP_AnimSetSpeed__Ff -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the table speed of the ship's active animation by a factor.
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

static __inline__ int IsAnimActive(const int *anim)
{
    return *anim != -1;
}

void GCSHIP_AnimSetSpeed__Ff(float scale)
{
    if (IsAnimActive(&g_gcship.anim)) {
        g_gcship.moby->anim->speed = scale * D_L24_0025C850[g_gcship.anim].speed;
    }
}
