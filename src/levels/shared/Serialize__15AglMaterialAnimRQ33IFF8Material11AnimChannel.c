/* Serialize__15AglMaterialAnimRQ33IFF8Material11AnimChannel -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads one channel of a material animation from its file record, then drops the
 * first channel when the second one covers it.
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

typedef struct AnimChannelData {
    float values[6];            /* 0x00 */
    float unk_18;               /* 0x18 */
    float unk_1C;               /* 0x1C */
    unsigned char mode;         /* 0x20 */
    unsigned char target;       /* 0x21 */
} AnimChannelData;

extern void Serialize__22AglMaterialAnimChannelffffffQ222AglMaterialAnimChannel5EModeff(
    AglMaterialAnimChannel *self, float base, float amplitude, float c, float d, float e, float f,
    unsigned int mode, float g, float h);

static __inline__ int IsEnabled(const AglMaterialAnimChannel *self)
{
    return self->mode != 3;
}

void Serialize__15AglMaterialAnimRQ33IFF8Material11AnimChannel(AglMaterialAnim *self, const AnimChannelData *data)
{
    AglMaterialAnimChannel *first;

    switch (data->target) {
    case 0:
        Serialize__22AglMaterialAnimChannelffffffQ222AglMaterialAnimChannel5EModeff(&self->channels[0],
            data->values[0], data->values[1], data->values[2], data->values[3], data->values[4], data->values[5],
            data->mode, 0.0f, 0.0f);
        break;
    case 1:
        Serialize__22AglMaterialAnimChannelffffffQ222AglMaterialAnimChannel5EModeff(&self->channels[1],
            data->values[0], data->values[1], data->values[2], data->values[3], data->values[4], data->values[5],
            data->mode, 0.0f, 0.0f);
        break;
    case 2:
        Serialize__22AglMaterialAnimChannelffffffQ222AglMaterialAnimChannel5EModeff(&self->channels[2],
            data->values[0], data->values[1], data->values[2], data->values[3], data->values[4], data->values[5],
            data->mode, data->unk_18, data->unk_1C);
        break;
    }

    first = &self->channels[0];
    if (IsEnabled(first)) {
        AglMaterialAnimChannel *second = &self->channels[1];

        if (IsEnabled(second) && first->amplitude > 0.0f && second->amplitude > 0.0f && first->base > second->base) {
            self->unk_04 = 1;
            first->mode = 3;
        }
    }
}
