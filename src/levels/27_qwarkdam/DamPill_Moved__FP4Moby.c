/* DamPill_Moved__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the pill's navigation where the pill is now.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    struct Navigate *state;         /* 0x58 */
} Moby;

extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(struct Navigate *navigate, VEC4 *position);

void DamPill_Moved__FP4Moby(Moby *self)
{
    Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(self->state, &self->pos);
}
