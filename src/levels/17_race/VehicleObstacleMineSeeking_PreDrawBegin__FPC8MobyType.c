/* VehicleObstacleMineSeeking_PreDrawBegin__FPC8MobyType -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glow cards of every visible mine that lies in one of the track sections
 * being rendered.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x58];
    VEC3 *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x13];
    unsigned char section;      /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    int numMobys;               /* 0x3C */
} MobyType;

extern int VehicleSection_GetRenderingSections__FPi(int *sections);
extern void VehicleObstacleMineShared_RenderCards__FPC4MobyPC4VEC3Ui(const Moby *moby, const VEC3 *points, unsigned int color);

void VehicleObstacleMineSeeking_PreDrawBegin__FPC8MobyType(const MobyType *type)
{
    int sections[4];
    int count = VehicleSection_GetRenderingSections__FPi(sections);
    Moby *moby = type->mobys;
    Moby *end = moby + type->numMobys;

    for (; moby != end; moby++) {
        int listed = 0;
        int i;

        for (i = 0; i < count; i++) {
            if (sections[i] == moby->section) {
                listed = 1;
                break;
            }
        }
        if (listed && !((moby->flags >> 3) & 1)) {
            VehicleObstacleMineShared_RenderCards__FPC4MobyPC4VEC3Ui(moby, moby->state, 0xFF0000FF);
        }
    }
}
