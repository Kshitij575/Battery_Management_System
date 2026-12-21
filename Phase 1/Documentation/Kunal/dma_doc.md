### DMA - Direct Memory Access
  - DMA is dedicated hardware peripheral that can directly transfer data between memory and peripheral without CPU involvement.
  - Data transfer can happen between - Memory to peripheral, Peripheral to memory ,Memory to memory, Peripheral to peripheral

### WHY DMA?
  - Without DMA, high speed peripherals like ADC,SPI, high baud UART forces CPU into continuous polling.

### DMA Transfer lifecycle
  - Configuration: CPU writes the source address, destination address, transfer direction, and transfer count into the DMA controller registers.
  - Request: When ready to send or receive data, the I/O peripheral asserts a DMA request signal.
  - Arbitration: The DMA controller requests bus access, the bus arbiter grants control without corrupting ongoing CPU cycles.
  - Data Transfer: DMA moves data directly between peripheral and RAM, updating the memory pointer and decrementing the transfer counter automatically.
  - Completion: When the counter hits 0, DMA releases the bus and triggers an interrupt to notify the CPU.

### DMA Block Diagram (Arbiter/ Streams/ Channels)
<img width="851" height="955" alt="f33aa267-8f5b-4977-b6a5-0472168bb420" src="https://github.com/user-attachments/assets/3a29e429-9953-48e3-ac4c-e3f54cf42c12" />

  1. The DMA controller is an AMBA advanced high performance bus(AHB) MASTER Module present in the Microcontroller.
  2. DMA controller features three AHB ports
  -  A slave port for DMA programming
  -  Two master ports (peripheral and memory ports) that allows the DMA to initiate data transfer between different slaves
  3. Each DMA Controller has 8 streams
  4. Each of the 8 DMA controller streams provide a unidirectional transfer link between a source and destination.
  5. Each stream can be configured to perform:
  - memory to peripheral
  - peripheral to memory
  - memory to memory
  6. Each stream is associated with a DMA request that can be selected out of 8 possible channel requests.
<img width="795" height="616" alt="Screenshot 2026-12-21 012641" src="https://github.com/user-attachments/assets/4d7c6628-454f-4b97-9fa8-8ff7db7870f1" />

# Arbiter
  - An arbiter decides who gets access next when multiple masters compete for shared resourses.
  - In DMA, arbitration happens at two levels:
  1. Internal DMA arbitration(stream/channel Vs stream/channel): arbiter picks one based on priority.
  2. System bus arbitration (DMA Vs CPU Vs other masters): when DMA and CPU hits same port (SRAM/AHB) at same time, arbiter grants cycle according to bus arbitration policy.

# Streams 
  - A stream is hardware transfer engine that actually executes a DMA transaction:
  1. Holds the state of one active transfer(Source and desitination addresses, counts,FIFO).
  2. Numbers of streams sets how many independent DMA transfers can be configured and active concurrently on that controller.

# Channels
  - Selects which peripheral request/trigger feeds the stream 




