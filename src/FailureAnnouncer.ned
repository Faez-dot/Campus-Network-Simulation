package src;

import inet.applications.contract.IApp;

simple FailureAnnouncer like IApp
{
    parameters:
        @display("i=block/app;is=s");
        @class(::FailureAnnouncer);
    gates:
        input socketIn @loose;
        output socketOut @loose;
}
