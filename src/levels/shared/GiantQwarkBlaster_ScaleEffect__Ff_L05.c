/* GiantQwarkBlaster_ScaleEffect__Ff -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the laser bolt, cylinder and flash configurations from their
 * unscaled originals and refreshes the bolts.
 */

typedef struct LASERBOLTQWARK_Config {
    float unk_00;               /* 0x00 */
    float unk_04;               /* 0x04 */
    float unk_08;               /* 0x08 */
    char pad_0C[0x4];
    float unk_10;               /* 0x10 */
    char pad_14[0x18];
    float unk_2C;               /* 0x2C */
    float unk_30;               /* 0x30 */
    char pad_34[0x58];
    float unk_8C;               /* 0x8C */
    char pad_90[0x14];
    float unk_A4;               /* 0xA4 */
    float unk_A8;               /* 0xA8 */
    float unk_AC;               /* 0xAC */
    char pad_B0[0x18];
    float unk_C8;               /* 0xC8 */
    char pad_CC[0x10];
    float unk_DC;               /* 0xDC */
    float unk_E0;               /* 0xE0 */
} LASERBOLTQWARK_Config;

typedef struct FlashConfig {
    float unk_00;               /* 0x00 */
    float unk_04;               /* 0x04 */
    float unk_08;               /* 0x08 */
} FlashConfig;

typedef struct CylinderConfig {
    float unk_00;               /* 0x00 */
    float unk_04;               /* 0x04 */
    float uSpeed;               /* 0x08 */
    float vSpeed;               /* 0x0C */
    float startScale;           /* 0x10 */
    float endScale;             /* 0x14 */
} CylinderConfig;

extern LASERBOLTQWARK_Config D_L05_00336AB0;    /* unscaled bolt */
extern LASERBOLTQWARK_Config D_L05_003369C0;    /* scaled bolt */
extern FlashConfig D_L05_00203398;              /* unscaled flash */
extern FlashConfig D_L05_00337460;              /* scaled flash */
extern const CylinderConfig D_L05_002386A0;          /* unscaled cylinder */
extern CylinderConfig D_L05_00337490;           /* scaled cylinder */
extern char D_L05_00337410[];                   /* bolt troupe */

extern void LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config(LASERBOLTQWARK_Config *config);
extern void LASERBOLTQWARK_TroupeRefresh__FP21LASERBOLTQWARK_TroupePC21LASERBOLTQWARK_Config(
    void *troupe, const LASERBOLTQWARK_Config *config);

void GiantQwarkBlaster_ScaleEffect__Ff(float scale)
{
    D_L05_003369C0.unk_00 = D_L05_00336AB0.unk_00 * scale;
    D_L05_003369C0.unk_04 = D_L05_00336AB0.unk_04 * scale;
    D_L05_003369C0.unk_08 = D_L05_00336AB0.unk_08 * scale;
    D_L05_003369C0.unk_10 = D_L05_00336AB0.unk_10 * scale;
    D_L05_003369C0.unk_2C = D_L05_00336AB0.unk_2C * scale;
    D_L05_003369C0.unk_30 = D_L05_00336AB0.unk_30 * scale;
    D_L05_003369C0.unk_8C = D_L05_00336AB0.unk_8C * scale;
    D_L05_003369C0.unk_A4 = D_L05_00336AB0.unk_A4 * scale;
    D_L05_003369C0.unk_A8 = D_L05_00336AB0.unk_A8 * scale;
    D_L05_003369C0.unk_AC = D_L05_00336AB0.unk_AC * scale;
    D_L05_003369C0.unk_DC = D_L05_00336AB0.unk_DC * scale;
    D_L05_003369C0.unk_E0 = D_L05_00336AB0.unk_E0 * scale;
    D_L05_003369C0.unk_C8 = D_L05_00336AB0.unk_C8 * scale;
    D_L05_00337460.unk_04 = D_L05_00203398.unk_04 * scale;
    D_L05_00337460.unk_08 = D_L05_00203398.unk_08 * scale;
    D_L05_00337490.unk_00 = D_L05_002386A0.unk_00 * scale;
    D_L05_00337490.unk_04 = D_L05_002386A0.unk_04 * scale;
    D_L05_00337490.startScale = D_L05_002386A0.startScale * scale;
    D_L05_00337490.endScale = D_L05_002386A0.endScale * scale;
    LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config(&D_L05_003369C0);
    LASERBOLTQWARK_TroupeRefresh__FP21LASERBOLTQWARK_TroupePC21LASERBOLTQWARK_Config(
        D_L05_00337410, &D_L05_003369C0);
}
