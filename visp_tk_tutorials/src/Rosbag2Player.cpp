#include <visp_tk_tutorials/Rosbag2Player.hpp>

namespace visp_tk_tutorials
{

#ifdef ENABLE_VISP_NAMESPACE
using namespace VISP_NAMESPACE_NAME;
#endif

Rosbag2Player::Rosbag2Player(const rclcpp::NodeOptions &options)
  : rclcpp::Node("rosbag2_player", options)
{
//////////////////////////////////////////////////////////////////////
  //                        ROS2 PARAMETERS                           //
  //////////////////////////////////////////////////////////////////////
  auto rosbag_path_param = rclcpp::Parameter();
  auto rosbag_path_desc = rcl_interfaces::msg::ParameterDescriptor { };
  rosbag_path_desc.description = "Path to the rosbag file. package:// will be replaced by the path to the share folder of the corresponding package.";
  this->declare_parameter("rosbag_path", "", rosbag_path_desc);
  this->get_parameter("rosbag_path", rosbag_path_param);
  m_path = visp_common::path::path_retriever(rosbag_path_param.as_string());
  RCLCPP_INFO(this->get_logger(), "m_path = %s", m_path.c_str());
  if ((!rosbag_path_param.as_string().empty()) && m_path.empty()) {
    RCLCPP_ERROR(get_logger(), "The package given as %s parameter is not known. Did you source the corresponding workspace?", rosbag_path_param.get_name().c_str());
  }

  // // ---- Parameters related to the services ----

  // // ---- Parameters related to the publishers / subscribers ----
  auto rgb_camera_topic_name_desc = rcl_interfaces::msg::ParameterDescriptor { };
  rgb_camera_topic_name_desc.description = "Name of the color camera topic.";
  this->declare_parameter("rgb_camera_info_topic_name", "", rgb_camera_topic_name_desc);
  this->get_parameter("rgb_camera_info_topic_name", m_rgb_camera_info_topic_name);

  auto rgb_image_topic_name_desc = rcl_interfaces::msg::ParameterDescriptor { };
  rgb_image_topic_name_desc.description = "Name of the color image topic.";
  this->declare_parameter("rgb_image_topic_name", "", rgb_image_topic_name_desc);
  this->get_parameter("rgb_image_topic_name", m_rgb_stream_name);

  // // ---- Parameters changes handling ----

  //////////////////////////////////////////////////////////////////////
  //                        ROS2 SERVICES                             //
  //////////////////////////////////////////////////////////////////////

  //////////////////////////////////////////////////////////////////////
  //                        ROS2 PUB/SUB                              //
  //////////////////////////////////////////////////////////////////////

  // ---- Subscribing to the different topics


  // ---- Publishing on different topics
  // NB: We do not create the publisher of the image streams and camera info because we might want to check that everything is working fine first

  //////////////////////////////////////////////////////////////////////
  //                        ROS2 TIMERS                               //
  //////////////////////////////////////////////////////////////////////
  // Adding a periodic callback for the servoing
  this->m_timer = this->create_wall_timer(
    std::chrono::milliseconds(30),
    std::bind(&Rosbag2Player::periodic_publication, this));

  // In a container, nobody calls init(): call it here. Calling the virtual methods is safe since the most derived
  // object is fully constructed. An exception is reported by the container as a failure to load the component.
  if (!init()) {
    throw std::runtime_error("Rosbag2Player initialization failed");
  }
}

bool Rosbag2Player::init()
{
  rosbag2_storage::StorageOptions storage_options;
  storage_options.uri = m_path;
  m_reader = rosbag2_transport::ReaderWriterFactory::make_reader(storage_options);
  m_reader->open(storage_options);

  if (m_rgb_camera_info_topic_name.as_string().empty()) {
    RCLCPP_ERROR(this->get_logger(), "'%s' has not been set !", m_rgb_camera_info_topic_name.get_name().c_str());
    return false;
  }
  if (m_rgb_stream_name.as_string().empty()) {
    RCLCPP_ERROR(this->get_logger(), "'%s' has not been set !", m_rgb_stream_name.get_name().c_str());
    return false;
  }

  // The images (640x480 RGBA, about 1.2 MB each) are fragmented by DDS: with best_effort, an image is dropped as soon as
  // one of its fragments is lost, and only a few depth images per second were received. With reliable, the lost
  // fragments are sent again. A reliable publisher is still compatible with best_effort subscribers.
  auto qos_images_pub = rclcpp::QoS(rclcpp::KeepLast(5)).reliable().durability_volatile();

  m_rgb_cam_info_pub = this->create_publisher<sensor_msgs::msg::CameraInfo>(m_rgb_camera_info_topic_name.as_string(), qos_images_pub);
  m_rgb_img_pub = this->create_publisher<sensor_msgs::msg::Image>(m_rgb_stream_name.as_string(), qos_images_pub);
  return true;
}

void Rosbag2Player::periodic_publication()
{
  static unsigned int frame_id = 0;
  static const std::string camera_info_topic_name = m_rgb_camera_info_topic_name.as_string();
  static const std::string rgb_stream_topic_name = m_rgb_stream_name.as_string();
  static bool has_camera_info = false;
  bool read_camera_info = false;
  bool has_frame = false;
  // Updating headers
  if (frame_id == 0) {
    read_camera_info = true;
    ++frame_id;
  }

  while ((m_reader->has_next()) && ((!has_camera_info) || (!has_frame))) {
    rosbag2_storage::SerializedBagMessageSharedPtr msg = m_reader->read_next();

    if ((msg->topic_name == camera_info_topic_name) && read_camera_info) {
      rclcpp::SerializedMessage serialized_msg(*msg->serialized_data);
      m_serialization_cam.deserialize_message(&serialized_msg, &m_cam_info);
      has_camera_info = true;
    }
    else if (msg->topic_name == rgb_stream_topic_name) {
      rclcpp::SerializedMessage serialized_msg(*msg->serialized_data);
      m_serialization_frame.deserialize_message(&serialized_msg, &m_rgb_frame);
      has_frame = true;
    }
  }

  std_msgs::msg::Header header;
  header.stamp = this->now();
  header.frame_id = "rgbd_camera";
  m_cam_info.header = header;
  m_rgb_frame.header = header;

  // Publishing data
  m_rgb_cam_info_pub->publish(m_cam_info);
  m_rgb_img_pub->publish(m_rgb_frame);
}
}

#include <rclcpp_components/register_node_macro.hpp>
RCLCPP_COMPONENTS_REGISTER_NODE(visp_tk_tutorials::Rosbag2Player)
