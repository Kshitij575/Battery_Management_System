# Interfacing I2C between STM32 and ESP32

1. Used UART for giving 0(off) or 1(on) as input for LED state change to stm32(master).
2. By I2C bus between STM(Master) and ESP(Slave) communication is established.
3. STM sends input data to esp and recieves back whats been shared.(0->led gets off, 1->led gets on).
4. ESP changes state of led according to input.
5. ESP transmits state of led back to stm through i2c bus.(led on/led off).
6. STM transmit "led on" or "led off" back to putty.

# Interfacing flow
putty -> uart-> STM32 -> I2C Bus -> ESP32 -> arduino serial monitor

# hardware connection
  
  For STM(Master)- PB6 is SCL
                   PB7 is SDA

  For ESP(Slave)-  D21 is SDA
                   D22 is SCL

  for UART- 
  - ttl adapter's rx to stm's tx.
  - ttl adapter;s tx to rx of stm.     

  All three are on common ground.

  ## Screenshots And Photos

<img width="1000" height="1450" alt="i2c_circuit_photo" src="https://github.com/user-attachments/assets/ed975dfb-6860-4c5e-bb66-0f133415fd0b" />


  <img width="1345" height="590" alt="Screenshot from 2026-12-14 17-14-48" src="https://github.com/user-attachments/assets/55110a66-14ce-47b8-8368-c36b79bd228d" />

