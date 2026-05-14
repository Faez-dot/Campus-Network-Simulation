package src;

import inet.applications.contract.IApp;

simple TrafficSink like IApp
{
    parameters:
        @class(::TrafficSink);
        @display("i=block/sink");
        @signal[pktsReceived](type=long);
        @signal[endToEndDelay](type=double);
        @statistic[pktsReceived](
            title="Packets Received";
            source=pktsReceived;
            record=count,sum,vector;
        );
        @statistic[endToEndDelay](
            title="End-to-End Delay";
            source=endToEndDelay;
            record=mean,max,min,vector;
        );
        int localPort = default(5000);
        bool useInet = default(false);

    gates:
        input socketIn;
        output socketOut @loose;
}
