/* ClankVehicleHover_AutoAim__FPP4MobyiPC7MATRIX4PC30ClankVehicleHoverAutoAimConfig -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the hover vehicle's auto-aim targets from the common section, the current one
 * and the one the aim leads into, and returns the best distinct ones, at most max.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

struct VehicleSectionParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    struct VehicleSectionParams *params;    /* 0x54 */
} Moby;

typedef struct VehicleSectionParams {
    char pad_00[4];
    Moby *next;                     /* 0x04 */
    char pad_08[4];
    unsigned char id;               /* 0x0C */
} VehicleSectionParams;

typedef struct ClankVehicleHoverAutoAimConfig {
    float range;                    /* 0x00 */
} ClankVehicleHoverAutoAimConfig;

typedef struct ClankVehicleHoverAutoAimResult {
    Moby *moby;                     /* 0x00 */
    float score;                    /* 0x04 */
} ClankVehicleHoverAutoAimResult;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int ClankVehicleHoverAutoAimResultSortEntryComparator;

#define MAX_RESULTS 30

extern Moby *g_vsPCurrentSection;

extern int func_L17_0E5F40(ClankVehicleHoverAutoAimResult *results, int max, const MATRIX4 *aim,
                           const ClankVehicleHoverAutoAimConfig *config, int section);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos,
                                                                  int *section, Moby **moby);
extern void __introsort_loop__H4ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZiZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21X31_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last,
    ClankVehicleHoverAutoAimResult *type, int depth,
    ClankVehicleHoverAutoAimResultSortEntryComparator comp);
extern void __final_insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last,
    ClankVehicleHoverAutoAimResultSortEntryComparator comp);

/* Base-2 logarithm, rounded down. */
static __inline__ int Log2(int n)
{
    int k;

    for (k = 0; n != 1; n >>= 1)
        ++k;
    return k;
}

static __inline__ void SortResults(ClankVehicleHoverAutoAimResult *first,
                                   ClankVehicleHoverAutoAimResult *last)
{
    if (first != last) {
        __introsort_loop__H4ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZiZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21X31_v(
            first, last, 0, Log2(last - first) * 2, 0);
        __final_insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(
            first, last, 0);
    }
}

static __inline__ void ScaleVector(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddVector(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void SubtractVector(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

int ClankVehicleHover_AutoAim__FPP4MobyiPC7MATRIX4PC30ClankVehicleHoverAutoAimConfig(
    Moby **out, int max, const MATRIX4 *aim, const ClankVehicleHoverAutoAimConfig *config)
{
    ClankVehicleHoverAutoAimResult results[MAX_RESULTS];
    int section = 0;
    int count;
    int found;
    int i;
    int j;

    count = func_L17_0E5F40(results, MAX_RESULTS, aim, config, section);
    if (count < MAX_RESULTS) {
        VehicleSectionParams *current = g_vsPCurrentSection->params;
        VEC3 offset;
        VEC3 target;
        VEC3 hit;

        section = current->id;
        count += func_L17_0E5F40(&results[count], MAX_RESULTS - count, aim, config, section);
        ScaleVector(&offset, (const VEC3 *)&aim->row[2], config->range);
        AddVector(&target, (const VEC3 *)&aim->row[3], &offset);
        if (count < MAX_RESULTS
            && VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&hit, &target, &section, 0)
            && current->next != 0 && current->next->params->id == section) {
            MATRIX4 shifted;

            SubtractVector(&hit, &hit, &offset);
            shifted.row[2].x = aim->row[2].x;
            shifted.row[2].y = aim->row[2].y;
            shifted.row[2].z = aim->row[2].z;
            shifted.row[2].w = aim->row[2].w;
            shifted.row[0].x = aim->row[0].x;
            shifted.row[0].y = aim->row[0].y;
            shifted.row[0].z = aim->row[0].z;
            shifted.row[0].w = aim->row[0].w;
            shifted.row[1].x = aim->row[1].x;
            shifted.row[1].y = aim->row[1].y;
            shifted.row[1].z = aim->row[1].z;
            shifted.row[1].w = aim->row[1].w;
            shifted.row[3].w = aim->row[3].w;
            shifted.row[3].x = hit.x;
            shifted.row[3].y = hit.y;
            shifted.row[3].z = hit.z;
            count += func_L17_0E5F40(&results[count], MAX_RESULTS - count, &shifted, config,
                                     section);
        }
    }

    if (count > max)
        SortResults(results, results + count);

    found = 0;
    for (i = 0; i < count; i++) {
        for (j = 0; j < found; j++) {
            if (out[j] == results[i].moby)
                goto next;
        }
        out[found++] = results[i].moby;
        if (max == found)
            break;
    next:;
    }
    return found;
}
