# Controller Area Network (CAN)

## 1. What is CAN?
CAN stands for Controller Area Network. It is a communication protocol that all>
CAN (Controller Area Network) was developed by Bosch in the 1980s.

## 2. Why CAN?
In a car, multiple ECUs (Engine, ABS (Anti-Lock Braking System), Dashboard, and Airbag) need to share information.
Without CAN, each ECU would require separate point-to-point wires, making the wiring complex, costly, heavy, and difficult to maintain.
CAN solves this problem by allowing all ECUs to communicate through a common bus.

**Real-Life Example:** Imagine a teacher making an announcement in a classroom. All students can hear it, but only students who need that information pay attention.

Similarly, in CAN, one ECU sends a message, all connected ECUs can receive it, but only interested ECUs process it.

**[ One ECU sends → All ECUs receive → Interested ECUs process ]**

<img width="709" height="328" alt="Screenshot from 2026-12-21 16-14-54" src="https://github.com/user-attachments/assets/a2a61f98-a72e-4950-8d77-65e4019738aa" />


- **Developed by:** CAN was developed by the German company Robert Bosch in the late 1980s for automotive communication.
- **Multi-Master:** Multiple ECUs can send messages independently on the same CAN Bus.
- **Serial Communication:** Data is transmitted one bit at a time.
- **High Speed:** Classical CAN supports data rates up to 1 Mbps (1 million bits per second).
- **Error Detection:** CAN can detect communication errors during data transmission.
- **Error Confinement:** CAN limits the effect of faulty nodes to protect the overall network.

## Features
1. Low Cost: Reduces wiring complexity and overall system cost.
2. High Robustness: Works reliably in electrically noisy environments.
3. High Speed: Supports data rates up to 1 Mbps in Classical CAN.
4. Reliability: Provides excellent error detection and error confinement mechanisms.
5. Automatic Retransmission: Faulty or corrupted messages can be retransmitted automatically.
6. Bus Disconnection: A faulty node can automatically disconnect itself from the bus to prevent disturbing other nodes.
7. Functional Addressing: CAN messages use identifiers (IDs) instead of source and destination addresses. The ID indicates the message type and its priority.
8. Broadcast Communication: One ECU sends a message, all connected ECUs can receive it, but only interested ECUs process it.


<img width="995" height="536" alt="Screenshot from 2026-12-21 17-00-10" src="https://github.com/user-attachments/assets/ba95c4d0-67aa-4356-8f05-afe36cf68dac" />


1. It's a Broadcast Type of Bus.
2. All devices can hear the transmission 
3. No way to send a data specifically to a node by its address or something 
4. All nodes will pick up the traffic on the bus
5. CAN connects multiple nodes through a common bus, allowing them to communicate without requiring a central controller.


<img width="1241" height="1003" alt="Screenshot from 2026-12-21 17-13-42" src="https://github.com/user-attachments/assets/4d5e0d9f-3a6d-4a36-840d-7ac8cce7c087" />

1. MCU (Microcontroller)
- Contains a CAN Controller.
- Generates and receives digital data.
- CAN Controller manages CAN communication.
2. CAN Transceiver
- Converts digital signals into differential signals (CAN_H and CAN_L).
- Converts received differential signals back into digital signals.
3. CAN Bus (CAN_H and CAN_L)
- Two wires used for communication.
- CAN_H and CAN_L carry differential signals.
- These wires connect multiple ECUs.


  **CAN_TX** Digital data going from CAN Controller to Transceiver. **CAN_RX** Digital data coming from Transceiver to CAN Controller. **CAN_H & CAN_L** Two physical wires carrying differential signals.
  
<img width="1920" height="1080" alt="Screenshot from 2026-12-21 17-11-32" src="https://github.com/user-attachments/assets/64211348-0340-4426-9e92-75e516b78d27" />

<img width="1679" height="996" alt="Screenshot from 2026-12-21 17-31-37" src="https://github.com/user-attachments/assets/a4732e4c-cb34-491a-b4f4-44c3498ede8d" />

**Single-Ended Signalling:**

Electrical noise can disturb the signal, causing the receiver to read the wrong data (0 or 1).

**Differential Signalling:**

Both wires receive the same noise. The receiver checks the voltage difference between the two wires, which helps reduce the noise effect.

Therefore, Differential Signalling provides better noise immunity.





