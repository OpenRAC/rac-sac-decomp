/* SludgeArmor_EmitSmoke__FfPC7MATRIX4 -- 108 bytes. LEVEL3.REL:0x150218 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x150218 (112 bytes linked)
 *
 * Ported from src/levels/01_pokitaru/LEVEL_01_1D1BD0.c; the two bodies are
 * identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

extern char D_L03_00297520[];
extern int D_L03_002D8E78;
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(int *, int *, int, float, float);

struct Header {
    int code;
    float constant;
    float fraction;
    void *data;
};

struct Tail {
    int global;
    int zero;
};

void SludgeArmor_EmitSmoke__FfPC7MATRIX4(float strength, int code)
{
    struct Header header;
    struct Tail tail;
    header.constant = 0.0872664675116539f;
    header.code = code;
    tail.zero = 0;
    header.data = D_L03_00297520;
    header.fraction = 0.25f;
    tail.global = D_L03_002D8E78;
    EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(&tail.global, &header.code, (int)strength, 0.0f, 0.0f);
}
