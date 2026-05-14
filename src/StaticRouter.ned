package src;

simple StaticRouter
{
    parameters:
        @class(::StaticRouter);
        int numPorts = default(4);
        string ipAddress = default("0.0.0.0");
        string routeTable = default("");
        
        @display("i=abstract/router");
        @signal[pktsForwarded](type=long);
        @signal[pktsDropped](type=long);
        @statistic[pktsForwarded](
            title="Packets Forwarded";
            source=pktsForwarded;
            record=count,sum,vector;
        );
        @statistic[pktsDropped](
            title="Packets Dropped";
            source=pktsDropped;
            record=count,sum,vector;
        );
        @signal[linkUtilization](type=long);
        @statistic[linkUtilization](
            title="Link Utilization (Bits)";
            source=linkUtilization;
            record=sum,vector;
        );

    gates:
        inout port[numPorts];
}