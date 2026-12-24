/* ButtonWallMounted_SetButtonPressCutSceneParams__FP4MobyPC4VEC3fff -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a position into the button's cutscene parameter block and stores
 * three float parameters after it.
 *
 * Adapted from rac-sac-decomp src/levels/30_boss/KlunkGadgetbot_Setup__FP4MobyPC4VEC3_L30.c.
 */

struct Vec3 {
    float x, y, z;
};

struct ButtonData {
    unsigned char pad_00[0x4];
    struct Vec3 pos;            /* 0x04 */
    float fixed_one;            /* 0x10 */
    float param_a;              /* 0x14 */
    float param_b;              /* 0x18 */
    float param_c;              /* 0x1C */
};

struct Moby {
    unsigned char pad_00[0x58];
    struct ButtonData *data;    /* 0x58 */
};

static __inline__ void CopyVec3(struct Vec3 *out, const struct Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ButtonWallMounted_SetButtonPressCutSceneParams__FP4MobyPC4VEC3fff(struct Moby *self, const struct Vec3 *pos, float a, float b, float c)
{
    struct ButtonData *data = self->data;

    if (pos != 0) {
        CopyVec3(&data->pos, pos);
        data->fixed_one = 1.0f;
    }
    data->param_a = a;
    data->param_b = b;
    data->param_c = c;
}
