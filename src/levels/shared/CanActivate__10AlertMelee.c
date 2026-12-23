/* CanActivate__10AlertMelee -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: its alert controller must be fully
 * alerted and the ConditionalMelee conditions it is based on must hold.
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

typedef struct AlertMelee {
    char pad_00[0x18];
    AlertParams *params;        /* 0x18 */
} AlertMelee;

extern int CanActivate__16ConditionalMelee(AlertMelee *self);

static __inline__ int CanActivateBase(AlertMelee *self)
{
    return CanActivate__16ConditionalMelee(self) != 0;
}

unsigned char CanActivate__10AlertMelee(AlertMelee *self)
{
    long long canActivate = 0;

    if (self->params->alert->state == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
