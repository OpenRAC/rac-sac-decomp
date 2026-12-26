/* ExpatShared_EmitLaser__FPC4VEC3T0UiUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a laser bolt of the given colour and plays the shot sound at its origin.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x30];
    unsigned int color;       /* 0x30 */
} LASERBOLT_Troupe;

typedef struct {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int sound;       /* 0x10 */
    unsigned char unk_14;
} AudioEventParams;

extern LASERBOLT_Troupe D_L10_003B6ED0;
extern AudioEventParams D_L10_002B0B80;
extern void LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(LASERBOLT_Troupe *troupe, const VEC3 *from, const VEC3 *to, unsigned int damage);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int sound, unsigned char flag);

void ExpatShared_EmitLaser__FPC4VEC3T0UiUi(const VEC3 *from, const VEC3 *to, unsigned int color, unsigned int damage)
{
    D_L10_003B6ED0.color = color;
    LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(&D_L10_003B6ED0, from, to, damage);
    AudioEvent_Create__FffffPC4VEC3Uib(D_L10_002B0B80.unk_00, D_L10_002B0B80.unk_04, D_L10_002B0B80.unk_08,
                                       D_L10_002B0B80.unk_0C, from, D_L10_002B0B80.sound, D_L10_002B0B80.unk_14);
}
