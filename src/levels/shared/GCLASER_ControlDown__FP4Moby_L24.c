/* GCLASER_ControlDown__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the laser's control flag, and applies fire damage when the object
 * is in mode 2.
 */

struct GCLaserData {
    unsigned char pad_00[0x2C];
    unsigned char control_flag;         /* 0x2C */
};

struct Moby {
    unsigned char pad_00[0x45];
    unsigned char mode;                 /* 0x45 */
    unsigned char pad_46[0x12];
    struct GCLaserData *data;           /* 0x58 */
};

extern void GCLASER_DoFireDamage__FP4Moby(struct Moby *self);

void GCLASER_ControlDown__FP4Moby(struct Moby *self)
{
    struct GCLaserData *data = self->data;

    data->control_flag = 1;
    if (self->mode == 2) {
        GCLASER_DoFireDamage__FP4Moby(self);
    }
}
