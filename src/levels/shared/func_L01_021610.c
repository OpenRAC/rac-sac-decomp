/* func_L01_021610 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the sound of every collision surface type.
 */

typedef struct SurfaceTypeDef {
    char pad_00[8];
    void *sound;                /* 0x08 */
    char pad_0C[4];
} SurfaceTypeDef;

extern int G_nCollisionSurfaceTypes;
extern SurfaceTypeDef *G_collisionSurfaceTypeDefs;

void func_L01_021610(void)
{
    SurfaceTypeDef *def = G_collisionSurfaceTypeDefs;
    SurfaceTypeDef *end = def + G_nCollisionSurfaceTypes;

    for (; def < end; def++)
        def->sound = 0;
}
