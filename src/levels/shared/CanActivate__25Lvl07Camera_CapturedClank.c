/* CanActivate__25Lvl07Camera_CapturedClank -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns nonzero when the camera's alert data reports the captured-clank state (3).
 *
 * Adapted from rac-sac-decomp src/levels/27_qwarkdam/End__7CPChase.c.
 */

struct CamMoby {
    char pad_00[0x38];
    char *target;               /* 0x38 */
};

struct CamMid {
    char pad_00[0x54];
    struct CamMoby *moby;       /* 0x54 */
};

struct CamOwner {
    char pad_00[0x10];
    struct CamMid *mid;         /* 0x10 */
};

struct CamState {
    char pad_00[0x4];
    struct CamOwner *owner;     /* 0x4 */
};

extern char *Lvl07CameraBottom_GetAlertData__FP4Moby(char *moby);

int CanActivate__25Lvl07Camera_CapturedClank(struct CamState *self)
{
    struct CamOwner *owner = self->owner;
    struct CamMid *mid = owner->mid;
    struct CamMoby *moby = mid->moby;
    char *alert = Lvl07CameraBottom_GetAlertData__FP4Moby(moby->target);

    return *(int *)(alert + 0x10) == 3;
}
