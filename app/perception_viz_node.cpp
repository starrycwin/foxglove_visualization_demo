#include <stdio.h>
#include <string>
#include <cyber/cyber.h>

#include "foxglove_subscribe.h"

using namespace visualization;

int main(int argc, char* argv[]){

    apollo::cyber::Init(argv[0]);


    std::string configPath = "foxglove_visualization.config";

    std::shared_ptr<apollo::cyber::Node> cyber_node = apollo::cyber::CreateNode("foxglove_visualization");

    CyberPerceptionViz* foxglove_vis = new CyberPerceptionViz();
    foxglove_vis->Init(cyber_node, configPath);

    foxglove_vis->StartListeningToCyber();
    while (apollo::cyber::OK()) {
        foxglove_vis->FoxgloveObjectsViz();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }

    return 0;

}