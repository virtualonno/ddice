int main(void)
{
    if (FRAMES_PER_SECOND == 50) SetVideoMode(MODE_PAL);
    init_game_systems();
    run_game();
}
