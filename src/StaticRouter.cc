#include "StaticRouter.h"
#include <sstream>

Define_Module(StaticRouter);

// Convert IP string like "192.168.1.0" to a number
uint32_t StaticRouter::ipToUint(const std::string& ip)
{
    uint32_t result = 0;
    std::stringstream ss(ip);
    std::string octet;
    int shift = 24;
    while (std::getline(ss, octet, '.')) {
        result |= (uint32_t)std::stoi(octet) << shift;
        shift -= 8;
    }
    return result; 
}

// Read route entries from the ini parameter string
// Each entry format: "destIP/mask/port"
// Entries separated by semicolons
void StaticRouter::loadRouteTable(const std::string& tableStr)
{
    std::stringstream ss(tableStr);
    std::string entry;
    while (std::getline(ss, entry, ';')) {
        if (entry.empty()) continue;
        std::stringstream es(entry);
        std::string dest, mask, port;
        std::getline(es, dest, '/');
        std::getline(es, mask, '/');
        std::getline(es, port, '/');
        RouteEntry r;
        r.destNetwork = ipToUint(dest);
        r.subnetMask  = ipToUint(mask);
        r.outPort     = std::stoi(port);
        routeTable.push_back(r);
        EV_INFO << "[STATIC] Route loaded: " << dest
                << "/" << mask
                << " -> port " << r.outPort << endl;
    }
}

// Find best matching route using longest prefix match
// Returns port number, or -1 if no route found
int StaticRouter::longestPrefixMatch(uint32_t destIP)
{
    int bestPort      = -1;
    int bestPrefixLen = -1;
    for (const RouteEntry& r : routeTable) {
        if ((destIP & r.subnetMask) == r.destNetwork) {
            int prefixLen = __builtin_popcount(r.subnetMask);
            if (prefixLen > bestPrefixLen) {
                bestPrefixLen = prefixLen;
                bestPort      = r.outPort;
            }
        }
    }
    return bestPort;
}


void StaticRouter::initialize()
{
    numPorts = par("numPorts");

    pktsForwardedSignal = registerSignal("pktsForwarded");
    pktsDroppedSignal   = registerSignal("pktsDropped");
    linkUtilizationSignal = registerSignal("linkUtilization");

    fwdCount  = 0;
    dropCount = 0;

    std::string tableStr = par("routeTable").stdstringValue();
    loadRouteTable(tableStr);

    EV_INFO << "[STATIC] Initialized with "
            << routeTable.size() << " routes." << endl;
}

void StaticRouter::handleMessage(cMessage *msg)
{
    // Get destination IP from packet parameter
    if (!msg->hasPar("destIP")) {
        EV_WARN << "[STATIC] Packet has no destIP, dropping." << endl;
        emit(pktsDroppedSignal, 1L);
        dropCount++;
        bubble("DROP: no destIP");
        getDisplayString().setTagArg("t", 0,
            (std::string("Fwd:") + std::to_string(fwdCount)
             + " Drop:" + std::to_string(dropCount)).c_str());
        delete msg;
        return;
    }

    std::string destIPStr = msg->par("destIP").stringValue();
    std::string srcIPStr  = msg->hasPar("srcAddress") ? msg->par("srcAddress").stringValue() : "unknown";
    uint32_t destIP = ipToUint(destIPStr);
    int arrivalPort = msg->getArrivalGate()->getIndex();

    int outPort = longestPrefixMatch(destIP);

    if (outPort < 0) {
        EV_WARN << "[STATIC] DROP - no route: src=" << srcIPStr << " dest=" << destIPStr
                << " at t=" << simTime() << endl;
        emit(pktsDroppedSignal, 1L);
        dropCount++;
        bubble("DROP: no route");
        getDisplayString().setTagArg("t", 0,
            (std::string("Fwd:") + std::to_string(fwdCount)
             + " Drop:" + std::to_string(dropCount)).c_str());
        delete msg;
    } else if (outPort == arrivalPort) {
        EV_WARN << "[STATIC] DROP - split-horizon: src=" << srcIPStr << " dest=" << destIPStr << endl;
        emit(pktsDroppedSignal, 1L);
        dropCount++;
        bubble("DROP: split-horizon");
        getDisplayString().setTagArg("t", 0,
            (std::string("Fwd:") + std::to_string(fwdCount)
             + " Drop:" + std::to_string(dropCount)).c_str());
        delete msg;
    } else {
        // --- Simulated Link Failure (t=60s to t=120s) ---
        // The link between seRouter (port 3) and coreRouter (port 0) is down.
        if (simTime() >= 60.0 && simTime() < 120.0) {
            bool linkDown = false;
            std::string routerName = getFullName();
            if (routerName == "seRouter" && outPort == 3) linkDown = true;
            if (routerName == "coreRouter" && outPort == 0) linkDown = true;

            if (linkDown) {
                EV_WARN << "[STATIC] DROP - Link SE-Core is DOWN: src=" << srcIPStr << " dest=" << destIPStr << " at t=" << simTime() << endl;
                emit(pktsDroppedSignal, 1L);
                dropCount++;
                bubble("DROP: Link Down");
                getDisplayString().setTagArg("t", 0,
                    (std::string("Fwd:") + std::to_string(fwdCount)
                     + " Drop:" + std::to_string(dropCount)).c_str());
                delete msg;
                return; // Packet dropped, stop processing
            }
        }
        // ------------------------------------------------

        EV_INFO << "[STATIC] FORWARD " << destIPStr
                << " -> port " << outPort << endl;
        emit(pktsForwardedSignal, 1L);
        
        long packetBits = msg->isPacket() ? ((cPacket*)msg)->getBitLength() : 0;
        emit(linkUtilizationSignal, packetBits);
        
        fwdCount++;

        // Update display text with forwarded/dropped counts
        getDisplayString().setTagArg("t", 0,
            (std::string("Fwd:") + std::to_string(fwdCount)
             + " Drop:" + std::to_string(dropCount)).c_str());

        send(msg, "port$o", outPort);
    }
}

void StaticRouter::finish()
{
    EV_INFO << "[STATIC] Router finished. Forwarded: " << fwdCount
            << " Dropped: " << dropCount << endl;
}