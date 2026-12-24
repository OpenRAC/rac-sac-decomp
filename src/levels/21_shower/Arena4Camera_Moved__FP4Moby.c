/* Arena4Camera_Moved__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the position of the flying camera inside its navigation area after it moved.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
} Moby;

extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);

void Arena4Camera_Moved__FP4Moby(Moby *self)
{
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->params, &self->pos, 0, 4);
}
