/* GCSHIP_AnimBlendActive__F10GCS_AnimIDff -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the ship to another animation and makes it the active one, with the
 * speed, follow-up animation and blend time from its table entry.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed; /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim; /* 0x48 */
} Moby;

typedef struct GCS_AnimInfo {
    float speed;     /* 0x0 */
    int nextAnim;    /* 0x4 */
    float blendTime; /* 0x8 */
} GCS_AnimInfo;

typedef struct GCSHIP {
    Moby *moby;      /* 0x000 */
    char pad_004[0x13C];
    int activeAnim;  /* 0x140 */
    int nextAnim;    /* 0x144 */
    float blendTime; /* 0x148 */
} GCSHIP;

extern GCSHIP g_gcship;
extern const GCS_AnimInfo D_L24_0025C850[];
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, unsigned char a,
                                               unsigned char b, float start);

void GCSHIP_AnimBlendActive__F10GCS_AnimIDff(int anim, float start, float blend)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(g_gcship.moby, anim, blend, 0, 1, start);
    g_gcship.activeAnim = anim;
    g_gcship.moby->anim->speed = D_L24_0025C850[anim].speed;
    g_gcship.nextAnim = D_L24_0025C850[anim].nextAnim;
    g_gcship.blendTime = D_L24_0025C850[anim].blendTime;
}
