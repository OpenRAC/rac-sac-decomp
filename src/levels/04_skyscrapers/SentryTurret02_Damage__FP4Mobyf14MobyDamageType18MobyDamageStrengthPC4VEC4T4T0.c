/* SentryTurret02_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes damage off a sentry turret: it flashes while it has health left and
 * blows up when it has none. On level 4 an attacker of another kind also spoils the
 * running count of a skill point.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
    char pad_34[0x17];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct SentryTurret02Content {
    float health;                   /* 0x00 */
} SentryTurret02Content;

typedef struct Moby {
    VEC4 matrix[3];                 /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    SentryTurret02Content *content; /* 0x58 */
    char pad_5C[0x14];
    float age;                      /* 0x70 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xE];
    unsigned char turrets;          /* 0x0E */
} SkillPointTempData;

extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern void MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(Moby *moby, unsigned int color, int speed, int flag);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const VEC3 *pos, float volume, float pitch, int loop, float a, float b, float c);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const void *matrix, unsigned int id);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

int SentryTurret02_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *point, const VEC4 *direction,
    Moby *attacker)
{
    SentryTurret02Content *content = self->content;

    if (self->age <= 1.5f)
        return 0;
    if (G_levelId == 4 && attacker != 0 && attacker->type->category != 9
        && attacker->type->id != 0x422D8F0B) {
        if (g_skillPointTempData.turrets != 0 && g_skillPointTempData.turrets < 64)
            g_skillPointTempData.turrets = 128;
    }
    content->health -= damage;
    if (content->health <= 0.0f) {
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x444E0A2E, 0x265A2948, &self->pos, 1.0f, 1.0f, 1,
                                                    1.0f, 1.0f, 1.0f);
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(self->matrix, 0x11749D88);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 3;
    }
    MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(self, 0xFF0000FF, 1, 1);
    return 2;
}
