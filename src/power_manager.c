#include "../include/power_manager.h"
#include <stddef.h>

static power_state_t current_state;
static power_config_t saved_config;
static uint32_t inactivity_counter;

void power_init(const power_config_t *config) {
    if (config == NULL) {
        return;
    }
    saved_config = *config;
    inactivity_counter = 0;
    current_state = POWER_STATE_RUN;
}

power_state_t power_get_current_state(void) {
    return current_state;
}

void power_update(void) {
    if (current_state == POWER_STATE_SLEEP) {
        return;
    }

    inactivity_counter++;

    if (current_state == POWER_STATE_RUN) {
        if (inactivity_counter >= saved_config.timeout_to_idle) {
            current_state = POWER_STATE_IDLE;
            if (saved_config.on_enter_idle != NULL) {
                saved_config.on_enter_idle();
            }
        } 
    }
    else if (current_state == POWER_STATE_IDLE) {
        if (inactivity_counter >= saved_config.time_out_to_sleep) {
            current_state = POWER_STATE_SLEEP;   
            if (saved_config.on_enter_sleep != NULL) {
                saved_config.on_enter_sleep();
            }
        }
    }
}

void power_trigger_hardware_interrupt(void) {
    if (current_state == POWER_STATE_SLEEP) {
        current_state = POWER_STATE_RUN;
        inactivity_counter = 0;
        if (saved_config.on_wakeup != NULL) {
            saved_config.on_wakeup();
        }
    }
}

void power_notify_activity(void) {
    inactivity_counter = 0;
    if (current_state != POWER_STATE_RUN) {
        current_state = POWER_STATE_RUN;
        if (saved_config.on_wakeup != NULL) {
            saved_config.on_wakeup();
        }
    }
}