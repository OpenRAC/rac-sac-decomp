/* Arena5Controller_UpdateEntryCam__Fv -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the focus timer runs, keeps the camera's secondary target on the
 * focus point and counts the timer down.
 *
 * As in the retail code, the offset from the player to the focus point is
 * computed and stored but never read.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

extern float D_L25_00299788;
extern PLAYER *g_pActivePlayer;
extern VEC3 D_L25_003E1AE8;
extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);

static __inline__ void VEC3_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Arena5Controller_UpdateEntryCam__Fv(void)
{
    VEC3 offset;

    if (D_L25_00299788 >= 0.0f) {
        VEC3_Sub(&offset, &D_L25_003E1AE8, &g_pActivePlayer->pos);
        CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&D_L25_003E1AE8, 0.0f, -CAMERA_GetFov__Fv(), 0);
        D_L25_00299788 -= 1.0f;
    }
}
