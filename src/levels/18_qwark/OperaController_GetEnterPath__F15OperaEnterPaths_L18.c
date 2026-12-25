/* OperaController_GetEnterPath__F15OperaEnterPaths -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the curve that enemies follow for the given way of entering.
 */

typedef struct ControllerParams {
    char pad_00[0x14];
    void *enterPaths[14];           /* 0x14 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;       /* 0x54 */
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *instance;                 /* 0x0C */
} MobyType;

extern MobyType *D_L18_00214200;

void *OperaController_GetEnterPath__F15OperaEnterPaths(int path)
{
    return D_L18_00214200->instance->params->enterPaths[path];
}
