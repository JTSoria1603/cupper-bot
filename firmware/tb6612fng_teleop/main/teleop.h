#pragma once
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int speed;
    int sign[4];
    char motion;
    bool dual;
    int64_t deadline;
} control_t;

#define CONTROL_INIT { .speed = 60, .sign = {1, 1, 1, 1} }

static inline int wheel_speed(const control_t *s, int wheel)
{
    int power = s->speed * s->sign[wheel];
    if (s->dual && wheel >= 2) return 0;
    switch (s->motion) {
    case 'w': return power;
    case 's': return -power;
    case 'a': return wheel == 0 || wheel == 3 ? -power : power;
    case 'd': return wheel == 0 || wheel == 3 ? power : -power;
    case 'q': return wheel % 2 ? power : -power;
    case 'e': return wheel % 2 ? -power : power;
    case 'i': return wheel == 0 ? power : 0;
    case 'k': return wheel == 0 ? -power : 0;
    case 'o': return wheel == 1 ? power : 0;
    case 'l': return wheel == 1 ? -power : 0;
    default: return 0;
    }
}

// Only a motion key can extend the deadline. Times are in microseconds.
static inline bool update(control_t *s, unsigned char input, int64_t now)
{
    bool expired = s->motion && now >= s->deadline;
    if (expired) s->motion = 0;
    int key = tolower(input);
    switch (key) {
    case '1': case '2': case '3': case '4':
        s->sign[key - '1'] *= -1;
        break;
    case 'm': if (s->speed < 100) s->speed += 5; break;
    case 'n': if (s->speed > 10) s->speed -= 5; break;
    case 't':
        s->dual = !s->dual;
        s->motion = 0;
        break;
    case 'z': case 'x':
        if (s->dual) s->sign[key == 'x'] *= -1;
        else if (key == 'x') s->motion = 0;
        break;
    case ' ': case 3: s->motion = 0; break;
    case 'q': case 'e':
        if (s->dual) {
            s->motion = 0;
            break;
        }
        goto move;
    case 'i': case 'k': case 'o': case 'l':
        if (!s->dual) return expired;
        goto move;
    case 'w': case 'a': case 's': case 'd':
    move:
        s->motion = key;
        s->deadline = now + (s->dual ? 200000 : 250000);
        break;
    default: return expired;
    }
    return true;
}
