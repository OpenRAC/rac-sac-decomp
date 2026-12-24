/* MOBY_UpdateSoundWithOffset__FUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sound callback: moves the sound to its offset in the space of the object it follows.
 * The three locals are cleared before the call that fills them, and the flag is not read
 * afterwards; the retail code does the same.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
} Moby;

extern void SOUND_GetUserData__FUiPPvRUiT2(unsigned int handle, void **data, unsigned int *first, unsigned int *second);
extern void SOUND_SetPosition__FUiRC4VEC3(unsigned int handle, const VEC3 *pos);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

void MOBY_UpdateSoundWithOffset__FUi(unsigned int handle)
{
    VEC3 pos;
    void *moby = 0;
    unsigned int flag = 0;
    unsigned int offset = 0;

    SOUND_GetUserData__FUiPPvRUiT2(handle, &moby, &flag, &offset);
    if (moby != 0) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &((Moby *)moby)->matrix, (const VEC3 *)offset);
        SOUND_SetPosition__FUiRC4VEC3(handle, &pos);
    }
}
