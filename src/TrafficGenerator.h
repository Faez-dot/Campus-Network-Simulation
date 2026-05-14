#ifndef TRAFFICGENERATOR_H
#define TRAFFICGENERATOR_H

#include <omnetpp.h>
#include <string>
#include "inet/transportlayer/contract/udp/UdpSocket.h"

using namespace omnetpp;

class TrafficGenerator : public cSimpleModule, public inet::UdpSocket::ICallback
{
  private:
    inet::UdpSocket socket;
    
    // Parameters
    std::string trafficProfile;
    int         packetSize;
    double      sendInterval;
    int         burstSize;
    double      burstGap;
    std::string destAddress;
    int         destPort;
    double      startTime;
    double      stopTime;
    bool        useInet;

    // Internal state
    int         seqNum;
    int         burstCount;
    bool        inBurst;

    // Timer
    cMessage *sendTimer;

    // Statistics
    simsignal_t pktsSentSignal;

  protected:
    virtual void initialize(int stage) override;
    virtual int numInitStages() const override { return 4; }
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

  private:
    void sendPacket();
    void scheduleNextSend();

    // ICallback methods
    virtual void socketDataArrived(inet::UdpSocket *socket, inet::Packet *packet) override;
    virtual void socketErrorArrived(inet::UdpSocket *socket, inet::Indication *indication) override;
    virtual void socketClosed(inet::UdpSocket *socket) override;
};

#endif