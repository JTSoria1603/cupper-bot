#include <assert.h>
#include "main/teleop.h"

static void check(control_t *state, char key, int fl, int fr, int rl, int rr)
{
    update(state, key, 0);
    int expected[] = {fl, fr, rl, rr};
    for (int i = 0; i < 4; ++i)
        assert(wheel_speed(state, i) == state->speed * expected[i]);
}

int main(void)
{
    control_t state = CONTROL_INIT;
    assert(state.speed == 60);
    check(&state, 0, 0, 0, 0, 0);
    check(&state, 'W', 1, 1, 1, 1);
    check(&state, 's', -1, -1, -1, -1);
    check(&state, 'a', -1, 1, 1, -1);
    check(&state, 'd', 1, -1, -1, 1);
    check(&state, 'q', -1, 1, -1, 1);
    check(&state, 'e', 1, -1, 1, -1);
    check(&state, '1', -1, -1, 1, -1);
    check(&state, '1', 1, -1, 1, -1);
    update(&state, 'm', 249999);
    assert(state.motion && state.speed == 65);
    assert(update(&state, 0, 250000) && !state.motion);
    check(&state, 'w', 1, 1, 1, 1);
    check(&state, 'x', 0, 0, 0, 0);
    check(&state, 't', 0, 0, 0, 0);
    check(&state, 'a', -1, 1, 0, 0);
    check(&state, 'i', 1, 0, 0, 0);
    check(&state, 'k', -1, 0, 0, 0);
    check(&state, 'o', 0, 1, 0, 0);
    check(&state, 'l', 0, -1, 0, 0);
    check(&state, 'x', 0, 1, 0, 0);
    assert(update(&state, 0, 200000) && !state.motion);
    for (int i = 0; i < 30; ++i) update(&state, 'm', 0);
    assert(state.speed == 100);
    for (int i = 0; i < 30; ++i) update(&state, 'n', 0);
    assert(state.speed == 10);
}
