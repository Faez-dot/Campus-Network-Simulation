#ifndef TRAFFICSINK_H
#define TRAFFICSINK_H

#include <omnetpp.h>
#include "inet/transportlayer/contract/udp/UdpSocket.h"

using namespace omnetpp;

class TrafficSink : public cSimpleModule, public inet::UdpSocket::ICallback
{
  private:
    inet::UdpSocket socket;
    int pktsReceivedCount;
    simsignal_t pktsReceivedSignal;
    simsignal_t endToEndDelaySignal;
    
    bool useInet;
    int localPort;

  protected:
    virtual void initialize(int stage) override;
    virtual int numInitStages() const override { return 4; }
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

    // UdpSocket::ICallback methods
    virtual void socketDataArrived(inet::UdpSocket *socket, inet::Packet *packet) override;
    virtual void socketErrorArrived(inet::UdpSocket *socket, inet::Indication *indication) override;
    virtual void socketClosed(inet::UdpSocket *socket) override;
};

#endif
