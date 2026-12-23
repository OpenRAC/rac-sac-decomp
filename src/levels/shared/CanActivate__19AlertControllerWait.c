/* CanActivate__19AlertControllerWait -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: its alert controller must be fully
 * alerted and the ControllerWait conditions it is based on must hold.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CanActivate__18Doppleganger_Melee.c.
 */

typedef struct AlertController {
    char pad_00[0x10];
    int state;                  /* 0x10 */
} AlertController;

typedef struct AlertParams {
    AlertController *alert;     /* 0x00 */
} AlertParams;

typedef struct AlertControllerWait {
    char pad_00[0x18];
    AlertParams *params;        /* 0x18 */
} AlertControllerWait;

extern int CanActivate__14ControllerWait(AlertControllerWait *self);

static __inline__ int CanActivateBase(AlertControllerWait *self)
{
    return CanActivate__14ControllerWait(self) != 0;
}

unsigned char CanActivate__19AlertControllerWait(AlertControllerWait *self)
{
    long long canActivate = 0;

    if (self->params->alert->state == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
