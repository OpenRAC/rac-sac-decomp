/* HenchbotShared_PlayExplodeSound__FP4Mobyb -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays one of the two henchbot explosion sounds and reports the noise to the
 * listeners around it.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct AudioEventParams {
    float field_00;                         /* 0x00 */
    float field_04;                         /* 0x04 */
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    unsigned int field_10;                  /* 0x10 */
    unsigned char field_14;                 /* 0x14 */
} AudioEventParams;

extern SOUND_ASSET_HANDLE D_L04_003D1B18[2];
extern AudioEventParams D_L04_002CF770;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int type, int flag);

void HenchbotShared_PlayExplodeSound__FP4Mobyb(Moby *self, int alternate)
{
    int index = alternate ? 1 : 0;

    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L04_003D1B18[index], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    AudioEvent_Create__FffffPC4VEC3Uib(D_L04_002CF770.field_00, D_L04_002CF770.field_04, D_L04_002CF770.field_08, D_L04_002CF770.field_0C, &self->pos, D_L04_002CF770.field_10, D_L04_002CF770.field_14);
}
