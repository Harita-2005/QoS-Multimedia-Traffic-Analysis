#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/traffic-control-module.h"
#include "ns3/flow-monitor-module.h"

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("QosMultimedia");

int
main(int argc, char *argv[])
{
    std::string queueType = "Fifo";

    CommandLine cmd(__FILE__);
    cmd.AddValue("queue", "Queue discipline: Fifo or FqCoDel", queueType);
    cmd.Parse(argc, argv);

    std::cout << "\n========================================\n";
    std::cout << " QoS MULTIMEDIA TRAFFIC EXPERIMENT\n";
    std::cout << " Queue Discipline: " << queueType << "\n";
    std::cout << "========================================\n\n";

    // Create nodes
    NodeContainer sender1;
    sender1.Create(1);

    NodeContainer sender2;
    sender2.Create(1);

    NodeContainer router;
    router.Create(1);

    NodeContainer receiver;
    receiver.Create(1);

    // -------------------------------
    // Link configuration
// -------------------------------

    PointToPointHelper accessLink;
    accessLink.SetDeviceAttribute("DataRate", StringValue("10Mbps"));
    accessLink.SetChannelAttribute("Delay", StringValue("2ms"));

    PointToPointHelper bottleneckLink;
    bottleneckLink.SetDeviceAttribute("DataRate", StringValue("2Mbps"));
    bottleneckLink.SetChannelAttribute("Delay", StringValue("20ms"));

    // Sender 1 -> Router
    NetDeviceContainer d1 =
        accessLink.Install(sender1.Get(0), router.Get(0));

    // Sender 2 -> Router
    NetDeviceContainer d2 =
        accessLink.Install(sender2.Get(0), router.Get(0));

    // Router -> Receiver (bottleneck link)
    NetDeviceContainer d3 =
        bottleneckLink.Install(router.Get(0), receiver.Get(0));

    // Install Internet stack
    InternetStackHelper internet;
    internet.Install(sender1);
    internet.Install(sender2);
    internet.Install(router);
    internet.Install(receiver);

    // Assign IP addresses
    Ipv4AddressHelper address;

    address.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer i1 = address.Assign(d1);

    address.SetBase("10.1.2.0", "255.255.255.0");
    Ipv4InterfaceContainer i2 = address.Assign(d2);

    address.SetBase("10.1.3.0", "255.255.255.0");
    Ipv4InterfaceContainer i3 = address.Assign(d3);

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    // -------------------------------
// Configure QoS Queue Discipline
    // -------------------------------

    TrafficControlHelper tch;

    if (queueType == "FqCoDel")
    {
        tch.SetRootQueueDisc("ns3::FqCoDelQueueDisc");
        std::cout << "Using FQ-CoDel QoS mechanism\n";
    }
    else
    {
        tch.SetRootQueueDisc("ns3::FifoQueueDisc");
        std::cout << "Using FIFO QoS mechanism\n";
    }

    // Install queue discipline on bottleneck receiver-side device
    tch.Install(d3.Get(1));

    // -------------------------------
    // Multimedia Traffic
    // -------------------------------

    uint16_t multimediaPort = 5000;

    PacketSinkHelper multimediaSink(
        "ns3::UdpSocketFactory",
        InetSocketAddress(Ipv4Address::GetAny(), multimediaPort));

    ApplicationContainer sinkApp =
        multimediaSink.Install(receiver.Get(0));

    sinkApp.Start(Seconds(0.0));
    sinkApp.Stop(Seconds(10.0));

    OnOffHelper multimediaSource(
        "ns3::UdpSocketFactory",
        InetSocketAddress(i3.GetAddress(1), multimediaPort));

    multimediaSource.SetAttribute(
        "DataRate",
        DataRateValue(DataRate("1Mbps")));

    multimediaSource.SetAttribute(
"PacketSize",
        UintegerValue(1000));

    multimediaSource.SetAttribute(
        "OnTime",
        StringValue("ns3::ConstantRandomVariable[Constant=1]"));

    multimediaSource.SetAttribute(
        "OffTime",
        StringValue("ns3::ConstantRandomVariable[Constant=0]"));

    ApplicationContainer multimediaApp =
        multimediaSource.Install(sender1.Get(0));

    multimediaApp.Start(Seconds(1.0));
    multimediaApp.Stop(Seconds(9.0));

    // -------------------------------
    // Background Traffic
    // -------------------------------

    uint16_t backgroundPort = 6000;

    PacketSinkHelper backgroundSink(
        "ns3::UdpSocketFactory",
        InetSocketAddress(Ipv4Address::GetAny(), backgroundPort));

    ApplicationContainer backgroundSinkApp =
        backgroundSink.Install(receiver.Get(0));

    backgroundSinkApp.Start(Seconds(0.0));
    backgroundSinkApp.Stop(Seconds(10.0));

    OnOffHelper backgroundSource(
        "ns3::UdpSocketFactory",
        InetSocketAddress(i3.GetAddress(1), backgroundPort));

    backgroundSource.SetAttribute(
        "DataRate",
        DataRateValue(DataRate("2Mbps")));

    backgroundSource.SetAttribute(
        "PacketSize",
        UintegerValue(1000));
backgroundSource.SetAttribute(
        "OnTime",
        StringValue("ns3::ConstantRandomVariable[Constant=1]"));

    backgroundSource.SetAttribute(
        "OffTime",
        StringValue("ns3::ConstantRandomVariable[Constant=0]"));

    ApplicationContainer backgroundApp =
        backgroundSource.Install(sender2.Get(0));

    backgroundApp.Start(Seconds(1.0));
    backgroundApp.Stop(Seconds(9.0));

    // -------------------------------
    // Flow Monitor
    // -------------------------------

    FlowMonitorHelper flowmon;
    Ptr<FlowMonitor> monitor = flowmon.InstallAll();

    // Run simulation
    Simulator::Stop(Seconds(10.0));
    Simulator::Run();

    // -------------------------------
    // Calculate Results
    // -------------------------------

    monitor->CheckForLostPackets();

    Ptr<Ipv4FlowClassifier> classifier =
        DynamicCast<Ipv4FlowClassifier>(flowmon.GetClassifier());

    std::map<FlowId, FlowMonitor::FlowStats> stats =
        monitor->GetFlowStats();

    std::cout << "\n------------- RESULTS -------------\n";

    for (auto const &flow : stats)
    {
        Ipv4FlowClassifier::FiveTuple t =
            classifier->FindFlow(flow.first);
double throughput =
            flow.second.rxBytes * 8.0 /
            (flow.second.timeLastRxPacket.GetSeconds() -
             flow.second.timeFirstTxPacket.GetSeconds()) /
            1000.0;

        double delay = 0.0;

        if (flow.second.rxPackets > 0)
        {
            delay =
                flow.second.delaySum.GetSeconds() /
                flow.second.rxPackets * 1000.0;
        }

        uint32_t lostPackets =
            flow.second.lostPackets;

        std::cout << "\nFlow ID: " << flow.first;
        std::cout << "\nSource: " << t.sourceAddress;
        std::cout << "\nDestination: " << t.destinationAddress;
        std::cout << "\nPackets Sent: " << flow.second.txPackets;
        std::cout << "\nPackets Received: " << flow.second.rxPackets;
        std::cout << "\nPackets Lost: " << lostPackets;
        std::cout << "\nThroughput: " << throughput << " Kbps";
        std::cout << "\nAverage Delay: " << delay << " ms\n";
    }

    std::cout << "\n========================================\n";
    std::cout << "Simulation completed successfully.\n";
    std::cout << "========================================\n";

    Simulator::Destroy();

    return 0;
}
