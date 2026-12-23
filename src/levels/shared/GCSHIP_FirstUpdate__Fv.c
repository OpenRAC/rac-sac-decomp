/* GCSHIP_FirstUpdate__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the ship's looping engine sound at half volume and half pitch.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    int unk_00;
    int unk_04;
    unsigned int sound;     /* 0x08 */
} GCSSOUND_Handle;

typedef struct {
    char pad_00[0x34];
    GCSSOUND_Handle engineSound;    /* 0x34 */
    char pad_40[0x80];
    VEC3 pos;               /* 0xC0 */
} GCSHIP;

extern GCSHIP g_gcship;

extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, GCSSOUND_Handle *sound, unsigned char loop, unsigned char force);
extern void GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(GCSSOUND_Handle *sound, float scale);
extern void GCSSOUND_ScalePitch__FP15GCSSOUND_Handlef(GCSSOUND_Handle *sound, float scale);

void GCSHIP_FirstUpdate__Fv(void)
{
    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(0, &g_gcship.pos, &g_gcship.engineSound, 1, 0);
    GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(&g_gcship.engineSound, 0.5f);
    GCSSOUND_ScalePitch__FP15GCSSOUND_Handlef(&g_gcship.engineSound, 0.5f);
}
