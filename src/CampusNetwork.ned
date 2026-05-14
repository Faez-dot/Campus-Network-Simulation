package src;

network CampusNetwork
{
    parameters:
        @display("bgb=1400,950;bgs=1");
    submodules:
        coreRouter: StaticRouter {
            parameters:
                numPorts = 6;
                @display("p=700,450;is=vl");
        }
        seRouter: StaticRouter {
            parameters:
                numPorts = 4;
                @display("p=300,250;is=l");
        }
        eeRouter: StaticRouter {
            parameters:
                numPorts = 4;
                @display("p=1100,250;is=l");
        }
        bbaRouter: StaticRouter {
            parameters:
                numPorts = 4;
                @display("p=300,650;is=l");
        }
        adminRouter: StaticRouter {
            parameters:
                numPorts = 4;
                @display("p=1100,650;is=l");
        }
        
        dnsServer: CampusHost {
            @display("p=700,250;is=l;i=device/server2");
        }
        appServer: CampusHost {
            @display("p=700,650;is=l;i=device/server2");
        }
        
        seHost1: CampusHost { @display("p=150,100;is=s"); }
        seHost2: CampusHost { @display("p=300,100;is=s"); }
        seHost3: CampusHost { @display("p=450,100;is=s"); }
        
        eeHost1: CampusHost { @display("p=950,100;is=s"); }
        eeHost2: CampusHost { @display("p=1100,100;is=s"); }
        eeHost3: CampusHost { @display("p=1250,100;is=s"); }
        
        bbaHost1: CampusHost { @display("p=150,800;is=s"); }
        bbaHost2: CampusHost { @display("p=300,800;is=s"); }
        bbaHost3: CampusHost { @display("p=450,800;is=s"); }
        
        adminHost1: CampusHost { @display("p=950,800;is=s"); }
        adminHost2: CampusHost { @display("p=1100,800;is=s"); }
        adminHost3: CampusHost { @display("p=1250,800;is=s"); }

    connections:
        seRouter.port[3] <--> BackboneLink <--> coreRouter.port[0];
        eeRouter.port[3] <--> BackboneLink <--> coreRouter.port[1];
        bbaRouter.port[3] <--> BackboneLink <--> coreRouter.port[2];
        adminRouter.port[3] <--> BackboneLink <--> coreRouter.port[3];
        
        dnsServer.netPort <--> ServerLink <--> coreRouter.port[4];
        appServer.netPort <--> ServerLink <--> coreRouter.port[5];
        
        seHost1.netPort <--> AccessLink <--> seRouter.port[0];
        seHost2.netPort <--> AccessLink <--> seRouter.port[1];
        seHost3.netPort <--> AccessLink <--> seRouter.port[2];
        
        eeHost1.netPort <--> AccessLink <--> eeRouter.port[0];
        eeHost2.netPort <--> AccessLink <--> eeRouter.port[1];
        eeHost3.netPort <--> AccessLink <--> eeRouter.port[2];
        
        bbaHost1.netPort <--> AccessLink <--> bbaRouter.port[0];
        bbaHost2.netPort <--> AccessLink <--> bbaRouter.port[1];
        bbaHost3.netPort <--> AccessLink <--> bbaRouter.port[2];
        
        adminHost1.netPort <--> AccessLink <--> adminRouter.port[0];
        adminHost2.netPort <--> AccessLink <--> adminRouter.port[1];
        adminHost3.netPort <--> AccessLink <--> adminRouter.port[2];
}