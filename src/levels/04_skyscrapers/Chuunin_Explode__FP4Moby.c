/* Chuunin_Explode__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets off a firecracker half a unit above the enemy and plays the explosion sound.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Chuunin_Explode__FP4Moby(Moby *self)
{
    VEC3 pos;

    Copy(&pos, &self->pos);
    pos.y += 0.5f;
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &pos);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xCD7FBFA1, 0xA2678443, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
