#include "TrafficGenerator.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/networklayer/common/L3AddressResolver.h"
#include "inet/common/TimeTag_m.h"

Define_Module(TrafficGenerator);

void TrafficGenerator::initialize(int stage)
{
    if (stage == 0) {
        // Read parameters from ini
        trafficProfile = par("trafficProfile").stdstringValue();
        packetSize     = par("packetSize");
        sendInterval   = par("sendInterval").doubleValue();
        burstSize      = par("burstSize");
        burstGap       = par("burstGap").doubleValue();
        destAddress    = par("destAddress").stdstringValue();
        destPort       = par("destPort");
        startTime      = par("startTime").doubleValue();
        stopTime       = par("stopTime").doubleValue();
        useInet        = par("useInet");

        // Init state
        seqNum     = 0;
        burstCount = 0;
        inBurst    = true;

        pktsSentSignal = registerSignal("pktsSent");

        EV_INFO << "[TG] Traffic Generator initialized." << endl;
    } else if (stage == 3) {
        if (useInet) {
            socket.setOutputGate(gate("socketOut"));
            socket.setCallback(this);
            
            // Delay EVERYTHING until simulation starts (t=0)
            cMessage *regTimer = new cMessage("regTimer");
            scheduleAt(simTime() + 1e-9, regTimer);
        }
        // Schedule first packet with a slightly larger delay to ensure bind is finished
        sendTimer = new cMessage("sendTimer");
        scheduleAt(startTime + 0.001, sendTimer);
    }
}

void TrafficGenerator::sendPacket()
{
    // Stop if past stopTime
    if (simTime() > stopTime) return;

    if (useInet) {
        inet::Packet *pkt = new inet::Packet("dataPacket");
        const auto& payload = inet::makeShared<inet::BytesChunk>();
        std::vector<uint8_t> vec(packetSize, 0);
        payload->setBytes(vec);
        pkt->insertAtBack(payload);

        pkt->addTagIfAbsent<inet::CreationTimeTag>()->setCreationTime(simTime());

        inet::L3Address destAddr = inet::L3AddressResolver().resolve(destAddress.c_str());
        socket.sendTo(pkt, destAddr, destPort);
    } else {
        cPacket *pkt = new cPacket("dataPacket");
        pkt->addPar("srcAddress")  = "auto";
        pkt->addPar("destIP")      = destAddress.c_str();
        pkt->addPar("seqNum")      = seqNum;
        pkt->addPar("sendTime")    = simTime().dbl();
        pkt->addPar("packetSize")  = packetSize;
        pkt->setByteLength(packetSize);

        send(pkt, "socketOut");
    }

    EV_INFO << "[TG] Sending packet #" << seqNum << " t=" << simTime() << endl;
    emit(pktsSentSignal, 1L);
    seqNum++;
}

void TrafficGenerator::scheduleNextSend()
{
    if (simTime() >= stopTime) return;

    if (trafficProfile == "CBR") {
        scheduleAt(simTime() + sendInterval, sendTimer);
    } else if (trafficProfile == "Bursty") {
        burstCount++;
        if (burstCount < burstSize) {
            scheduleAt(simTime() + 0.001, sendTimer);
        } else {
            burstCount = 0;
            scheduleAt(simTime() + burstGap, sendTimer);
        }
    }
}

void TrafficGenerator::handleMessage(cMessage *msg)
{
    if (msg->isSelfMessage() && strcmp(msg->getName(), "regTimer") == 0) {
        delete msg;
        socket.bind(-1);
        return;
    }

    if (msg == sendTimer) {
        sendPacket();
        scheduleNextSend();
    } else if (useInet) {
        socket.processMessage(msg);
    } else {
        delete msg;
    }
}

void TrafficGenerator::finish()
{
    EV_INFO << "[TG] Simulation finished. Total packets sent: " << seqNum << endl;
    cancelAndDelete(sendTimer);
}

void TrafficGenerator::socketDataArrived(inet::UdpSocket *socket, inet::Packet *packet)
{
    delete packet;
}

void TrafficGenerator::socketErrorArrived(inet::UdpSocket *socket, inet::Indication *indication)
{
    EV_WARN << "[TG] Socket error: " << indication->getName() << endl;
    delete indication;
}

void TrafficGenerator::socketClosed(inet::UdpSocket *socket)
{
    EV_WARN << "[TG] Socket closed." << endl;
}
