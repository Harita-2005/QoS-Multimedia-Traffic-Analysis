# Quality of Service (QoS) Mechanisms for Multimedia Traffic Using ns-3

## Project Overview

This project investigates Quality of Service (QoS) mechanisms for multimedia traffic using the ns-3 network simulator and C++.

The simulation compares First-In First-Out (FIFO) and Fair Queuing Controlled Delay (FQ-CoDel) queue disciplines in a bandwidth-constrained network carrying multimedia and background UDP traffic.

Network performance is evaluated using throughput, packet loss and average end-to-end delay through the ns-3 FlowMonitor module.

## Objectives

- Simulate multimedia traffic under network congestion.
- Configure different QoS queue disciplines.
- Study FIFO and FQ-CoDel traffic management mechanisms.
- Analyse bottleneck link performance.
- Evaluate throughput, packet loss and average delay.
- Investigate the impact of queue management on multimedia communication.

## Technologies Used

- ns-3 Network Simulator
- C++
- Ubuntu Linux / WSL
- CMake
- IPv4 Networking
- UDP/IP
- ns-3 Traffic Control Module
- ns-3 FlowMonitor

## Network Architecture

The simulation consists of four network nodes:

- Sender 1: Multimedia traffic source
- Sender 2: Background traffic source
- Intermediate router
- Destination receiver

Both traffic sources communicate with the receiver through a shared bandwidth-constrained bottleneck link.

Network topology:

    Multimedia Sender ----\
                           Router ---- Receiver
    Background Sender ----/

## QoS Mechanisms

### FIFO (First-In First-Out)

FIFO processes packets in their arrival order without differentiating between traffic flows.

During congestion, delay-sensitive multimedia packets may experience increased queuing delay.

### FQ-CoDel (Fair Queuing Controlled Delay)

FQ-CoDel combines flow-based packet scheduling with active queue management to control excessive queuing delay and improve fairness among traffic flows.

The simulation provides configurable queue discipline selection for comparative analysis.

## Simulation Parameters

| Parameter | Configuration |
|---|---|
| Network Simulator | ns-3 |
| Number of Nodes | 4 |
| Transport Protocol | UDP |
| Access Link Capacity | 10 Mbps |
| Access Link Delay | 2 ms |
| Bottleneck Link Capacity | 2 Mbps |
| Bottleneck Link Delay | 20 ms |
| Multimedia Traffic Rate | 1 Mbps |
| Background Traffic Rate | 2 Mbps |
| Packet Size | 1000 bytes |
| Multimedia Destination Port | 5000 |
| Background Destination Port | 6000 |
| Traffic Duration | 1–9 seconds |
| Simulation Duration | 10 seconds |
| Queue Disciplines | FIFO and FQ-CoDel |

## Implementation Methodology

1. Create multimedia sender, background sender, router and receiver nodes.
2. Configure point-to-point access and bottleneck links.
3. Install the IPv4 protocol stack.
4. Assign IP addresses and configure routing.
5. Configure FIFO or FQ-CoDel queue discipline.
6. Generate multimedia and background UDP traffic using OnOff applications.
7. Collect flow-level statistics using FlowMonitor.
8. Analyse and compare network performance.

## Performance Metrics

### Throughput

Throughput represents the amount of successfully received data per unit time.

Throughput = Received Bits / Measured Flow Duration

### Average Delay

Average Delay = Total Packet Delay / Received Packets

This metric represents the average end-to-end latency experienced by received packets.

### Packet Loss

Packet loss statistics are obtained from FlowMonitor to evaluate packet delivery performance under congestion.

## Recorded Simulation Results

The original laboratory terminal outputs recorded the following values:

| Metric | FIFO | FQ-CoDel |
|---|---:|---:|
| Flow 1 Packets Sent | 1999 | 1999 |
| Flow 1 Packets Received | 1112 | 1112 |
| Flow 1 Packets Lost | 887 | 887 |
| Flow 1 Throughput | 1061.27 Kbps | 1061.27 Kbps |
| Flow 1 Average Delay | 694.576 ms | 694.576 ms |
| Flow 2 Packets Sent | 999 | 999 |
| Flow 2 Packets Received | 974 | 974 |
| Flow 2 Packets Lost | 25 | 25 |
| Flow 2 Throughput | 949.525 Kbps | 949.525 Kbps |
| Flow 2 Average Delay | 433.198 ms | 433.198 ms |

The recorded results demonstrate congestion and packet queuing effects within the simulated network.

Both queue configurations produced identical recorded performance values in the original implementation.

## Build and Execution

Configure ns-3 in an Ubuntu Linux or WSL environment.

Copy the C++ source file into the scratch directory of the ns-3 installation.

Run the FIFO simulation:

    ./ns3 run "scratch/qos_multimedia --queue=Fifo"

Run the FQ-CoDel simulation:

    ./ns3 run "scratch/qos_multimedia --queue=FqCoDel"

The simulation displays transmitted packets, received packets, packet loss, throughput and average delay for the traffic flows.

## Applications

- Network Congestion Management
- Multimedia Communication
- Real-Time Traffic Analysis
- Queue Management and Packet Scheduling
- Wireless Network Performance Evaluation
- Quality of Service Studies
- LTE and 5G QoS Learning

## Scope and Limitations

The implemented topology uses point-to-point IP networking rather than an LTE or 5G radio access network.

The original queue discipline is installed on the receiver-side device of the bottleneck link. Further validation is required with the queue discipline installed on the router-side outgoing interface.

The original terminal outputs show identical FIFO and FQ-CoDel performance values. Therefore, no relative performance improvement is claimed.

Priority Queuing and Weighted Fair Queuing are discussed in the laboratory theory but are not implemented in the supplied C++ program.

The laboratory GUI is included as a visual reference.

## Future Enhancements

- Correct bottleneck queue placement.
- Perform controlled FIFO and FQ-CoDel comparisons.
- Evaluate jitter and packet delivery ratio.
- Investigate different traffic loads and queue sizes.
- Implement additional queue management mechanisms.
- Extend the simulation toward cellular network QoS analysis.

## Conclusion

This project demonstrates practical implementation of multimedia traffic generation, network congestion modelling, queue discipline configuration and FlowMonitor-based performance analysis using ns-3.

The simulation provides a foundation for understanding Quality of Service, packet scheduling and traffic management in modern communication networks.
