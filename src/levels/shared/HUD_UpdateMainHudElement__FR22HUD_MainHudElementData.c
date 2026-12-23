/* HUD_UpdateMainHudElement__FR22HUD_MainHudElementData -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the state of a main HUD element: a requested state is turned into the
 * state to enter, and the current one counts its timer down or fades the
 * element in or out.
 */

/* The state of a main HUD element, the request made of it and its fade. */
typedef struct HUD_MainHudElementData {
    unsigned int state;                     /* 0x00 */
    unsigned int savedState;                /* 0x04 */
    unsigned int request;                   /* 0x08 */
    unsigned int nextState;                 /* 0x0C */
    int field_10;                           /* 0x10 */
    unsigned short field_14;                /* 0x14 */
    unsigned short field_16;                /* 0x16 */
    unsigned int color;                     /* 0x18 */
    short offset;                           /* 0x1C */
    int timer;                              /* 0x20 */
    float speedIn;                          /* 0x24 */
    float speedOut;                         /* 0x28 */
    float fade;                             /* 0x2C */
    unsigned short range;                   /* 0x30 */
} HUD_MainHudElementData;

extern void HUD_SetDefaults__FR22HUD_MainHudElementData(HUD_MainHudElementData *self);

void HUD_UpdateMainHudElement__FR22HUD_MainHudElementData(HUD_MainHudElementData *self)
{
    switch (self->request) {
    case 0:
    case 1:
        break;
    case 2:
        if (self->field_10 == 0) {
            if (self->state == 4) {
                self->fade = 0.0f;
            }
            self->nextState = 3;
        } else {
            self->nextState = 6;
        }
        break;
    case 6:
        self->nextState = 4;
        break;
    case 4:
        self->nextState = 5;
        break;
    case 9:
        self->nextState = self->savedState;
        break;
    case 8:
        self->savedState = self->state;
        break;
    default:
        self->nextState = self->request;
        break;
    }
    self->request = 0;
    self->state = self->nextState;

    switch (self->state) {
    case 0:
        self->nextState = 1;
        break;
    case 1:
    case 10:
        HUD_SetDefaults__FR22HUD_MainHudElementData(self);
        self->nextState = 4;
        break;
    case 2:
        if (--self->timer < 0) {
            self->nextState = 5;
            self->fade = 1.0f;
        }
        break;
    case 3:
    case 5:
        self->fade += self->state == 3 ? self->speedIn : self->speedOut;
        if (self->fade > 1.0f || self->fade < 0.0f) {
            if (self->state == 3) {
                self->nextState = 2;
            } else {
                self->nextState = 4;
            }
        } else {
            self->offset = self->range * self->fade;
        }
        break;
    }
    if (self->field_10 != 0) {
        self->field_10 = 0;
    }
}
