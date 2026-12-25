/* VehicleSection_ClampCameraPosition__FP4VEC3 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the camera between the left and right edges of the current section.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VehicleSectionParams {
    char pad_00[0x14];
    float halfWidth; /* 0x14 */
} VehicleSectionParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x18];
    VehicleSectionParams *params; /* 0x54 */
} Moby;

extern Moby *g_vsPCurrentSection;

static __inline__ void GetEdges(float *low, float *high, const float *center, float halfSize)
{
    *low = *center - halfSize;
    *high = *center + halfSize;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

void VehicleSection_ClampCameraPosition__FP4VEC3(VEC3 *pos)
{
    Moby *section = g_vsPCurrentSection;
    float halfWidth = section->params->halfWidth;
    float left;
    float right;

    GetEdges(&left, &right, &section->pos.x, halfWidth);

    pos->x = *Clamp(&pos->x, &left, &right);
}
