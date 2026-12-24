/* MOBY_UpdateSound__FUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sound callback: moves the sound to the position of the object it follows.
 * The three locals are cleared before the call that fills them, and the flag and the number
 * are not read afterwards; the retail code does the same.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

extern void SOUND_GetUserData__FUiPPvRUiT2(unsigned int handle, void **data, unsigned int *first, unsigned int *second);
extern void SOUND_SetPosition__FUiRC4VEC3(unsigned int handle, const VEC3 *pos);
extern void MOBY_GetMobyPos__FPC4MobyP4VEC3(const Moby *moby, VEC3 *pos);

void MOBY_UpdateSound__FUi(unsigned int handle)
{
    VEC3 pos;
    void *moby = 0;
    unsigned int flag = 0;
    unsigned int number = 0;

    SOUND_GetUserData__FUiPPvRUiT2(handle, &moby, &flag, &number);
    if (moby != 0) {
        MOBY_GetMobyPos__FPC4MobyP4VEC3(moby, &pos);
        SOUND_SetPosition__FUiRC4VEC3(handle, &pos);
    }
}
