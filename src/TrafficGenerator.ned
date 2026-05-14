package src;

import inet.applications.contract.IApp;

simple TrafficGenerator like IApp
{
    parameters:
        @class(::TrafficGenerator);
        string trafficProfile = default("CBR");  // CBR or Bursty
        int    packetSize     = default(512);     // bytes
        double sendInterval   @unit(s) = default(0.01s);    // seconds (CBR)
        int    burstSize      = default(10);      // packets per burst
        double burstGap       @unit(s) = default(0.1s);     // silence between bursts
        string destAddress    = default("10.0.5.2");
        int    destPort       = default(5000);
        double startTime      @unit(s) = default(1s);
        double stopTime       @unit(s) = default(170s);
        bool   useInet        = default(false);

        @display("i=block/source;is=s");
        @signal[pktsSent](type=long);
        @statistic[pktsSent](
            title="Packets Sent";
            source=pktsSent;
            record=count,sum,vector;
        );

    gates:
        input socketIn @loose;
        output socketOut;
}