#ifndef STATICROUTER_H
#define STATICROUTER_H

#include <omnetpp.h>
#include <vector>
#include <string>

using namespace omnetpp;

// Represents one row in the forwarding table
struct RouteEntry {
    uint32_t destNetwork;  // destination network e.g. 192.168.1.0
    uint32_t subnetMask;   // e.g. 255.255.255.0
    int      outPort;      // which port to send packet out of
};

class StaticRouter : public cSimpleModule
{
  private:
    std::vector<RouteEntry> routeTable;
    int numPorts;

    // Statistics
    simsignal_t pktsForwardedSignal;
    simsignal_t pktsDroppedSignal;
    simsignal_t linkUtilizationSignal;

    long fwdCount;
    long dropCount;

    // Helper functions
    uint32_t ipToUint(const std::string& ip);
    int longestPrefixMatch(uint32_t destIP);
    void loadRouteTable(const std::string& tableStr);

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
};

#endif