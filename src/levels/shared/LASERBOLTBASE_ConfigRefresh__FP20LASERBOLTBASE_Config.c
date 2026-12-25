/* LASERBOLTBASE_ConfigRefresh__FP20LASERBOLTBASE_Config -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the values that the laser bolt config derives from its speed:
 * distances as flight times, and two counts multiplied by the time step.
 */

typedef struct LASERBOLTBASE_Config {
    float unk_00;                   /* 0x00 */
    float speed;                    /* 0x04 */
    float unk_08;                   /* 0x08 */
    char pad_0C[4];
    float unk_10;                   /* 0x10 */
    char pad_14[4];
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    char pad_20[0xC];
    float lengthStart;              /* 0x2C */
    float lengthEnd;                /* 0x30 */
    float lengthStartTime;          /* 0x34 */
    float lengthGrowTime;           /* 0x38 */
    char pad_3C[0x20];
    float timeStep;                 /* 0x5C */
    float invSpeed;                 /* 0x60 */
    float unk_64;                   /* 0x64 */
    float unk_68;                   /* 0x68 */
    float unk_6C;                   /* 0x6C */
    float unk_70;                   /* 0x70 */
} LASERBOLTBASE_Config;

extern void func_L01_124D50(LASERBOLTBASE_Config *config);

void LASERBOLTBASE_ConfigRefresh__FP20LASERBOLTBASE_Config(LASERBOLTBASE_Config *config)
{
    float invSpeed = 1.0f / config->speed;
    float rate = config->speed / config->unk_00;
    float timeStep = 1.0f / rate;

    config->invSpeed = invSpeed;
    config->timeStep = timeStep;
    config->unk_64 = config->unk_10 * invSpeed;
    config->unk_68 = config->unk_08 * invSpeed;
    config->unk_6C = config->unk_18 * timeStep;
    config->unk_70 = config->unk_1C * timeStep;
    config->lengthStartTime = config->lengthStart * invSpeed;
    config->lengthGrowTime = (config->lengthEnd - config->lengthStart) * invSpeed;
    func_L01_124D50(config);
}
