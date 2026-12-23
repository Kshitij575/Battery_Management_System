# DMA (Direct Memory Access) — STM32F407VGT6 Notes

These are my notes on **DMA (Direct Memory Access)** focusing on the **STM32F407VGT6** microcontroller. I have documented the bus architecture, streams, channels, arbiter, request mapping, and transfer modes along with the reference diagrams.

---

## What is DMA?

**DMA (Direct Memory Access)** is a dedicated hardware peripheral inside the microcontroller that allows data to be transferred directly between peripherals (like ADC, UART, SPI, I2C) and memory (SRAM/Flash) — or from memory to memory — without continuous intervention from the CPU.

If there is no DMA, CPU has to execute `Load` and `Store` instructions for every single transfer but with DMA, CPU just configures the DMA controller once (source address, destination address, data length, direction) and lets the DMA handle the entire transfer in the background.

## Why Use DMA?

- **Frees up the CPU:** The processor can perform other tasks while data transfers happen in the background.
- **Faster & More Efficient Transfers:** Eliminates the overhead of CPU polling or firing an interrupt for every single byte.

---

## Bus Architecture & Masters/Slaves (STM32F407VGT6)

When there is **no DMA**, the CPU uses `Load` and `Store` instructions to move data between memory and peripherals. A slave peripheral cannot move data asynchronously on its own, though it can generate asynchronous events (requests/interrupts).

The **STM32F407VGT6** has a **32-bit multilayer AHB bus matrix** that interconnects **8 Masters** and **7 Slaves**:

### 8 Masters
1. Cortex-M4 **I-bus**
2. Cortex-M4 **D-bus**
3. Cortex-M4 **S-bus**
4. **DMA1** memory bus
5. **DMA2** memory bus
6. **DMA2** peripheral bus
7. **Ethernet** DMA bus
8. **USB OTG HS** DMA bus

### 7 Slaves
1. Internal Flash memory **I-Code bus**
2. Internal Flash memory **D-Code bus**
3. Main Internal **SRAM1 (112 KB)**
4. Auxiliary Internal **SRAM2 (16 KB)**
5. **AHB1** peripherals (including AHB-to-APB bridges & APB peripherals)
6. **AHB2** peripherals
7. **FSMC** (Flexible Static Memory Controller)

---

## DMA Controller Overview

![Figure 32. DMA block diagram](Images/DMA_Block_Diagram.png)

- The **DMA controller** is an **AMBA master module** present in the microcontroller.
- It has **three ports**:
  1. **Slave port:** Used by the CPU for DMA programming/configuration (`AHB slave programming interface`).
  2. **Two master ports (Peripheral port & Memory port):** Allow the DMA to initiate data transfers between different slave modules.
- Each DMA controller has **8 streams** (`STREAM 0` to `STREAM 7`), each with its own dedicated **FIFO**.
- Each stream acts like a **highway / path** between the source and destination, providing a **uni-directional transfer link**.
- Each stream can be configured in one of three transfer directions:
  1. **Memory to Peripheral**
  2. **Peripheral to Memory**
  3. **Memory to Memory** *(available only on the **DMA2** controller)*
- Each stream is associated with a DMA request that can be selected out of **8 possible channel requests**.

---

## Channel Selection

Each stream can select 1 DMA request out of **8 possible channel requests** (`CH0` to `CH7`). This selection is controlled by the **`CHSEL[2:0]`** bits (bits 27:25) in the **`DMA_SxCR`** (Stream Configuration) register.

![Figure 35. Channel selection](Images/Channel.png)

- The 8 requests from peripherals (TIM, ADC, SPI, I2C, etc.) are independently connected to each channel depending on the microcontroller's product implementation.
- The DMA controller request mapping is fixed in hardware and can be looked up in the **Reference Manual** request mapping tables.
- In **Memory-to-Memory** data transfers, channels are **not used** (channels are only for peripherals), so any stream can be used for memory-to-memory transfers.

### DMA1 & DMA2 Request Mapping Tables

![Table 43. DMA1 Request Mapping](Images/DMA1_Map.png)

![Table 43 Continued & Table 44. DMA2 Request Mapping](Images/DMA2_Map.png)

---

## Arbiter (Priority Management)

The **Arbiter** manages the 8 DMA stream requests based on their priority for each of the two AHB master ports and launches the peripheral/memory access sequences.

Priorities are managed in **two ways**:

### 1. Software Priority
Each stream's priority can be configured in the **`DMA_SxCR`** register. There are four priority levels:
- **Very high priority**
- **High priority**
- **Medium priority**
- **Low priority**

### 2. Hardware Priority
If two stream requests have the **same software priority**, the stream with the **lower stream number** takes priority.
- *Example:* **Stream 0** takes priority over **Stream 1**.

---

## Peripheral-to-Memory Mode

![Figure 36. Peripheral-to-memory mode](Images/P2M.png)

- Each stream's **FIFO** has a space of **4 words (16 bytes)** *(each slot holds up to 4 bytes / 1 word)*.
- In Peripheral-to-Memory mode, there are **2 modes** of data transfer:
  1. **Direct Mode:** FIFO is used **without** a threshold.
  2. **FIFO Mode:** FIFO is used **with** a threshold.
- In **Direct Mode**, the FIFO threshold level is not used. After each single data transfer from the peripheral to the FIFO, the data is immediately stored into the destination (memory).
- In **FIFO Mode**, data is stored into the destination only when the configured **FIFO threshold level** is reached.
- Each stream has its own FIFO configuration register (`DMA_SxFCR`). The threshold level is set using **`FTH[1:0]`** (bits 1:0):

| `FTH[1:0]` | Threshold Level |
| :---: | :--- |
| `00` | 1/4 full FIFO |
| `01` | 1/2 full FIFO |
| `10` | 3/4 full FIFO |
| `11` | Full FIFO |

---

## Memory-to-Peripheral Mode

![Figure 37. Memory-to-peripheral mode](Images/M2P.png)

In **Memory-to-Peripheral mode**, data flows in the reverse direction: from the **memory source** (e.g., SRAM/Flash array) through the AHB memory port into the stream's FIFO, and out via the AHB peripheral port to the **peripheral destination** (e.g., UART TX, SPI TX, DAC).

- Just like Peripheral-to-Memory mode, it supports both **Direct Mode** and **FIFO Mode**:
  - In **Direct Mode**, once the stream is enabled, the DMA immediately pre-loads the first data item from memory into the FIFO so it is ready to be pushed out as soon as the peripheral sends its DMA request (`REQ_STREAMx`).
  - In **FIFO Mode**, the DMA fills the FIFO from memory up to the threshold level configured in `FTH[1:0]` before pausing memory reads, whenever the peripheral triggers a request and pops data out (dropping the FIFO level below the threshold), the arbiter schedules the next memory read burst to refill it.