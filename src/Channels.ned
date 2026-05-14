package src;

import ned.DatarateChannel;

channel BackboneLink extends DatarateChannel
{
    datarate = 100Mbps;
    delay    = 2ms;
    ber      = 1e-7;
}

channel AccessLink extends DatarateChannel
{
    datarate = 10Mbps;
    delay    = 1ms;
}

channel ServerLink extends DatarateChannel
{
    datarate = 100Mbps;
    delay    = 1ms;
}
