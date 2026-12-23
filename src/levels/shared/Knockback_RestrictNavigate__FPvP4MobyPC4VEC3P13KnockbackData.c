/* Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a moby that is being knocked back inside its navigation area and stops it
 * at ledges and walls.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct KnockbackData {
    char pad_00[0x1C];
    float startHeight;              /* 0x1C */
} KnockbackData;

typedef struct KnockbackNavigate {
    void *navigate;                 /* 0x00 */
    float maxStep;                  /* 0x04 */
} KnockbackNavigate;

extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern float func_L01_0063E8(KnockbackData *data, VEC4 *pos, const VEC3 *previous, float maxStep);

void Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData(KnockbackNavigate *self, Moby *moby, const VEC3 *previous,
                                                                  KnockbackData *data)
{
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->navigate, &moby->pos, 0, 5);
    func_L01_0063E8(data, &moby->pos, previous, self->maxStep);
}
