/* CanActivate__22AlertFireProjectileLOS -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: its alert controller must be fully
 * alerted and the FireProjectileLOS conditions it is based on must hold.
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

typedef struct AlertFireProjectileLOS {
    char pad_00[0x18];
    AlertParams *params;        /* 0x18 */
} AlertFireProjectileLOS;

extern int CanActivate__17FireProjectileLOS(AlertFireProjectileLOS *self);

static __inline__ int CanActivateBase(AlertFireProjectileLOS *self)
{
    return CanActivate__17FireProjectileLOS(self) != 0;
}

unsigned char CanActivate__22AlertFireProjectileLOS(AlertFireProjectileLOS *self)
{
    long long canActivate = 0;

    if (self->params->alert->state == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
