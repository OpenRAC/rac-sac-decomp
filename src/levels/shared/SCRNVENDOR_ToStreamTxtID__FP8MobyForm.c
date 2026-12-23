/* SCRNVENDOR_ToStreamTxtID__FP8MobyForm -- 2456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the streamed texture name for the item shown by a vendor form. The
 * form's name hash decides first (titan weapons get a "T" prefix); otherwise
 * the current menu node decides, and unknown items get the default name.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int nameHash; /* 0x20 */
} MobyForm;

typedef struct tICONMENU_NODE {
    char pad_00[0x10];
    unsigned int gadget; /* 0x10 */
    unsigned int mod;    /* 0x14 */
} tICONMENU_NODE;

extern const char D_L01_002A08B8[]; /* "%s%s" */
extern const char D_L01_002A08C0[]; /* "T" */
extern const char D_L01_0029D9D0[]; /* "" */
extern const char D_L01_002A08C8[]; /* "ThrowTie" */
extern const char D_L01_002A08D8[]; /* "CuffLink" */
extern const char D_L01_002A08E8[]; /* "TangleVineBlossom" */
extern const char D_L01_002A0900[]; /* "FountainPen" */
extern const char D_L01_002A0910[]; /* "FlameThrowerPen" */
extern const char D_L01_002A0920[]; /* "HoloKnuckles" */
extern const char D_L01_002A0930[]; /* "LightUmbrella" */
extern const char D_L01_002A0940[]; /* "DualBlasterHUD" */
extern const char D_L01_002A0950[]; /* "ShardGun" */
extern const char D_L01_002A0960[]; /* "BeeMine" */
extern const char D_L01_002A0968[]; /* "ShockRocket" */
extern const char D_L01_002A0978[]; /* "Walloper" */
extern const char D_L01_002A0988[]; /* "PlasmaWhip" */
extern const char D_L01_002A0998[]; /* "PorkBomb" */
extern const char D_L01_002A09A8[]; /* "MineLauncher" */
extern const char D_L01_002A09B8[]; /* "Ryno" */
extern const char D_L01_002A09C0[]; /* "PDA" */
extern const char D_L01_002A09C8[]; /* "BoltTransfer" */
extern const char D_L01_002A09D8[]; /* "HypnoWatch" */
extern const char D_L01_002A09E8[]; /* "SuperKick" */
extern const char D_L01_002A09F8[]; /* "KickBlast" */
extern const char D_L01_002A0A08[]; /* "KickSplosion" */
extern const char D_L01_002A0A18[]; /* "BoltGrabber" */
extern const char D_L01_002A0A28[]; /* "ATieAmmo" */
extern const char D_L01_002A0A38[]; /* "ACuffAmmo" */
extern const char D_L01_002A0A48[]; /* "AVineAmmo" */
extern const char D_L01_002A0A58[]; /* "AHoloKnuckleAmmo" */
extern const char D_L01_002A0A70[]; /* "AUmbrellaAmmo" */
extern const char D_L01_002A0A80[]; /* "AFlamethrowerAmmo" */
extern const char D_L01_002A0A98[]; /* "AMoneyClipLure" */
extern const char D_L01_002A0AA8[]; /* "ADefaultCrateAmmo" */
extern const char D_L01_002A0AC0[]; /* "Holomonocle" */
extern const char D_L01_002A0AD0[]; /* "ThermopticGlasses" */
extern const char D_L01_002A0AE8[]; /* "JetBoots" */
extern const char D_L01_002A0AF8[]; /* "OmniKey" */
extern const char D_L01_002A0B00[]; /* "Mapomatic" */
extern const char D_L01_002A0B10[]; /* "BoxBreaker" */
extern const char D_L01_002A0B20[]; /* "MaxAmmo" */
extern const char D_L01_002A0B28[]; /* "ModSeeker" */
extern const char D_L01_002A0B38[]; /* "ModHunter" */
extern const char D_L01_002A0B48[]; /* "ModIcy" */
extern const char D_L01_002A0B50[]; /* "ModExplosiveNature" */
extern const char D_L01_002A0B68[]; /* "ModKillerHoney" */
extern const char D_L01_002A0B78[]; /* "ModStaticCharge" */
extern const char D_L01_002A0B88[]; /* "ModTaser" */
extern const char D_L01_002A0B98[]; /* "ModLightSpeed" */
extern const char D_L01_002A0BA8[]; /* "ModFlameTrail" */
extern const char D_L01_002A0BB8[]; /* "ModFireSnake" */
extern const char D_L01_002A0BC8[]; /* "ModWarPig" */
extern const char D_L01_002A0BD8[]; /* "ModTastyPig" */
extern const char D_L01_002A0BE8[]; /* "ModOrdnance" */
extern const char D_L01_002A0BF8[]; /* "ModPersistence" */
extern const char D_L01_002A0C08[]; /* "AFountainPen" */
extern const char D_L01_002A0C18[]; /* "AHypnoWatch" */
extern const char D_L01_002A0C28[]; /* "APorkBomb" */
extern const char D_L01_002A0C38[]; /* "ALacerators" */
extern const char D_L01_002A0C48[]; /* "AMLauncher" */
extern const char D_L01_002A0C58[]; /* "ABeemine" */
extern const char D_L01_002A0C68[]; /* "APlasmawhip" */
extern const char D_L01_002A0C78[]; /* "AShardGun" */
extern const char D_L01_002A0C88[]; /* "AShockRocket" */
extern const char D_L01_002A0C98[]; /* "AWalloper" */
extern const char *D_L01_00266F80; /* default name */

