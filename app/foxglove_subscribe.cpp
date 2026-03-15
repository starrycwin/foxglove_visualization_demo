#include "foxglove_subscribe.h"

namespace visualization {

std::vector<common::FixedSizeQueue<CloudMsg>> cloud_msg_queue(
    8, common::FixedSizeQueue<CloudMsg>(5));

std::vector<common::FixedSizeQueue<ImageMsg>> image_msg_queue(
    8, common::FixedSizeQueue<ImageMsg>(5));

CyberPerceptionViz::CyberPerceptionViz() {}

CyberPerceptionViz::~CyberPerceptionViz() {
    for (size_t m = 0; m < cloud_topic_ids_.size(); m++) {
            serverPtr->removeChannels({cloud_topic_ids_[m]});
        }
        for (int s = 0; s < image_topic_ids_.size(); s++) {
            serverPtr->removeChannels({image_topic_ids_[s]});
        }
        serverPtr->stop();
}

void CyberPerceptionViz::Init(std::shared_ptr<apollo::cyber::Node> node, std::string viz_config) {

        cyber_shared_reader_ = node;
        const std::string work_root = base::ConfigManager::Instance()->work_root();
        visualization::FoxgloveCommParam params_proto;
        const std::string config_root = base::GetAbsolutePath(work_root, "config");
        const std::string config_path = base::GetAbsolutePath(config_root, viz_config);
        if (!base::readTextProto<visualization::FoxgloveCommParam>(
            &params_proto, config_path.c_str())) { 
            common::Log_E("loading Config Proto path: %s", config_path.c_str());
        }

        valid_pointcloud_publish = params_proto.foxglove_common_param().valid_pointcloud_publish();
        valid_image_publish = params_proto.foxglove_common_param().valid_image_publish();
        int server_port = params_proto.foxglove_common_param().server_port();
        std::string server_address = params_proto.foxglove_common_param().server_address();
        frame_id = params_proto.foxglove_common_param().publish_frame_id();

        // cloud params
        auto cloud_param_proto = params_proto.foxglove_cloud_param();
        pt_channel_size = cloud_param_proto.pointcloud_count();
        point_stride = cloud_param_proto.point_stride();
        point_step_ = cloud_param_proto.point_step();
        for (const auto &feature: cloud_param_proto.feature_type()) {
            feature_type.push_back(feature.name());
            feature_offset.push_back(feature.offset());
        }

        int topics_count = 0;
        for (const auto &channel_name: cloud_param_proto.pointcloud_topics()) {
            if (!channel_name.publish_channel_name().empty()) {
                cloud_topics.push_back(channel_name.publish_channel_name());
            } else {
                cloud_topics.push_back(channel_name.subscribe_channel_name());
            }
            cloud_channel_m.push_back(channel_name.subscribe_channel_name());
            pt_channel_publish.push_back(channel_name.publish_valid());
            cloud_channel_map.insert({channel_name.subscribe_channel_name(), topics_count});
            topics_count++;
            if (topics_count > 8) {
                common::Log_E("Support Topics Less than 8, IF Larger, change vector size");
            }
            if (topics_count == pt_channel_size) {
                break;
            }
        }
        cloud_channel_num_ = cloud_topics.size();

                foxglove::ServerOptions serverOptions;
        const auto logHandler = [](foxglove::WebSocketLogLevel, char const* msg) {
            std::cout << msg << std::endl;
        };
        serverPtr = foxglove::ServerFactory::createServer<websocketpp::connection_hdl>(
        "OfflinePerceptionViz", logHandler, serverOptions);
        foxglove::ServerHandlers<foxglove::ConnHandle> hdlrs;
        hdlrs.subscribeHandler = [&](foxglove::ChannelId chanId, foxglove::ConnHandle) {
            std::cout << "first client subscribed to " << chanId << std::endl;
        };
        hdlrs.unsubscribeHandler = [&](foxglove::ChannelId chanId, foxglove::ConnHandle) {
            std::cout << "last client unsubscribed from " << chanId << std::endl;
        };

        serverPtr->setHandlers(std::move(hdlrs));
        serverPtr->start(server_address, server_port);

        for (int i = 0; i < cloud_channel_num_; i++)
        {
            const auto channelIds = serverPtr->addChannels({{
                .topic = cloud_topics[i],
                .encoding = "protobuf",
                .schemaName = foxglove::PointCloud::descriptor()->full_name(),
                .schema = foxglove::base64Encode(SerializeFdSet(foxglove::PointCloud::descriptor())),
            }});
            cloud_topic_ids_.push_back(channelIds.front());
        }

        // image_params
        topics_count = 0;
        auto image_param_proto = params_proto.foxglove_camera_param();
        image_channel_size = image_param_proto.camera_count();
        image_compress_ratio = image_param_proto.image_downsample_ratio();
        image_height = image_param_proto.height();
        image_width = image_param_proto.width();
        image_qaulity_ = image_param_proto.image_qaulity();
        
        for (const auto &channel_name: image_param_proto.image_topics()) {
            if (!channel_name.publish_channel_name().empty()) {
                image_topics.push_back(channel_name.publish_channel_name());
            } else {
                image_topics.push_back(channel_name.subscribe_channel_name());
            }
            image_channel_m.push_back(channel_name.subscribe_channel_name());
            image_channel_publish.push_back(channel_name.publish_valid());
            image_channel_map.insert({channel_name.subscribe_channel_name(), topics_count});
            
            topics_count++;
            if (topics_count > 8) {
                common::Log_E("Support Topics Less than 10, IF Larger, change vector size");
            }
            if (topics_count == image_channel_size) {
                break;
            }
        }
        image_channel_num_ = image_topics.size();

        for (int i = 0; i < image_channel_num_; i++)
        {
            const auto channelIds = serverPtr->addChannels({{
                .topic = image_topics[i],
                .encoding = "protobuf",
                .schemaName = foxglove::CompressedImage::descriptor()->full_name(),
                .schema = foxglove::base64Encode(SerializeFdSet(foxglove::CompressedImage::descriptor())),
            }});
            image_topic_ids_.push_back(channelIds.front());
        }

    }

void CyberPerceptionViz::CloudCallback(const std::shared_ptr<apollo::drivers::PointCloud> &msg, const std::string& topic_name) {
        if (msg == nullptr) {
            return;
        }
        std::unique_lock<std::mutex> locker(publish_mutex);
        int channel_pos = 0;
        auto it = cloud_channel_map.find(topic_name);
        if (it != cloud_channel_map.end()) {
            channel_pos = it->second;
        }
        while (cloud_msg_queue[channel_pos].size() > 0) {
            cloud_msg_queue[channel_pos].pop();
        }
        cloud_msg_queue[channel_pos].push(*msg);    
    }

void CyberPerceptionViz::ImageCallback(const std::shared_ptr<apollo::drivers::Image> &msg, const std::string& topic_name) {
        if (msg == nullptr) {
            return;
        }
        std::unique_lock<std::mutex> locker(publish_mutex);
        int channel_pos = 0;
        auto it = image_channel_map.find(topic_name);
        if (it != image_channel_map.end()) {
            channel_pos = it->second;
        }
        while (image_msg_queue[channel_pos].size() > 0) {
            image_msg_queue[channel_pos].pop();
        }
        image_msg_queue[channel_pos].push(*msg);    
    }

void CyberPerceptionViz::FoxgloveObjectsViz() {
        std::unique_lock<std::mutex> locker(publish_mutex);
        for (int m = 0; m < image_channel_size; m++) {
            
            if (image_msg_queue[m].size() > 0 && valid_image_publish && image_channel_publish[m]) {
                const auto &image_msg = image_msg_queue[m].front();
                image_msg_queue[m].pop();
                foxglove::CompressedImage compress_msg;
                int rows = image_msg.height();
                int cols = image_msg.width();
                if (rows == 1 || cols == 1) {
                    rows = image_height;
                    cols = image_width;
                }
                int type = CV_8UC3;
                cv::Mat downsample_image(rows, cols, type);
                int downsample_rows = rows * image_compress_ratio;
                int downsample_cols = cols * image_compress_ratio;
                if (image_msg.encoding() == "jpeg") {
                    std::vector<uchar> jpeg_buf(image_msg.data().begin(), image_msg.data().end());
                    cv::Mat decoder_img = cv::imdecode(jpeg_buf, cv::IMREAD_COLOR);
                    rows = decoder_img.rows;
                    cols = decoder_img.cols;
                    downsample_rows = rows * image_compress_ratio;
                    downsample_cols = cols * image_compress_ratio;
                    cv::resize(decoder_img, downsample_image, downsample_image.size());
                } else {
                    type = ImageEncoding(image_msg.encoding());
                    int step = image_msg.step();
                    const uint8_t* data_ptr =
                        reinterpret_cast<const uint8_t*>(image_msg.data().data());
                        cv::Mat current_image(rows, cols, type,
                            const_cast<uint8_t*>(data_ptr),
                            step);
                    cv::resize(current_image, downsample_image, downsample_image.size());
                        
                }

                std::vector<uchar> buffer;
                std::vector<int> params = {cv::IMWRITE_JPEG_QUALITY, image_qaulity_};
                cv::imencode(".jpg", downsample_image, buffer, params);

                int32_t stamp_nanosecond = static_cast<int32_t>((image_msg.measurement_time()  - (int64_t)image_msg.measurement_time()) * 1e9);
                int64_t stamp_seconds = static_cast<int64_t>(image_msg.measurement_time());
                google::protobuf::Timestamp timestamp;
                timestamp.set_seconds(stamp_seconds);
                timestamp.set_nanos(stamp_nanosecond);
                compress_msg.set_frame_id(frame_id);
                compress_msg.mutable_timestamp()->CopyFrom(timestamp);
                compress_msg.set_format("jpeg");
                compress_msg.set_data(buffer.data(), buffer.size());
                int64_t stamp_nanoseconds = stamp_seconds * 1e9 + stamp_nanosecond;
                const auto serializedMsg = compress_msg.SerializeAsString();
                serverPtr->broadcastMessage(image_topic_ids_[m], stamp_nanoseconds, reinterpret_cast<const uint8_t*>(serializedMsg.data()),serializedMsg.size());
            }
        }

        for (int m = 0; m < pt_channel_size; m++) {
            if (cloud_msg_queue[m].size() > 0 && valid_pointcloud_publish && pt_channel_publish[m]) {
                const auto &cloud_msg = cloud_msg_queue[m].front();
                cloud_msg_queue[m].pop();
                foxglove::PointCloud output_msg;

                int32_t stamp_nanosecond = static_cast<int32_t>((cloud_msg.measurement_time()  - (int64_t)cloud_msg.measurement_time()) * 1e9);
                int64_t stamp_seconds = static_cast<int64_t>(cloud_msg.measurement_time());
                google::protobuf::Timestamp timestamp;
                timestamp.set_seconds(stamp_seconds);
                timestamp.set_nanos(stamp_nanosecond);
                output_msg.set_frame_id(frame_id);
                output_msg.mutable_timestamp()->CopyFrom(timestamp);
                output_msg.set_point_stride(point_stride);
                for (int p = 0; p < feature_count; p++) {
                    auto* field_info = output_msg.add_fields();
                    field_info->set_name(feature_type[p]);
                    field_info->set_offset(feature_offset[p]);
                    field_info->set_type(foxglove::PackedElementField::FLOAT32);
                }

                std::string& buffer = *output_msg.mutable_data();

                buffer.resize(cloud_msg.point_size() * sizeof(CommonPoint));
                auto* dst = reinterpret_cast<CommonPoint*>(&buffer[0]);

                for (int i = 0; i < cloud_msg.point_size(); ++i) {
                    if (i % point_step_ == 0) {
                        const auto& p = cloud_msg.point(i);
                        dst[i].x = p.x();
                        dst[i].y = p.y();
                        dst[i].z = p.z();
                        dst[i].intensity = static_cast<float>(p.intensity());
                    }
                }

                int64_t stamp_nanoseconds = stamp_seconds * 1e9 + stamp_nanosecond;
                const auto serializedMsg = output_msg.SerializeAsString();
                serverPtr->broadcastMessage(cloud_topic_ids_[m], stamp_nanoseconds, reinterpret_cast<const uint8_t*>(serializedMsg.data()),serializedMsg.size());
            }
        }
        
    }

void CyberPerceptionViz::StartListeningToCyber()
    {
        for (const auto& topic_name : cloud_channel_m) {
            std::function<void(const std::shared_ptr<CloudMsg> &)> pointcloud_callback = std::bind(
            &CyberPerceptionViz::CloudCallback, this, std::placeholders::_1, topic_name);
            auto reader = cyber_shared_reader_->CreateReader(topic_name, pointcloud_callback);
        }

        for (const auto& channel_name : image_channel_m) {
            std::function<void(const std::shared_ptr<ImageMsg> &)> image_callback = std::bind(
            &CyberPerceptionViz::ImageCallback, this, std::placeholders::_1, channel_name);
            auto reader = cyber_shared_reader_->CreateReader(channel_name, image_callback);
        }      
    }

std::string CyberPerceptionViz::SerializeFdSet(const google::protobuf::Descriptor* toplevelDescriptor) {
        google::protobuf::FileDescriptorSet fdSet;
        std::queue<const google::protobuf::FileDescriptor*> toAdd;
        toAdd.push(toplevelDescriptor->file());
        std::unordered_set<std::string> seenDependencies;
        while (!toAdd.empty()) {
            const google::protobuf::FileDescriptor* next = toAdd.front();
            toAdd.pop();
            next->CopyTo(fdSet.add_file());
            for (int i = 0; i < next->dependency_count(); ++i) {
                const auto& dep = next->dependency(i);
                if (seenDependencies.find(dep->name()) == seenDependencies.end()) {
                    seenDependencies.insert(dep->name());
                    toAdd.push(dep);
                }
            }
        }
        return fdSet.SerializeAsString();
    }

int CyberPerceptionViz::ImageEncoding(const std::string& encoding) {
    if (encoding == "mono8")  return CV_8UC1;
    if (encoding == "mono16") return CV_16UC1;
    if (encoding == "bgr8")   return CV_8UC3;
    if (encoding == "rgb8")   return CV_8UC3;
    if (encoding == "bgra8")  return CV_8UC4;
    if (encoding == "rgba8")  return CV_8UC4;
    if (encoding == "32FC1")  return CV_32FC1;
    if (encoding == "16UC1")  return CV_16UC1;
    if (encoding == "jpeg") return 1;

    return 3;
}

} // namespace visualization
