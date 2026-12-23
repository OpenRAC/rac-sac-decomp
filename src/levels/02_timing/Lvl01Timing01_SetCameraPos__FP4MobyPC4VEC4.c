/* Lvl01Timing01_SetCameraPos__FP4MobyPC4VEC4 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the camera moby over a point: a fixed horizontal offset is added and
 * the height comes from the table entry of this section.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CameraOffset {
    float x, z;
} CameraOffset;

typedef struct Params {
    char pad_00[0x10];
    unsigned char section;      /* 0x10 */
} Params;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    Params *params;             /* 0x54 */
} Moby;

extern const CameraOffset D_L02_00249968;
extern const float D_L02_002499E8[];

void Lvl01Timing01_SetCameraPos__FP4MobyPC4VEC4(Moby *self, const VEC4 *target)
{
    Params *params = self->params;
    VEC3 *pos = &self->pos;

    pos->x = target->x;
    pos->z = target->z;
    pos->x += D_L02_00249968.x;
    pos->y = D_L02_002499E8[params->section];
    pos->z += D_L02_00249968.z;
}
