/* GCSHIP_AnimSetActive__F10GCS_AnimIDf -- 132 bytes. LEVEL24.REL 0x0FA668 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x54; 6 of 33 words differ.
 * Call, frame and index arithmetic match. Retail makes a copy of the entry
 * address before the first float load, uses the other float register for
 * the pose, and stores the rate before the integer value; the attempt loads
 * in a different register order and stores the integer first. Class:
 * register allocation of the float locals and store order.
 *
 * Snaps the ship's moby to an animation, records the active animation id,
 * and copies that table entry (pose, value, rate) into the moby sub-block
 * and the ship globals.
 *
 * Reopen with the id parameter typed as the enum from the mangled name
 * instead of int, or with the table entry fetched as a struct copy, which
 * may produce the extra address copy retail has.
 */
typedef struct Entry {
    float x;
    int y;
    float z;
} Entry;

typedef struct Sub {
    char pad_00[0x10];
    float x;                /* 0x10 */
} Sub;

typedef struct Obj {
    char pad_00[0x48];
    Sub *sub_48;            /* 0x48 */
} Obj;

extern struct GCSHIP_Globals {
    Obj *obj_00;            /* 0x00 */
    char pad_04[0x13C];
    int f140;               /* 0x140 */
    int f144;               /* 0x144 */
    float f148;             /* 0x148 */
} g_gcship;

extern Entry D_L24_0025C850[];
extern void MOBY_SnapMobyAnim__FP4MobyUif(Obj *moby, unsigned int anim, float t);

void GCSHIP_AnimSetActive__F10GCS_AnimIDf(int id, float time)
{
    Sub *dst;
    float pose;
    int value;
    float rate;

    MOBY_SnapMobyAnim__FP4MobyUif(g_gcship.obj_00, id, time);
    g_gcship.f140 = id;
    dst = g_gcship.obj_00->sub_48;
    pose = D_L24_0025C850[id].x;
    value = D_L24_0025C850[id].y;
    rate = D_L24_0025C850[id].z;
    dst->x = pose;
    g_gcship.f148 = rate;
    g_gcship.f144 = value;
}
