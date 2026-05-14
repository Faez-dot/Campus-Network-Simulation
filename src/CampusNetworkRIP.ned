package src;

import inet.node.inet.Router;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.common.scenario.ScenarioManager;

//
// CampusNetworkRIP: An INET-based topology for RIP and OSPF simulation.
// Each department has an EthernetSwitch creating a real LAN broadcast
// domain. All hosts + the router's LAN interface (eth1) sit on the
// same /24 subnet, which is valid because they share the switch.
//
// Router interface mapping (per connection order below):
//   eth0 = backbone uplink to coreRouter
//   eth1 = LAN downlink to dept switch
//
network CampusNetworkRIP
{
    parameters:
        @display("bgb=1400,950;bgs=1");

    submodules:
        configurator: Ipv4NetworkConfigurator {
            @display("p=80,40;is=s");
        }
        scenarioManager: ScenarioManager {
            @display("p=180,40;is=s");
        }

        // --- Core Router ---
        coreRouter: Router {
            @display("p=700,450;is=vl;t=Core Router");
        }

        // --- Servers ---
        dnsServer: StandardHost {
            @display("p=700,250;is=l;i=device/server2;t=DNS Server");
        }
        appServer: StandardHost {
            @display("p=700,650;is=l;i=device/server2;t=App Server");
        }

        // --- SE Department ---
        seRouter: Router { @display("p=350,250;is=l;t=SE-Router"); }
        seSwitch: EthernetSwitch { @display("p=250,250;is=s;t=SE-Switch"); }
        seHost1: StandardHost { @display("p=150,100;is=s;i=device/laptop"); }
        seHost2: StandardHost { @display("p=250,100;is=s;i=device/laptop"); }
        seHost3: StandardHost { @display("p=350,100;is=s;i=device/laptop"); }

        // --- EE Department ---
        eeRouter: Router { @display("p=1050,250;is=l;t=EE-Router"); }
        eeSwitch: EthernetSwitch { @display("p=1150,250;is=s;t=EE-Switch"); }
        eeHost1: StandardHost { @display("p=950,100;is=s;i=device/laptop"); }
        eeHost2: StandardHost { @display("p=1050,100;is=s;i=device/laptop"); }
        eeHost3: StandardHost { @display("p=1150,100;is=s;i=device/laptop"); }

        // --- BBA Department ---
        bbaRouter: Router { @display("p=350,650;is=l;t=BBA-Router"); }
        bbaSwitch: EthernetSwitch { @display("p=250,650;is=s;t=BBA-Switch"); }
        bbaHost1: StandardHost { @display("p=150,800;is=s;i=device/laptop"); }
        bbaHost2: StandardHost { @display("p=250,800;is=s;i=device/laptop"); }
        bbaHost3: StandardHost { @display("p=350,800;is=s;i=device/laptop"); }

        // --- Admin Department ---
        adminRouter: Router { @display("p=1050,650;is=l;t=Admin-Router"); }
        adminSwitch: EthernetSwitch { @display("p=1150,650;is=s;t=Admin-Switch"); }
        adminHost1: StandardHost { @display("p=950,800;is=s;i=device/laptop"); }
        adminHost2: StandardHost { @display("p=1050,800;is=s;i=device/laptop"); }
        adminHost3: StandardHost { @display("p=1150,800;is=s;i=device/laptop"); }

    connections:
        // --- Backbone Links (100Mbps, 2ms) ---
        // Each router's FIRST connection (ethg[0] -> eth0) is its backbone uplink.
        seRouter.ethg++    <--> BackboneLink <--> coreRouter.ethg++;
        eeRouter.ethg++    <--> BackboneLink <--> coreRouter.ethg++;
        bbaRouter.ethg++   <--> BackboneLink <--> coreRouter.ethg++;
        adminRouter.ethg++ <--> BackboneLink <--> coreRouter.ethg++;

        // --- Server Links (100Mbps, 1ms) ---
        dnsServer.ethg++ <--> ServerLink <--> coreRouter.ethg++;
        appServer.ethg++ <--> ServerLink <--> coreRouter.ethg++;

        // --- Access Links (10Mbps, 1ms) ---
        // Hosts connect to the department switch.
        seHost1.ethg++ <--> AccessLink <--> seSwitch.ethg++;
        seHost2.ethg++ <--> AccessLink <--> seSwitch.ethg++;
        seHost3.ethg++ <--> AccessLink <--> seSwitch.ethg++;
        // The router's SECOND connection (ethg[1] -> eth1) is its LAN downlink to the switch.
        seSwitch.ethg++ <--> AccessLink <--> seRouter.ethg++;

        eeHost1.ethg++ <--> AccessLink <--> eeSwitch.ethg++;
        eeHost2.ethg++ <--> AccessLink <--> eeSwitch.ethg++;
        eeHost3.ethg++ <--> AccessLink <--> eeSwitch.ethg++;
        eeSwitch.ethg++ <--> AccessLink <--> eeRouter.ethg++;

        bbaHost1.ethg++ <--> AccessLink <--> bbaSwitch.ethg++;
        bbaHost2.ethg++ <--> AccessLink <--> bbaSwitch.ethg++;
        bbaHost3.ethg++ <--> AccessLink <--> bbaSwitch.ethg++;
        bbaSwitch.ethg++ <--> AccessLink <--> bbaRouter.ethg++;

        adminHost1.ethg++ <--> AccessLink <--> adminSwitch.ethg++;
        adminHost2.ethg++ <--> AccessLink <--> adminSwitch.ethg++;
        adminHost3.ethg++ <--> AccessLink <--> adminSwitch.ethg++;
        adminSwitch.ethg++ <--> AccessLink <--> adminRouter.ethg++;
}
