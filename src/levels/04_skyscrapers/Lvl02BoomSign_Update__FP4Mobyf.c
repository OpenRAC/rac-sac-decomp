/* Lvl02BoomSign_Update__FP4Mobyf -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the level 2 boom sign: when its linked widget is
 * active, the sign explodes.
 */

struct Moby;

typedef struct BoomSignChild {
    void *widget;               /* 0x00 */
} BoomSignChild;

struct Moby {
    char pad_00[0x54];
    BoomSignChild *child;       /* 0x54 */
};

extern int GadgetBotWidgetShared_IsActive__FP4Moby(void *widget);
extern void Lvl02BoomSign_Explode__FP4Moby(struct Moby *self);

void Lvl02BoomSign_Update__FP4Mobyf(struct Moby *self, float dt)
{
    void *widget = self->child->widget;

    if (widget != 0) {
        if (GadgetBotWidgetShared_IsActive__FP4Moby(widget)) {
            Lvl02BoomSign_Explode__FP4Moby(self);
        }
    }
}
