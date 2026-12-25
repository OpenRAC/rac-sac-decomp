/* GadgetBotWidgetGroup_Update__FP4Mobyf -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the active widgets of the group and combines them as its mode asks:
 * all, none, any or not all. A one-shot group is destroyed once it is active.
 */

typedef struct Moby Moby;

typedef struct GroupParams {
    Moby *widgets[15];          /* 0x00 */
    unsigned char oneShot;      /* 0x3C */
} GroupParams;

typedef struct GroupState {
    int active;                 /* 0x00 */
} GroupState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char numWidgets;   /* 0x46 */
    char pad_47[0xD];
    GroupParams *params;        /* 0x54 */
    GroupState *state;          /* 0x58 */
};

extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void GadgetBotWidgetGroup_Update__FP4Mobyf(Moby *self, float dt)
{
    GroupParams *params = self->params;
    GroupState *state = self->state;
    unsigned int numActive = 0;
    unsigned int i;

    for (i = 0; i < self->numWidgets; i++) {
        if (GadgetBotWidgetShared_IsActive__FP4Moby(params->widgets[i])) {
            numActive++;
        }
    }
    if (self->mode == 0) {
        state->active = numActive == self->numWidgets;
    } else if (self->mode == 1) {
        state->active = numActive == 0;
    } else if (self->mode == 2) {
        state->active = numActive != 0;
    } else if (self->mode == 3) {
        state->active = numActive != self->numWidgets;
    }
    if (params->oneShot && GadgetBotWidgetShared_IsActive__FP4Moby(self)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
