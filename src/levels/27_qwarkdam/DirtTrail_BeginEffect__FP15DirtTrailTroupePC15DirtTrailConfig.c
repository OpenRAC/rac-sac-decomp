/* DirtTrail_BeginEffect__FP15DirtTrailTroupePC15DirtTrailConfig -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the actor troupe for a dirt trail effect and stores the config
 * pointer it was started with.
 */

struct DirtTrailConfig;

struct DirtTrailTroupe {
    char pad_00[0x4C];
    const struct DirtTrailConfig *config;   /* 0x4C */
};

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern char D_L27_00243910[];

void DirtTrail_BeginEffect__FP15DirtTrailTroupePC15DirtTrailConfig(struct DirtTrailTroupe *self, const struct DirtTrailConfig *config)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(self, D_L27_00243910);
    self->config = config;
}
