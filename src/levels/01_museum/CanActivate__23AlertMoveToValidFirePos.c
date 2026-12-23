/* CanActivate__23AlertMoveToValidFirePos -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: its alert controller must be fully
 * alerted and the MoveToValidFirePos conditions it is based on must hold.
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

typedef struct AlertMoveToValidFirePos {
    char pad_00[0x28];
    AlertParams *params;        /* 0x28 */
} AlertMoveToValidFirePos;

extern int CanActivate__18MoveToValidFirePos(AlertMoveToValidFirePos *self);

static __inline__ int CanActivateBase(AlertMoveToValidFirePos *self)
{
    return CanActivate__18MoveToValidFirePos(self) != 0;
}

unsigned char CanActivate__23AlertMoveToValidFirePos(AlertMoveToValidFirePos *self)
{
    long long canActivate = 0;

    if (self->params->alert->state == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
