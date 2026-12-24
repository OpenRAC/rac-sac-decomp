/* CalcUVTrans__15AglMaterialAnimR5AVec4 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the texture offset of an animated material from its two scroll
 * channels, stepping through the columns of a flip book when it is one.
 */

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct AglMaterialAnimChannel {
    char pad_00[4];
    float steps;                            /* 0x04 */
    char pad_08[0x1C];
    float value;                            /* 0x24 */
    char pad_28[8];
} AglMaterialAnimChannel;

typedef struct AglMaterialAnim {
    int frame;                              /* 0x00 */
    unsigned char flipBook;                 /* 0x04 */
    AglMaterialAnimChannel channels[3];     /* 0x08 */
} AglMaterialAnim;

static __inline__ float GetValue(const AglMaterialAnimChannel *self)
{
    float value;

    if (self->steps == 0.0f) {
        value = self->value;
    } else {
        float step = (float)(int)(self->value * self->steps);

        value = step / self->steps;
    }
    return value;
}

static __inline__ float GetColumn(const AglMaterialAnimChannel *row, float columns)
{
    float t = row->value * row->steps;
    float column;

    t -= (float)(int)t;
    column = (float)(int)(t * columns);
    return column / columns;
}

void CalcUVTrans__15AglMaterialAnimR5AVec4(AglMaterialAnim *self, AVec4 *out)
{
    float u = GetValue(&self->channels[0]);
    float v = GetValue(&self->channels[1]);

    if (self->flipBook) {
        u = GetColumn(&self->channels[1], self->channels[0].steps);
    }
    out->x = u;
    out->y = v;
}
