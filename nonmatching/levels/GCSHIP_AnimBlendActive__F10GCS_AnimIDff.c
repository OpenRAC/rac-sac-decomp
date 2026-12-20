/* GCSHIP_AnimBlendActive__F10GCS_AnimIDff -- 152 bytes. LEVEL24.REL 0x0FA6F0 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x68; 6 of 38 words differ.
 * The call, prologue and address arithmetic match. Retail copies the entry
 * pointer before the first float load, loads pose and rate into the
 * opposite float registers, and stores the rate before the integer value;
 * the attempt does the loads and stores in the other order. Class: register
 * allocation and store order.
 *
 * Starts a blend of the ship's moby to an animation, records the animation
 * index and the table entry's value and rate in the ship globals, and
 * writes the entry's pose to the moby's target.
 *
 * Reopen with the animation parameter typed as the enum named in the
 * mangled signature instead of int, which may change the index arithmetic
 * and the early pointer copy, or with the entry copied as a whole struct.
 */
typedef struct GCSHIP_Target {
    char pad_00[0x10];
    float x_10;             /* 0x10 */
} GCSHIP_Target;

typedef struct GCSHIP_Obj {
    char pad_00[0x48];
    GCSHIP_Target *target_48;   /* 0x48 */
} GCSHIP_Obj;

typedef struct GCSHIP_Entry {
    float x;                /* 0x00 */
    int y;                  /* 0x04 */
    float z;                /* 0x08 */
} GCSHIP_Entry;

extern struct GCSHIP_Globals {
    GCSHIP_Obj *obj_00;     /* 0x00 */
    char pad_04[0x13C];
    int f140;               /* 0x140 */
    int f144;               /* 0x144 */
    float f148;             /* 0x148 */
} g_gcship;

extern GCSHIP_Entry D_L24_0025C850[];
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(void *moby, unsigned int anim, float blend, int a, int b, float c);

void GCSHIP_AnimBlendActive__F10GCS_AnimIDff(int anim, float start, float rate)
{
    GCSHIP_Target *dst;
    float pose;
    int value;
    float r;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(g_gcship.obj_00, anim, rate, 0, 1, start);
    g_gcship.f140 = anim;
    dst = g_gcship.obj_00->target_48;
    pose = D_L24_0025C850[anim].x;
    value = D_L24_0025C850[anim].y;
    r = D_L24_0025C850[anim].z;
    dst->x_10 = pose;
    g_gcship.f148 = r;
    g_gcship.f144 = value;
}
