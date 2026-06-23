# c-power-manager

A lightweight, bare-metal power management state machine written in pure C (C99). This driver is completely decoupled from any specific MCU silicon, making it 100% portable across ARM Cortex-M, AVR, ESP32, or POSIX-compliant environments.

Developed under strict industrial standards: zero hardware delays, minimal RAM footprint, and fully event-driven execution using functional pointer callbacks.

## Features

- **State-driven Low Power Escalation**: Automatic transitions between `RUN`, `IDLE`, and `DEEP_SLEEP` modes based on inactivity cycles.
- **Hardware-Agnostic Architecture**: Binds to real silicon via a configuration structure containing execution callbacks.
- **Asynchronous Hardware Wake-up**: Native support for External Interrupts (IRQ) to restore clock systems instantly from deep sleep.
- **Zero-Block Design**: No software loops inside the state updater; integrates cleanly inside any cooperative bare-metal scheduler or RTOS task loop.

## Architecture & API

The driver manages power states internally via an encapsulation model. The system exposes an immutable public API for integration:

```c
void power_init(const power_config_t *config);
void power_update(void);
void power_notify_activity(void);
void power_trigger_hardware_interrupt(void);
power_state_t power_get_current_state(void);
```

## How to Test Locally (Ubuntu/Linux Simulator)

The repository includes a simulation layer (`main.c`) that mocks peripheral clock gating and hardware sleep cycles inside RAM using console logs.

### Compilation

Compile the project utilizing the provided native Makefile:

```bash
make
```

### Execution

Run the simulation binary:

```bash
./power_sim
```

To clear generated object files and binaries:

```bash
make clean
```

## Commercial Implementation

For custom integration guidelines, production-ready target deployments, or to purchase the commercial version containing full validation test suites, optimization matrices, and ready-to-run architecture wrappers, visit the distribution channel:


