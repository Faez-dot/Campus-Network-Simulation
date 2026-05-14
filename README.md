# NUCES Campus Network Simulation
A comprehensive network simulation project developed for the Computer Networks course at **FAST NUCES, Islamabad**. This project simulates a large-scale campus network using **OMNeT++ 6.3.0** and the **INET Framework**, comparing three primary routing methodologies: Custom Static Routing, RIP (Distance Vector), and OSPF (Link State).

## 📌 Project Overview
The simulation models a campus environment with multiple departments (**SE, EE, BBA, Admin**), a central **Core Router**, and dedicated application/DNS servers. The network is tested under various traffic profiles (**CBR** and **Bursty**) and dynamic conditions, such as link failures and recoveries, to evaluate convergence time, throughput, and reliability.

## 🏗️ Network Topology
The campus network is designed as a hierarchical star topology, centered around a main Core Router that facilitates communication between four distinct departments and a centralized server farm.

### 🖼️ Topology Diagram
*![alt text](<Screenshot 2026-05-09 232355.png>)*

### 📋 Node Configuration
The simulation consists of **21 nodes**:
- **Routers (5)**: `coreRouter` (Central Hub), `seRouter`, `eeRouter`, `bbaRouter`, and `adminRouter`.
- **End Hosts (12)**: 3 dedicated hosts per department (e.g., `seHost1-3`).
- **Servers (2)**: `dnsServer` (10.0.5.1) and `appServer` (10.0.6.1).

### 🔗 Link Characteristics
| Link Type | Connection | Data Rate | Delay | PER |
| :--- | :--- | :--- | :--- | :--- |
| **Backbone Link** | Core ↔ Dept Routers | 100 Mbps | 2 ms | 0.1% |
| **Access Link** | Dept Routers ↔ Hosts | 10 Mbps | 1 ms | — |
| **Server Link** | Core ↔ Servers | 100 Mbps | 1 ms | — |

### 🌐 IP Addressing Scheme
The addressing follows a structured **10.0.x.x** plan:
| Device Category | Node | IP Address |
| :--- | :--- | :--- |
| **Core & Servers** | `coreRouter` | 10.0.0.1 (eth0) |
| | `dnsServer` | 10.0.5.1 |
| | `appServer` | 10.0.6.1 |
| **Dept Routers** | `seRouter` | 10.0.1.254 |
| | `eeRouter` | 10.0.2.254 |
| | `bbaRouter` | 10.0.3.254 |
| | `adminRouter` | 10.0.4.254 |
| **Hosts** | SE Hosts | 10.0.1.1 – 10.0.1.3 |
| | EE Hosts | 10.0.2.1 – 10.0.2.3 |
| | BBA Hosts | 10.0.3.1 – 10.0.3.3 |
| | Admin Hosts | 10.0.4.1 – 10.0.4.3 |

---

## 🛠️ Routing Methodologies

### 1. Custom Static Routing
Implemented using a custom C++ module (`StaticRouter`) that bypasses INET's standard routing table for educational depth.

**Core Functionalities:**
- **Table Loading**: Parses a semicolon-separated `routeTable` string from `omnetpp.ini` to populate a vector of `RouteEntry` objects.
- **Longest Prefix Match (LPM)**: Performs bitwise operations to find the most specific route for a destination IP.
- **Failure Simulation**: Hardcoded simulation of the SE-Core link failure between $t=60s$ and $t=120s$, demonstrating silent packet drops in static environments.
- **Utilities**: Includes `ipToUint()` for dotted-decimal to 32-bit conversion.

### 2. RIP (Routing Information Protocol)
- **Protocol**: RIPv2 (Distance-Vector) using INET.
- **Configuration**: 30s `updateInterval`, `SplitHorizon` mode enabled.
- **Behavior**: Dynamically adapts to link failures at $t=60s$, with reconvergence visible in simulation event logs.

### 3. OSPF (Open Shortest Path First)
- **Protocol**: OSPFv2 (Link-State) using INET.
- **Mechanism**: Dijkstra algorithm for shortest path calculation.
- **Configuration**: Area 0 (Backbone) with tuned Hello/Dead intervals for rapid failure detection and recovery compared to RIP.

---

## 📂 Project Structure

| File | Description |
| :--- | :--- |
| `omnetpp.ini` | Central configuration for all simulation scenarios and parameters. |
| `src/CampusNetwork.ned` | Visual and structural definition of the campus network hierarchy. |
| `src/StaticRouter.cc` | C++ implementation of the custom static routing logic and LPM algorithm. |
| `src/TrafficGenerator.cc` | C++ implementation of the application layer for generating CBR and Bursty traffic. |
| `simulations/campus_addresses.xml` | IP address and default route configuration for INET-based simulations. |
| `results/` | Contains `.sca` and `.vec` output data for quantitative analysis. |

---

## 👥 Technical Contributions
This project was a collaborative effort by the following team members:

1. **Faez Ahmed**: **Custom Static Routing**
   - Developed the `StaticRouter` C++ class and Longest Prefix Match (LPM) logic.
   - Conducted background research on routing protocol principles.
2. **Hussnain Haider**: **RIP Protocol**
   - Configured and analyzed RIP simulations using the INET Framework.
   - Designed the network topology and performed initial results analysis.
3. **Burhan Aslam**: **OSPF Protocol**
   - Led the implementation and performance tuning of the OSPF protocol.
   - Conducted the comparative analysis and formulated final conclusions.

---

## 🚀 How to Run the Simulation

### Prerequisites
- **OMNeT++ 6.3.0** or higher.
- **INET Framework 4.5.x** installed and built.

### Steps
1. **Import Project**: Import the project folder into your OMNeT++ workspace.
2. **Build**: Ensure the project is built (Project -> Build All).
3. **Select Configuration**: Open `omnetpp.ini` and select a config:
   - `StaticRouting` / `StaticRoutingBursty`
   - `RIP_CBR` / `RIP_Bursty`
   - `OSPF_CBR` / `OSPF_Bursty`
4. **Run**: Right-click the config -> **Run As -> OMNeT++ Simulation**.
5. **View Results**: Analyze the generated `.vec` and `.sca` files in the `results/` folder using the Analysis Tool.

---

## 📈 Analysis & Conclusion
The simulation results demonstrate that while **Static Routing** provides the lowest overhead, **OSPF** significantly outperforms **RIP** in convergence time during link failures. The custom **Traffic Generator** allowed for precise stress-testing, revealing that OSPF maintains a higher Packet Delivery Ratio (PDR) under bursty traffic conditions compared to the other methods.
