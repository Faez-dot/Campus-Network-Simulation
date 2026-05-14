package src;

//
// A simple campus host that wraps a TrafficGenerator (sender)
// and a TrafficSink (receiver) behind a single bidirectional port.
//
module CampusHost
{
    parameters:
        @display("i=device/pc");

    gates:
        inout netPort;

    submodules:
        tgen: TrafficGenerator {
            @display("p=60,60");
        }
        sink: TrafficSink {
            @display("p=60,150");
        }

    connections:
        tgen.socketOut --> netPort$o;
        netPort$i --> sink.socketIn;
        tgen.socketIn <-- sink.socketOut;
}
