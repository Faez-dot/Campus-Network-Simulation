#include "TrafficSink.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/TimeTag_m.h"

Define_Module(TrafficSink);

void TrafficSink::initialize(int stage)
{
    if (stage == 0) {
        useInet = par("useInet");
        localPort = par("localPort");
        pktsReceivedCount = 0;
        pktsReceivedSignal  = registerSignal("pktsReceived");
        endToEndDelaySignal = registerSignal("endToEndDelay");

        EV_INFO << "[SINK] Traffic Sink initialized." << endl;
    } else if (stage == 3) {
        if (useInet) {
            socket.setOutputGate(gate("socketOut"));
            socket.setCallback(this);
            // Delay binding until simulation start to ensure all protocol modules are ready
            cMessage *timer = new cMessage("bindTimer");
            scheduleAt(simTime() + 1e-9, timer);
        }
    }
}

void TrafficSink::handleMessage(cMessage *msg)
{
    if (msg->isSelfMessage() && strcmp(msg->getName(), "bindTimer") == 0) {
        delete msg;
        socket.bind(localPort);
        return;
    }

    if (useInet) {
        socket.processMessage(msg);
    } else {
        pktsReceivedCount++;
        emit(pktsReceivedSignal, 1L);

        // Calculate end-to-end delay using sendTime embedded by TrafficGenerator
        if (msg->hasPar("sendTime")) {
            double sendTime = msg->par("sendTime").doubleValue();
            double delay    = simTime().dbl() - sendTime;
            emit(endToEndDelaySignal, delay);

            EV_INFO << "[SINK] Received pkt seq="
                    << (msg->hasPar("seqNum") ? msg->par("seqNum").longValue() : -1)
                    << " delay=" << delay << "s"
                    << " t=" << simTime() << endl;
        } else {
            EV_INFO << "[SINK] Received packet #" << pktsReceivedCount
                    << " t=" << simTime() << endl;
        }

        delete msg;
    }
}

void TrafficSink::socketDataArrived(inet::UdpSocket *socket, inet::Packet *pkt)
{
    pktsReceivedCount++;
    emit(pktsReceivedSignal, 1L);

    auto tag = pkt->findTag<inet::CreationTimeTag>();
    if (tag) {
        double delay = (simTime() - tag->getCreationTime()).dbl();
        emit(endToEndDelaySignal, delay);
        EV_INFO << "[SINK] Received inet pkt delay=" << delay << "s t=" << simTime() << endl;
    }
    
    delete pkt;
}

void TrafficSink::finish()
{
    EV_INFO << "[SINK] Total packets received: "
            << pktsReceivedCount << endl;
}

void TrafficSink::socketErrorArrived(inet::UdpSocket *socket, inet::Indication *indication)
{
    EV_WARN << "[SINK] Socket error: " << indication->getName() << endl;
    delete indication;
}

void TrafficSink::socketClosed(inet::UdpSocket *socket)
{
    EV_WARN << "[SINK] Socket closed." << endl;
}



// --- FailureAnnouncer Helper Class ---
// This class is placed here to ensure it is compiled and registered 
// correctly without needing to regenerate the project Makefiles.

class FailureAnnouncer : public cSimpleModule {
  protected:
    virtual void initialize() override {
        // Schedule the bubble to appear at t=60s to match the link failure
        scheduleAt(60.001, new cMessage("showBubble"));
    }
    virtual void handleMessage(cMessage *msg) override {
        if (msg->isSelfMessage()) {
            getParentModule()->bubble("DROP: Link Down");
            delete msg;
        }
    }
};

Define_Module(FailureAnnouncer);
