/* CubicLaser_TroupeCreate__FP16CubicLaserTroupePC16CubicLaserConfig -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a cubic laser troupe, remembers its configuration and builds the
 * material the lasers are drawn with.
 */

typedef struct ACTOR_Type {
    unsigned int actorOffset;       /* 0x00 */
    unsigned int actorSize;         /* 0x04 */
} ACTOR_Type;

typedef struct CubicLaserConfig {
    int texture;                    /* 0x00, index of a particle texture */
    unsigned int material;          /* 0x04 */
} CubicLaserConfig;

typedef struct CubicLaserTroupe {
    char pad_00[0x1C];
    const CubicLaserConfig *config; /* 0x1C */
    unsigned int material;          /* 0x20 */
} CubicLaserTroupe;

extern const ACTOR_Type D_L05_002392A8;
extern int g_ParticleTextureHandles[];

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const ACTOR_Type *type);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void CubicLaser_TroupeCreate__FP16CubicLaserTroupePC16CubicLaserConfig(
    CubicLaserTroupe *troupe, const CubicLaserConfig *config)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, &D_L05_002392A8);
    troupe->config = config;
    troupe->material = DRAW_SetMaterialTexHandle__FUii(config->material,
                                                       g_ParticleTextureHandles[config->texture]);
}
