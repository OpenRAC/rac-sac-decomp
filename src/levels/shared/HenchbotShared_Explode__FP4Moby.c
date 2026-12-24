/* HenchbotShared_Explode__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows a henchbot up: the firecracker effect at its position, the explosion
 * sound and the flying scrap.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void HenchbotShared_PlayExplodeSound__FP4Mobyb(Moby *moby, int alternate);
extern void HenchBits_Create__FP4Moby(Moby *moby);

void HenchbotShared_Explode__FP4Moby(Moby *self)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x16, &self->pos);
    HenchbotShared_PlayExplodeSound__FP4Mobyb(self, 0);
    HenchBits_Create__FP4Moby(self);
}
