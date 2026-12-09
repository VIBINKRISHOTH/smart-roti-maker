/*
 * Generic non-blocking multi-axis homing example.
 *
 * Written from scratch for illustration. Not production code.
 * Hardware access goes through the four hooks below, which the
 * board support layer implements.
 */
#include <stdint.h>
#include <stdbool.h>

#define NUM_AXES 3

typedef enum { AXIS_IDLE, AXIS_HOMING, AXIS_HOMED } axis_state_t;

typedef struct {
    axis_state_t state;
    uint32_t     last_step_us;
    uint32_t     step_interval_us;
} axis_t;

/* hardware hooks (implemented elsewhere) */
extern uint32_t micros(void);                   /* free-running microsecond timer */
extern bool     home_switch_active(int axis);   /* active-LOW handled inside */
extern void     step_pulse(int axis);           /* one STEP pulse */
extern void     set_dir_toward_home(int axis);

static axis_t axes[NUM_AXES];

void homing_start(uint32_t step_interval_us)
{
    for (int i = 0; i < NUM_AXES; i++) {
        axes[i].state            = AXIS_HOMING;
        axes[i].step_interval_us = step_interval_us;
        axes[i].last_step_us     = micros();
        set_dir_toward_home(i);
    }
}

/* Call this every loop iteration or RTOS tick. Returns true when all axes are homed. */
bool homing_update(void)
{
    bool all_homed = true;
    uint32_t now = micros();

    for (int i = 0; i < NUM_AXES; i++) {
        axis_t *a = &axes[i];

        if (a->state == AXIS_HOMING) {
            if (home_switch_active(i)) {
                a->state = AXIS_HOMED;
            } else if ((uint32_t)(now - a->last_step_us) >= a->step_interval_us) {
                step_pulse(i);
                a->last_step_us = now;
            }
        }

        if (a->state != AXIS_HOMED) {
            all_homed = false;
        }
    }
    return all_homed;
}
