/* DanceRose_Explode__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the rose up: sets one of its flags, marks it as exploded, and emits the
 * firecracker, the camera shake and the sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct RoseState {
    char pad_00[0x49];
    unsigned char exploded;         /* 0x49 */
} RoseState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    RoseState *state;               /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float f0, float f1, float f2, float f3, float f4, float f5);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);

void DanceRose_Explode__FP4Moby(Moby *self)
{
    RoseState *state = self->state;
    VEC3 *pos = &self->pos;

    self->flags |= 0x20;
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(3, pos);
    state->exploded = 1;
    CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(pos, 30.0f, 30.0f, 100.0f, 8.0f, 10.0f, 2.5f);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xCC819E0D, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
