/* Vaporize__25ArenaSpiderbotShotContentP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the burst of a spiderbot shot, reports a miss to the spiderbot that
 * fired it when that one is still alive, and destroys the shot.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct ArenaSpiderbotShotContent {
    Moby *shooter;                  /* 0x00 */
    char pad_04[0x80];
    unsigned char field_84;         /* 0x84 */
} ArenaSpiderbotShotContent;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void ArenaSpiderBot_ModAccuracy__FP4MobyUib(Moby *moby, unsigned int which, int hit);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Vaporize__25ArenaSpiderbotShotContentP4Moby(ArenaSpiderbotShotContent *self, Moby *moby)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(9, &moby->pos);
    if (self->shooter != 0 && (self->shooter->flags & 1)) {
        ArenaSpiderBot_ModAccuracy__FP4MobyUib(self->shooter, self->field_84 != 0, 0);
    }
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
