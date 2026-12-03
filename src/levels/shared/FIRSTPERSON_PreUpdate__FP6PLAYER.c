struct Player {
    unsigned char reserved[0x6A4];
    float field_of_view;
};

extern float CAMERA_GetDefaultFov__Fv(void);

void FIRSTPERSON_PreUpdate__FP6PLAYER(struct Player *player)
{
    player->field_of_view = CAMERA_GetDefaultFov__Fv();
}
