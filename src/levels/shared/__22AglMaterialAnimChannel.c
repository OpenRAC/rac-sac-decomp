/* __22AglMaterialAnimChannel -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: sets an animation channel to its idle defaults.
 */

typedef struct AglMaterialAnimChannel {
    float base;                 /* 0x00 */
    float amplitude;            /* 0x04 */
    float unk_08;               /* 0x08 */
    float unk_0C;               /* 0x0C */
    float unk_10;               /* 0x10 */
    float unk_14;               /* 0x14 */
    float unk_18;               /* 0x18 */
    float unk_1C;               /* 0x1C */
    unsigned int state : 4;     /* 0x20 */
    unsigned int mode : 8;
    unsigned int unk_20_12 : 8;
    unsigned int unk_20_20 : 12;
    int unk_24;                 /* 0x24 */
    int unk_28;                 /* 0x28 */
    int unk_2C;                 /* 0x2C */
} AglMaterialAnimChannel;

AglMaterialAnimChannel *__22AglMaterialAnimChannel(AglMaterialAnimChannel *self)
{
    self->state = 0;
    self->mode = 3;
    self->unk_20_12 = 1;
    self->base = 0.0f;
    self->amplitude = 0.0f;
    self->unk_08 = 1.0f;
    self->unk_0C = 0.0f;
    self->unk_10 = 0.0f;
    self->unk_14 = 0.0f;
    self->unk_18 = 0.5f;
    self->unk_1C = 0.5f;
    self->unk_24 = 0;
    self->unk_28 = 0;
    self->unk_2C = 0;
    return self;
}
