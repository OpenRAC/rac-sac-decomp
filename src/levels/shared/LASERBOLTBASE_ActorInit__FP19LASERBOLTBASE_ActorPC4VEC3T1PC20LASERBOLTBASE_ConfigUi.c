/* LASERBOLTBASE_ActorInit__FP19LASERBOLTBASE_ActorPC4VEC3T1PC20LASERBOLTBASE_ConfigUi -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up one bolt from a position, a second vector and its configuration.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct LASERBOLTBASE_Config {
    char pad_00[0x68];
    float unk_68;                           /* 0x68 */
} LASERBOLTBASE_Config;

typedef struct LASERBOLTBASE_Actor {
    int unk_00;                             /* 0x00 */
    float unk_04;                           /* 0x04 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    VEC3 pos;                               /* 0x10 */
    VEC3 unk_1C;                            /* 0x1C */
    int unk_28;                             /* 0x28 */
    int unk_2C;                             /* 0x2C */
    unsigned int unk_30;                    /* 0x30 */
} LASERBOLTBASE_Actor;

extern int func_L01_124DE0(const LASERBOLTBASE_Config *config, int index, const VEC3 *pos);

void LASERBOLTBASE_ActorInit__FP19LASERBOLTBASE_ActorPC4VEC3T1PC20LASERBOLTBASE_ConfigUi(
    LASERBOLTBASE_Actor *actor, const VEC3 *pos, const VEC3 *unk_1C, const LASERBOLTBASE_Config *config,
    unsigned int unk_30)
{
    actor->unk_00 = 0;
    actor->unk_04 = 1.0f;
    actor->unk_08 = config->unk_68;
    actor->unk_0C = config->unk_68;
    actor->pos = *pos;
    actor->unk_1C = *unk_1C;
    actor->unk_28 = 3;
    actor->unk_30 = unk_30;
    actor->unk_2C = func_L01_124DE0(config, 0, pos);
}
