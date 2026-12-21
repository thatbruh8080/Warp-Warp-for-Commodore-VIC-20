/* One arcade tick is 16.5 ms. The two VICs have different frame rates. */
typedef unsigned char u8;
void start_scene(void);
void sync_video(void);
void sound_tick(void);
void erase_shot(void);
void move_shot(void);
u8 next_cue(void);
static u8 delay,phase;
u8 play_tick(void);
static void tick(void) {
    switch (play_tick()) {
    case 1: return;
    case 2:
        start_scene();
        delay = 0;
    }
    erase_shot();
    if (!delay) {
        delay = next_cue();
        if (!delay) {
            start_scene();
            delay = next_cue();
        }
    }
    --delay;
    sound_tick();
    move_shot();
}
void main(void) {
    start_scene();
    phase = delay = 0;
    for (;;) {
        sync_video();
        tick();
#ifdef NTSC
        phase += 1;
#else
        phase += 42;
#endif
        if (phase >= 199) {
            phase -= 199;
            tick();
        }
    }
}
