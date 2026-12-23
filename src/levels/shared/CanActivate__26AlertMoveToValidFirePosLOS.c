/* CanActivate__26AlertMoveToValidFirePosLOS -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: its alert controller must be fully
 * alerted and the MoveToValidFirePosLOS conditions it is based on must hold.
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

typedef struct AlertMoveToValidFirePosLOS {
    char pad_00[0x20];
    AlertParams *params;        /* 0x20 */
} AlertMoveToValidFirePosLOS;

extern int CanActivate__21MoveToValidFirePosLOS(AlertMoveToValidFirePosLOS *self);

static __inline__ int CanActivateBase(AlertMoveToValidFirePosLOS *self)
{
    return CanActivate__21MoveToValidFirePosLOS(self) != 0;
}

unsigned char CanActivate__26AlertMoveToValidFirePosLOS(AlertMoveToValidFirePosLOS *self)
{
    long long canActivate = 0;

    if (self->params->alert->state == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
