# 🛠️ STM32L152 Real-Time Sensor Monitor

An advanced, real-time embedded firmware application designed for the **STM32L152** microcontroller. Powered by **FreeRTOS**, this project implements a robust multitasking architecture to concurrently monitor, process, and log data from hardware temperature and distance sensors.

It serves as a production-grade demonstration of task scheduling, resource synchronization, interrupt handling, and low-level peripheral interfacing using the **STM32 HAL** framework.

---

## 🚀 Key Features

- **Deterministic Multitasking** – FreeRTOS-based architecture that manages independent sensor tasks, data processing, and telemetry.
- **Thread-Safe Resource Sharing** – Uses **Mutexes** and synchronization primitives to prevent race conditions while accessing shared peripherals.
- **Interrupt-Driven Event Handling** – Interrupt Service Routines (ISR) ensure fast response to hardware events.
- **Modular Driver Architecture** – Separate hardware abstraction layers for temperature and distance sensors.
- **Robust Error Handling** – Detects task stack overflows and peripheral communication failures.

---

## 💻 Tech Stack

| Component | Technology | Description |
|-----------|------------|-------------|
| **Language** | Embedded C | Optimized firmware development |
| **Microcontroller** | STM32L152 | ARM Cortex-M3 Ultra-Low-Power MCU |
| **RTOS** | FreeRTOS | Preemptive real-time task scheduling |
| **Framework** | STM32 HAL | Hardware Abstraction Layer |
| **IDE** | STM32CubeIDE | Development environment |
| **Compiler** | GCC | Embedded toolchain |

---

## 📂 Project Structure

```text
stm32-freertos-data-logger/
├── Core
│   ├── Inc
│   │   ├── FreeRTOSConfig.h
│   │   ├── distance_sensor.h
│   │   ├── temperature_sensor.h
│   │   ├── mutex.h
│   │   └── main.h
│   │
│   └── Src
│       ├── main.c
│       ├── freertos.c
│       ├── distance_sensor.c
│       ├── temperature_sensor.c
│       └── mutex.c
│
└── Drivers
    └── STM32L1xx_HAL_Driver
```

### Core Components

| File | Purpose |
|------|---------|
| **main.c** | Hardware initialization and RTOS startup |
| **freertos.c** | Task creation, priorities, and scheduler configuration |
| **distance_sensor.c** | Distance sensor driver implementation |
| **temperature_sensor.c** | Temperature sensor driver implementation |
| **mutex.c** | Mutex creation and synchronization utilities |

---

## ⚙️ System Architecture

```text
                 +----------------------+
                 |      FreeRTOS        |
                 +----------+-----------+
                            |
      +---------------------+---------------------+
      |                     |                     |
+-------------+      +--------------+     +--------------+
| Temp Task   |      | Distance Task|     | Logger Task  |
+------+------+      +------+-------+     +------+-------+
       |                    |                    |
       +---------+----------+--------------------+
                 |
              Mutex
                 |
        +--------+--------+
        | STM32 HAL Layer |
        +--------+--------+
                 |
      +----------+----------+
      |                     |
Temperature Sensor   Distance Sensor
```

---

## 🛠️ Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/yael3222664-alt/stm32-freertos-data-logger.git
cd stm32-freertos-data-logger
```

### 2. Import into STM32CubeIDE

1. Open **STM32CubeIDE**
2. Select **File → Import**
3. Choose **Existing Projects into Workspace**
4. Select the cloned repository
5. Click **Finish**

---

## ▶️ Build & Flash

1. Connect the **STM32L152** board using an **ST-LINK** debugger.
2. Click **Build** (🔨) or press **Ctrl+B**.
3. Click **Run / Flash** (▶️) to program the firmware onto the board.

---

## 🎯 Learning Objectives

This project demonstrates:

- FreeRTOS task management
- Real-time scheduling
- Mutex synchronization
- Interrupt handling (ISR)
- STM32 HAL peripheral programming
- Modular embedded software architecture
- Embedded C best practices

---

## 📄 License

This project is intended for educational and portfolio purposes.
