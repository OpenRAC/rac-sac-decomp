/* EnemyEliteCar_Term__FP4Moby -- 160 bytes. LEVEL26.REL 0x0C52A0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 8 of 40 words differ.
 * Frame, loop and calls match; the compiled code keeps the class pointer
 * and hook target in the opposite registers from retail and does not use
 * the third register for the second hook. Mismatch class: register
 * allocation of call temporaries.
 *
 * Terminates an elite car: drains the child list at the car data block by
 * calling each node's two virtual hooks, then terminates the vehicle base
 * and stops the engine crossfader.
 *
 * Reopen by calling the first hook straight through the class member
 * instead of through a named function-pointer local, and by reading the
 * node's class pointer separately before each of the two hooks, as retail
 * does. A single class-pointer local shared by both hooks would remove a
 * load that retail keeps.
 */
struct MobyNodeClass {
    char pad_00[0x10];
    short adjust10;                                   /* 0x10 */
    char pad_12[0x14 - 0x12];
    void (*update14)(void *part, void *moby);         /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust20;                                   /* 0x20 */
    char pad_22[0x24 - 0x22];
    void (*term24)(void *part, void *moby);           /* 0x24 */
};

struct MobyNode {
    char pad_00[0x08];
    struct MobyNodeClass *cls;                        /* 0x08 */
};

struct EliteCarData {
    char pad_000[0x134];
    struct MobyNode *node134;                         /* 0x134 */
};

struct Moby {
    char pad_00[0x58];
    struct EliteCarData *data58;                      /* 0x58 */
};

extern char D_L26_00203B80[];

void VehicleEnemy_Term__FP4Moby(struct Moby *self);
void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(void *crossfader, void *config);

void EnemyEliteCar_Term__FP4Moby(struct Moby *self)
{
    struct EliteCarData *d = self->data58;
    struct MobyNode **head = &d->node134;

    while (*head != 0) {
        struct MobyNode *node = *head;
        void (*term)(void *part, void *moby) = node->cls->term24;
        term((char *)node + node->cls->adjust20, self);
        node->cls->update14((char *)node + node->cls->adjust10, self);
    }
    VehicleEnemy_Term__FP4Moby(self);
    SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig((char *)d + 0x138, D_L26_00203B80);
}
