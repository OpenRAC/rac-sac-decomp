/* Kitten_Update__FP4Mobyf -- 192 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows a prompt while the player stands next to the kitten and resets the hunt
 * when he answers it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int kind, char *text, char *text2, char *text3, int a);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void Kitten_Reset__FP4Moby(Moby *self);

/* Squared distance between two points on the ground. */
static __inline__ float GroundDistSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Kitten_Update__FP4Mobyf(Moby *self, float dt)
{
    float distSq = GroundDistSq(GAMETARGET_GetTargetPos__Fv(), &self->pos);

    if (!HUDHELP_IsHelpShowing__Fv() && distSq <= 1.0f) {
        char *text = GetStr__Fi(0xA74);

        HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
        if (HUD_PromptGetLastInput__FPCc(text) == 1)
            Kitten_Reset__FP4Moby(self);
    }
}
