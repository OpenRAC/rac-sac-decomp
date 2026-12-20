/* ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1 -- 80 bytes. LEVEL3.REL 0x0C97B8 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x30; 3 of 20 words differ.
 * The compiler schedules the byte store at offset 0x11 before the word
 * store at 0x08 and orders the 0x10 byte last, while retail stores the word
 * first, then the 0x10 byte, then the 0x11 byte. Registers and the call are
 * identical, so this is a store scheduling mismatch.
 *
 * Creates a lizard thug shot object and, if creation succeeds, records the
 * firing owner in its data block and clears a word and two byte state
 * fields; returns the shot.
 *
 * Reopen with a different struct layout for the data block, such as typing
 * the 0x08 field as a pointer or grouping the two state bytes in a
 * sub-structure, since the written source order already matches retail and
 * the scheduler is reordering the stores.
 */
struct VEC3;

typedef struct ThugShotData {
    struct ThugShotMoby *owner;     /* 0x00 */
    char pad_04[4];
    int field_08;                   /* 0x08 */
    char pad_0C[4];
    unsigned char field_10;         /* 0x10 */
    unsigned char field_11;         /* 0x11 */
} ThugShotData;

typedef struct ThugShotMoby {
    char pad_00[0x58];
    ThugShotData *field_58;         /* 0x58 */
} ThugShotMoby;

extern ThugShotMoby *ArenaLizardThugShot_CreateMoby__FPC4VEC3T0(const struct VEC3 *pos, const struct VEC3 *vel);

ThugShotMoby *ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1_L03(ThugShotMoby *owner, const struct VEC3 *pos, const struct VEC3 *vel)
{
    ThugShotMoby *shot;

    shot = ArenaLizardThugShot_CreateMoby__FPC4VEC3T0(pos, vel);
    if (shot != 0) {
        ThugShotData *data = shot->field_58;

        data->owner = owner;
        data->field_08 = 0;
        data->field_10 = 0;
        data->field_11 = 0;
    }
    return shot;
}
