/* CAMDRIVER_SetElevation__Ffif16CamPropertyBlend -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the camera's elevation to a new value and records that value as the
 * driver's requested elevation.
 */

typedef struct ElevationProperty {
    char pad_00[0xC];
    int priority;                   /* 0x0C */
    char pad_10[4];
    float requested;                /* 0x14 */
} ElevationProperty;

extern ElevationProperty D_L01_002D5C54;
extern void func_L01_00C528(ElevationProperty *property, float value, float time, int priority,
    int blend);

void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int priority, float time,
    int blend)
{
    func_L01_00C528(&D_L01_002D5C54, elevation, time, priority, blend);
    D_L01_002D5C54.requested = elevation;
}
