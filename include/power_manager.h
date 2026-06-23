#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    POWER_STATE_RUN = 0,
    POWER_STATE_IDLE,
    POWER_STATE_SLEEP
} power_state_t;

typedef void (*power_action_callback_t)(void);

typedef struct {
    uint32_t timeout_to_idle;
    uint32_t time_out_to_sleep;
    power_action_callback_t on_enter_idle;
    power_action_callback_t on_enter_sleep;
    power_action_callback_t on_wakeup;
} power_config_t;

void power_init(const power_config_t *config);
void power_update(void);
void power_notify_activity(void);
void power_trigger_hardware_interrupt(void);
power_state_t power_get_current_state(void);

#endif