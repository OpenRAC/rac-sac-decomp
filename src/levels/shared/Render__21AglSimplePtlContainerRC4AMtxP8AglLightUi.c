/* Render__21AglSimplePtlContainerRC4AMtxP8AglLightUi -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws nothing for a container of simple particles and returns zero.
 * The retail code reserves stack space for local data that no instruction uses. Its types are
 * not known; one array of the size of the frame stands for it.
 */

typedef struct AglSimplePtlContainer AglSimplePtlContainer;
typedef struct AMtx AMtx;
typedef struct AglLight AglLight;

int Render__21AglSimplePtlContainerRC4AMtxP8AglLightUi(AglSimplePtlContainer *self, const AMtx *mtx, AglLight *lights, unsigned int nLights)
{
    char unused[0x1A0];

    return 0;
}
