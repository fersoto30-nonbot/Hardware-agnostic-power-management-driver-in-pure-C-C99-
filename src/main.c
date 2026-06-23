#include "../include/power_manager.h"
#include <stdio.h>

void mihardware_alentrarenidle(void) {
    printf("[HARDWARE] Disabling secondary peripheral clocks...\n");
}

void mihardware_alentrarensleep(void) {
    printf("[HARDWARE] !!! DEEP SLEEP !!! CPU Core halted. Waiting for HW IRQ...\n");
}

void mihardware_aldespertar(void) {
    printf("[HARDWARE] WAKE UP! System clocks restored to 100%%.\n");
}

int main(void) {
    
    power_config_t mi_config;
    mi_config.timeout_to_idle = 3;
    mi_config.time_out_to_sleep = 6;
    mi_config.on_enter_idle = mihardware_alentrarenidle;
    mi_config.on_enter_sleep = mihardware_alentrarensleep;
    mi_config.on_wakeup = mihardware_aldespertar;

    power_init(&mi_config);

    printf("[SYSTEM] --- Power Manager Simulation Started ---\n\n");

    printf("[STEP 1] Running system activity ticks...\n");
    for (int i = 0; i < 4; i++) {
        printf("Tick %d - Current State: %d\n", i + 1, power_get_current_state());
        power_update();
    }

    printf("\n[STEP 2] Simulating user interaction (Activity Notification)...\n");
    power_notify_activity();
    printf("Current State after activity: %d\n", power_get_current_state());

    printf("\n[STEP 3] Leaving system idle to enter Deep Sleep...\n");
    for (int i = 0; i < 8; i++) {
        printf("Tick %d - Current State: %d\n", i + 1, power_get_current_state());
        power_update();
    }

    printf("\n[STEP 4] Simulating Hardware Interrupt (External Wake-up IRQ)...\n");
    power_trigger_hardware_interrupt();
    printf("Current State after IRQ: %d\n", power_get_current_state());

    printf("\n[SYSTEM] --- Simulation Finished Successfully ---\n");
    return 0;
}
