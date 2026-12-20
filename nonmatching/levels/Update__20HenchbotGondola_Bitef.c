/* Update__20HenchbotGondola_Bitef -- 68 bytes. LEVEL11.REL 0x0E0F18 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x18; 1 of 17 words differ.
 * The body matches. The difference is confined to the call to the base
 * melee update: retail calls a local target in the module, while the object
 * leaves an unresolved external reference. Mismatch class: call relocation,
 * not code generation.
 *
 * Runs the base melee update, then checks the chasing gondola against the
 * henchbot's enemy bounds.
 *
 * Reopen when the base melee update is defined or declared as a local
 * function in this level's source, so the call resolves within the module.
 */
extern void Update__10BasicMelee(void *self);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(void *moby, void *pos, int flag);

struct HenchbotGondolaSelf {
    char pad00[4];
    char *host;          /* 0x04 */
};

void Update__20HenchbotGondola_Bitef(struct HenchbotGondolaSelf *self)
{
    char *moby;
    char *data;

    moby = *(char **)(self->host + 0x10);
    data = *(char **)(moby + 0x58);
    Update__10BasicMelee(self);
    Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(*(void **)(data + 0x94), moby + 0x30, 1);
}
