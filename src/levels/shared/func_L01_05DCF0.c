/* func_L01_05DCF0 -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the head of a character by the value kept for its kind, when the big head
 * cheat of that kind is on or when the value is above zero. The retail code itself
 * makes the same call in both branches of each test.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
    char pad_34[0x17];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
} Moby;

extern float D_L01_00254FC8;
extern float D_L01_00254FCC;
extern float D_L01_00254FD0;
extern float D_L01_00254FD4;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void ANIM_ApplyBigHead__FP4Mobyf(Moby *moby, float scale);

void func_L01_05DCF0(Moby *moby)
{
    if ((moby->type->category == 1 || moby->type->category == 2)
        && moby->type->id != 0xD3BB32C0 && moby->type->id != 0xB303B378 && moby->type->id != 0xAC04CC3A
        && moby->type->id != 0x9EEF046C && moby->type->id != 0xFBD8CFB5) {
        if (CHEAT_IsActive__FUi(2)) {
            ANIM_ApplyBigHead__FP4Mobyf(moby, D_L01_00254FC8);
        } else if (D_L01_00254FC8 > 0.0f) {
            ANIM_ApplyBigHead__FP4Mobyf(moby, D_L01_00254FC8);
        }
    }
    if (moby->type->id == 0x9B5CFBD6) {
        if (CHEAT_IsActive__FUi(0)) {
            ANIM_ApplyBigHead__FP4Mobyf(moby, D_L01_00254FCC);
        } else if (D_L01_00254FCC > 0.0f) {
            ANIM_ApplyBigHead__FP4Mobyf(moby, D_L01_00254FCC);
        }
    }
    if (moby->type->id == 0xEE2180B6) {
        if (CHEAT_IsActive__FUi(0)) {
            ANIM_ApplyBigHead__FP4Mobyf(moby, D_L01_00254FD0);
        } else if (D_L01_00254FD0 > 0.0f) {
            ANIM_ApplyBigHead__FP4Mobyf(moby, D_L01_00254FD0);
        }
    }
    if (moby->type->id == 0x36919224) {
        if (CHEAT_IsActive__FUi(1)) {
            ANIM_ApplyBigHead__FP4Mobyf(moby, D_L01_00254FD4);
        } else if (D_L01_00254FD4 > 0.0f) {
            ANIM_ApplyBigHead__FP4Mobyf(moby, D_L01_00254FD4);
        }
    }
}