extern tICONMENU_NODE *GetCurrentItemNode__Fv(void);
extern int SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern const char *Make__9ApeStringPCce(const char *format, ...);

/* A weapon's texture name, prefixed when the node sells the titan version. */
#define WEAPON_NAME(node, name) \
    Make__9ApeStringPCce(D_L01_002A08B8, \
        SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(node) ? D_L01_002A08C0 : D_L01_0029D9D0, name)

const char *SCRNVENDOR_ToStreamTxtID__FP8MobyForm(MobyForm *form)
{
    tICONMENU_NODE *node = GetCurrentItemNode__Fv();

    if (node != 0 && form != 0) {
        switch (form->nameHash) {
        case 0x422D8F0B:
            return WEAPON_NAME(node, D_L01_002A08C8);
        case 0x9C1233B6:
            return WEAPON_NAME(node, D_L01_002A08D8);
        case 0xC0078B95:
            return WEAPON_NAME(node, D_L01_002A08E8);
        case 0x737912B7:
            return D_L01_002A0900;
        case 0xDDE92617:
            return WEAPON_NAME(node, D_L01_002A0910);
        case 0xE48DBA64:
            return WEAPON_NAME(node, D_L01_002A0920);
        case 0xE64EAD51:
            return WEAPON_NAME(node, D_L01_002A0930);
        case 0x1180493E:
            return WEAPON_NAME(node, D_L01_002A0940);
        case 0x78B3C499:
            return WEAPON_NAME(node, D_L01_002A0950);
        case 0xFF0716F3:
            return WEAPON_NAME(node, D_L01_002A0960);
        case 0x6800B8FD:
            return WEAPON_NAME(node, D_L01_002A0968);
        case 0x9A84C967:
            return WEAPON_NAME(node, D_L01_002A0978);
        case 0x21E409E4:
            return WEAPON_NAME(node, D_L01_002A0988);
        case 0x7BFCA224:
            return WEAPON_NAME(node, D_L01_002A0998);
        case 0xB4E75070:
            return WEAPON_NAME(node, D_L01_002A09A8);
        case 0xABB43380:
            return WEAPON_NAME(node, D_L01_002A09B8);
        case 0x06330CA5:
            return D_L01_002A09C0;
        case 0xAA201598:
            return D_L01_002A09C8;
        case 0x6E77E2DF:
            return D_L01_002A09D8;
        case 0x878797D1:
            return D_L01_002A09E8;
        case 0xE35955D8:
            return D_L01_002A09F8;
        case 0xA458E2C1:
            return D_L01_002A0A08;
        case 0x8CC991B2:
            return D_L01_002A0A18;
        case 0x0AECD2C5:
            return D_L01_002A0A28;
        case 0x4531D46D:
            return D_L01_002A0A38;
        case 0x7AE7E525:
            return D_L01_002A0A48;
        case 0x1C5AEF6B:
            return D_L01_002A0A58;
        case 0x03BB251E:
            return D_L01_002A0A70;
        case 0x7AF4EDEC:
            return D_L01_002A0A80;
        case 0x940D598D:
            return D_L01_002A0A98;
        case 0x13AF245F:
            return D_L01_002A0AA8;
        case 0x7766B1F5:
            return D_L01_002A0AC0;
        case 0x633BA02A:
            return D_L01_002A0AD0;
        case 0xEA6400D2:
            return D_L01_002A0AE8;
        case 0x7E4002F2:
            return D_L01_002A0AF8;
        case 0xD728A229:
            return D_L01_002A0B00;
        case 0xABE0573A:
            return D_L01_002A0B10;
        }
    }

    if (node != 0) {
        if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node))
            return D_L01_002A0B20;
        if (SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(node)) {
            switch (node->mod) {
            case 1:
                return D_L01_002A0B28;
            case 2:
                return D_L01_002A0B38;
            case 4:
                return D_L01_002A0B48;
            case 7:
                return D_L01_002A0B50;
            case 8:
                return D_L01_002A0B68;
            case 10:
                return D_L01_002A0B78;
            case 11:
                return D_L01_002A0B88;
            case 13:
                return D_L01_002A0B98;
            case 16:
                return D_L01_002A0BA8;
            case 17:
                return D_L01_002A0BB8;
            case 19:
                return D_L01_002A0BC8;
            case 20:
                return D_L01_002A0BD8;
            case 22:
                return D_L01_002A0BE8;
            case 23:
                return D_L01_002A0BF8;
            }
        } else if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
            switch (node->gadget) {
            case 17:
                return D_L01_002A0C08;
            case 18:
                return D_L01_002A0C18;
            case 8:
                return D_L01_002A0C28;
            case 2:
                return D_L01_002A0C38;
            case 9:
                return D_L01_002A0C48;
            case 4:
                return D_L01_002A0C58;
            case 7:
                return D_L01_002A0C68;
            case 3:
                return D_L01_002A0C78;
            case 5:
                return D_L01_002A0C88;
            case 6:
                return D_L01_002A0C98;
            }
        }
    }
    return D_L01_00266F80;
}
