/* End__27StaticMidge_IdlePersonality -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and frees the electric effect attached to the personality when one is set.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_196DA0.c.
 */

struct Electric_Data;

struct StaticMidge_IdlePersonality {
    char pad00[0x1C];
    struct Electric_Data *electric; /* 0x1C */
};

extern void Electric_Stop__FP13Electric_Data(struct Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);

void End__27StaticMidge_IdlePersonality(struct StaticMidge_IdlePersonality *self)
{
    if (self->electric != 0) {
        Electric_Stop__FP13Electric_Data(self->electric);
        Electric_FreePooledData__FP13Electric_Data(self->electric);
    }
}
