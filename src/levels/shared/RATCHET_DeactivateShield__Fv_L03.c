struct Ratchet;
struct Moby;
extern struct Ratchet *D_L03_295F78;
extern void RATCHET_ActivateShield__FP7RATCHETP4Moby(struct Ratchet *ratchet, struct Moby *shield);

void RATCHET_DeactivateShield__Fv(void)
{
    RATCHET_ActivateShield__FP7RATCHETP4Moby(D_L03_295F78, 0);
}
