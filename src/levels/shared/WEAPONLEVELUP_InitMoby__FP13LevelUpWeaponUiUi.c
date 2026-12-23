/* WEAPONLEVELUP_InitMoby__FP13LevelUpWeaponUiUi -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the weapon shown on the level-up screen: finds its model and animation
 * for the given level and resets the mixer. Returns 0 when either is missing.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct LevelUpWeapon {
    char mixer[0x10];                       /* 0x00 */
    int field_10;                           /* 0x10 */
    char pad_14[0x88 - 0x14];
    int field_88;                           /* 0x88 */
    float scale;                            /* 0x8C */
    unsigned short groupMask;               /* 0x90 */
    struct MobyAnim *anim;                  /* 0x94 */
    char pad_98[0xD8 - 0x98];
    int field_D8;                           /* 0xD8 */
    unsigned int gadget;                    /* 0xDC */
    int tableIndex;                         /* 0xE0, counted from the second gadget */
    int field_E4;                           /* 0xE4 */
    unsigned char field_E8;                 /* 0xE8 */
    VEC3 offset;                            /* 0xEC */
} LevelUpWeapon;

typedef struct MobyAnim {
    char pad_00[0x20];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x34 - 0x24];
} MobyAnim;

typedef struct MobyType {
    int field_00;
    MobyAnim *anims;                        /* 0x04 */
    char pad_08[0x48 - 0x08];
    unsigned char animCount;                /* 0x48 */
} MobyType;

typedef struct GadgetDef {
    unsigned int mobyType;                  /* 0x00 */
    unsigned int anim;                      /* 0x04 */
    char pad_08[0x4C - 0x08];
    unsigned int displayType;               /* 0x4C */
    unsigned int displayAnim;               /* 0x50 */
} GadgetDef;

extern GadgetDef *GADGET_GetDefAtLevel__FUiUi(unsigned int gadget, unsigned int level);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void ANIM_InitMixer__FP10ANIM_Mixer(void *mixer);

int WEAPONLEVELUP_InitMoby__FP13LevelUpWeaponUiUi(LevelUpWeapon *self, unsigned int gadget, unsigned int level)
{
    GadgetDef *def;
    MobyType *type;
    unsigned int anim;
    int i;

    self->gadget = gadget;
    self->tableIndex = gadget - 2;
    def = GADGET_GetDefAtLevel__FUiUi(gadget, level);
    if (def == 0) {
        return 0;
    }
    if (def->displayType != 0) {
        type = MOBY_GetType__FUi(def->displayType);
        anim = def->displayAnim;
    } else {
        type = MOBY_GetType__FUi(def->mobyType);
        anim = def->anim;
    }
    if (type != 0) {
        for (i = 0; i < type->animCount; i++) {
            if (type->anims[i].id == anim) {
                self->anim = &type->anims[i];
                break;
            }
        }
    }
    if (self->anim == 0) {
        return 0;
    }
    if (self->gadget == 0xF) {
        self->field_88 = 2;
    } else {
        self->field_88 = 0;
    }
    WEAPON_GetGroupMask__FRUsUii(&self->groupMask, self->gadget, -1);
    ANIM_InitMixer__FP10ANIM_Mixer(self);
    if (self->gadget == 0xC) {
        self->field_10 = 0;
    }
    return 1;
}
