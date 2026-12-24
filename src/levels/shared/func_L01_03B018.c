/* func_L01_03B018 -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the pair of level-up bolts of one slot, resetting both line groups
 * first when asked. The start point lies 1.75 units from an anchor at a
 * random angle, the end point 2 units above the anchor, and the number of
 * segments and the size are drawn at random.
 * The retail code really multiplies the turned axis by zero and adds it to the
 * anchor for the end point.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02C6B0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char data[0x60];
} Line_Group;

typedef struct {
    char data[0x18];
} LevelUpBolt_Params;

typedef struct {
    Line_Group outer[16];
    Line_Group inner[16];
    VEC3 end[16];
    VEC3 start[16];
} LevelUpData;

extern LevelUpData g_levelupData;
extern VEC3 D_L01_00254110;
extern LevelUpBolt_Params D_L01_002943F0[];
extern LevelUpBolt_Params D_L01_002943D8;
extern int D_L01_00254100;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void LevelUpBolt_Start__FP10Line_GroupiP4VEC3T2UifPC18LevelUpBolt_Params(Line_Group *lines, int texture, VEC3 *end, VEC3 *start, unsigned int segments, float size, const LevelUpBolt_Params *params);

static __inline__ float RandUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandRange(float lo, float range)
{
    return RandUnit() * range + lo;
}

static __inline__ int RandInt(int lo, int n)
{
    return rand() % n + lo;
}

static __inline__ void MulAdd(VEC3 *d, VEC3 *a, VEC3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

void func_L01_03B018(int index, int kind, int reset)
{
    VEC3 axis;
    float angle;
    float x;
    float size;
    unsigned int segments;

    if (reset) {
        Line_Stop__FP10Line_Group(&g_levelupData.outer[index]);
        Line_Stop__FP10Line_Group(&g_levelupData.inner[index]);
    }
    angle = 2.0f * RandUnit() * 3.14159274f;
    axis.x = cosf(angle);
    axis.y = sinf(angle);
    axis.z = 0.0f;
    MulAdd(&g_levelupData.start[index], &D_L01_00254110, &axis, 1.75f);
    x = axis.x;
    axis.x = axis.y;
    axis.y = -x;
    MulAdd(&g_levelupData.end[index], &D_L01_00254110, &axis, 0.0f);
    g_levelupData.end[index].z += 2.0f;
    segments = RandInt(15, 15);
    size = RandRange(0.05f, 0.2f);
    LevelUpBolt_Start__FP10Line_GroupiP4VEC3T2UifPC18LevelUpBolt_Params(&g_levelupData.outer[index], D_L01_00254100, &g_levelupData.end[index], &g_levelupData.start[index], segments, size, &D_L01_002943F0[kind]);
    LevelUpBolt_Start__FP10Line_GroupiP4VEC3T2UifPC18LevelUpBolt_Params(&g_levelupData.inner[index], D_L01_00254100, &g_levelupData.end[index], &g_levelupData.start[index], segments, size, &D_L01_002943D8);
}
