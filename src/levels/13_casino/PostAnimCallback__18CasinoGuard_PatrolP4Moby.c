/* PostAnimCallback__18CasinoGuard_PatrolP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a marker card above the guard while its path is active.
 *
 * The height of the card is stored before the offset is added, and stored again
 * afterwards. The card that the draw call returns is not used.
 */

typedef struct VEC3 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
} VEC3;

typedef struct Navigate {
    char pad_00[0x52];
    unsigned char active; /* 0x52 */
} Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;           /* 0x30 */
    char pad_3C[0x18];
    Navigate *nav;      /* 0x54 */
} Moby;

typedef struct CasinoGuard_Patrol CasinoGuard_Patrol;

extern unsigned int D_L13_003A2670;
extern void *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PostAnimCallback__18CasinoGuard_PatrolP4Moby(CasinoGuard_Patrol *self, Moby *moby)
{
    if (moby->nav->active) {
        VEC3 pos;

        Copy3(&pos, &moby->pos);
        pos.y += 2.5f;
        DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, D_L13_003A2670, 0.75f, 0.75f, 0xFFFFFFFF, 0, 0.0f);
    }
}
