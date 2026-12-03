struct ArenaBehavior {
    unsigned char reserved[0x14];
    float remaining;
};

extern void CountdownTimer__13ArenaBehaviorPff(struct ArenaBehavior *behavior, float *timer, float elapsed);

void Timestep__15Tyranoid_Flinchf(struct ArenaBehavior *behavior, float elapsed)
{
    CountdownTimer__13ArenaBehaviorPff(behavior, &behavior->remaining, elapsed);

    if (behavior->remaining <= 0.0f)
        behavior->remaining = 0.0f;
}
