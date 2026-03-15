#ifndef _MODULES_CYBER_PERCEPTION_VISUALIZATION_
#define _MODULES_CYBER_PERCEPTION_VISUALIZATION_

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <numeric>
#include <chrono>
#include <dirent.h>
#include <utility>
#include <cyber/cyber.h>

#include <opencv2/opencv.hpp>

#include "base/config_manager.h"
#include "base/read_proto.h"
#include "base/queue_struct.h"

#include "foxglove_websocket/include/base64.hpp"
#include "foxglove_websocket/include/server_factory.hpp"
#include "foxglove_websocket/include/websocket_notls.hpp"
#include "foxglove_websocket/include/websocket_server.hpp"

#include <google/protobuf/descriptor.pb.h>
#include <google/protobuf/util/time_util.h>
#include "protocol/foxglove/PointCloud.pb.h"
#include "protocol/foxglove/SceneUpdate.pb.h"
#include "protocol/foxglove/CompressedImage.pb.h"
#include "protocol/config_proto/foxglove_config.pb.h"
#include "protocol/proto/sensor_image.pb.h"
#include "protocol/proto/pointcloud.pb.h"

// #include "modules/drivers/proto/pointcloud.pb.h"
// #include "modules/drivers/proto/sensor_image.pb.h"

struct CommonPoint
{
	float x;
	float y;
	float z;
	float intensity;

    // EIGEN_MAKE_ALIGNED_OPERATOR_NEW

};
// } EIGEN_ALIGN16;


namespace visualization {

using CloudMsg = apollo::drivers::PointCloud;
using ImageMsg = apollo::drivers::Image;

class CyberPerceptionViz

{

public:
    CyberPerceptionViz();

    ~CyberPerceptionViz();

    void Init(std::shared_ptr<apollo::cyber::Node> node, std::string viz_config); 


    void CloudCallback(const std::shared_ptr<CloudMsg> &msg, const std::string& topic_name);

    void ImageCallback(const std::shared_ptr<ImageMsg> &msg, const std::string& topic_name) ;

    void FoxgloveObjectsViz();

    void StartListeningToCyber();

    private:

        static std::string SerializeFdSet(const google::protobuf::Descriptor* toplevelDescriptor);

        int ImageEncoding(const std::string& ecoding);


private:

    double send_frame_timestamp = 0;
    std::shared_ptr<apollo::cyber::Node> cyber_shared_reader_;
    std::vector<std::shared_ptr<apollo::cyber::Reader<CloudMsg>>> reader_cloud_m;
    std::vector<std::shared_ptr<apollo::cyber::Reader<ImageMsg>>> reader_camera_m;
    std::vector<std::string> cloud_channel_m;
    std::vector<std::string> image_channel_m;
    int image_channel_size = 0;
    int pt_channel_size = 0;
    std::unordered_map<std::string, int> cloud_channel_map;
    std::unordered_map<std::string, int> image_channel_map;
    bool valid_pointcloud_publish = false;
    bool valid_image_publish = false;
    std::vector<bool> pt_channel_publish;
    std::vector<bool> image_channel_publish;
    std::vector<std::string> cloud_topics;
    std::vector<std::string> image_topics;
    std::unique_ptr<foxglove::ServerInterface<websocketpp::connection_hdl>> serverPtr;
    std::vector<foxglove::ChannelId> cloud_topic_ids_;
    std::vector<foxglove::ChannelId> image_topic_ids_;
    std::string frame_id;
    int point_stride = 16;
    int cloud_channel_num_;
    int image_channel_num_;
    std::vector<std::string> feature_type;
    std::vector<int> feature_offset;
    int feature_count = 4;
    std::mutex publish_mutex;
    float image_compress_ratio = 1.0;
    int image_height = 480;
    int image_width = 640;
    int point_step_ = 1;
    int image_qaulity_ = 10;

};

} // namespace visualization

#endif // _MODULES_CYBER_PERCEPTION_VISUALIZATION_