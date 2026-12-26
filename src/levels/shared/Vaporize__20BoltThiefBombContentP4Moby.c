/* Vaporize__20BoltThiefBombContentP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the bomb audible at its place and destroys it without an explosion.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct AudioEventConfig {
    float field_00;                 /* 0x00 */
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
    float field_0C;                 /* 0x0C */
    unsigned int field_10;          /* 0x10 */
    unsigned char field_14;         /* 0x14 */
} AudioEventConfig;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct BoltThiefBombContent BoltThiefBombContent;

extern const AudioEventConfig D_L16_002B7A70;
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int id, int flag);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CreateAudioEvent(const AudioEventConfig *config, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(config->field_00, config->field_04, config->field_08, config->field_0C, pos,
                                       config->field_10, config->field_14);
}

void Vaporize__20BoltThiefBombContentP4Moby(BoltThiefBombContent *self, Moby *moby)
{
    CreateAudioEvent(&D_L16_002B7A70, &moby->pos);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
