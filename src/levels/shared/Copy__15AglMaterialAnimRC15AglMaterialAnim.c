/* Copy__15AglMaterialAnimRC15AglMaterialAnim -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the frame, the flag and the three channels of another material animation.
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

typedef struct AglMaterialAnim {
    int frame;                  /* 0x00 */
    unsigned char unk_04;       /* 0x04 */
    AglMaterialAnimChannel channels[3]; /* 0x08 */
} AglMaterialAnim;

extern void Copy__22AglMaterialAnimChannelRC22AglMaterialAnimChannel(AglMaterialAnimChannel *self, const AglMaterialAnimChannel *other);

void Copy__15AglMaterialAnimRC15AglMaterialAnim(AglMaterialAnim *self, const AglMaterialAnim *other)
{
    unsigned int i;

    self->frame = other->frame;
    self->unk_04 = other->unk_04;
    for (i = 0; i < 3; i++)
        Copy__22AglMaterialAnimChannelRC22AglMaterialAnimChannel(&self->channels[i], &other->channels[i]);
}
