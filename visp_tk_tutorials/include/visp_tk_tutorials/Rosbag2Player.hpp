/*
 * Copyright (C) 2026 by Inria. All rights reserved.
 *
 * This software is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 * See the file LICENSE.txt at the root directory of this source
 * distribution for additional information about the GNU GPL.
 *
 * For using this software that can not be combined with the GNU
 * GPL, or if you have questions regarding the use of this file,
 * please contact Inria at visp@inria.fr
 *
 * This software was developed at:
 * Inria centre at Rennes University
 * Campus Universitaire de Beaulieu
 * 35042 Rennes Cedex
 * France
 *
 * This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
 * WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */

#ifndef ROSBAG2_PLAYER_HPP
#define ROSBAG2_PLAYER_HPP

#include <rclcpp/rclcpp.hpp>
#include <rclcpp/serialization.hpp>
#include <rosbag2_transport/reader_writer_factory.hpp>
#include <sensor_msgs/msg/camera_info.hpp>
#include <sensor_msgs/msg/image.hpp>

#include <visp_common/path_retriever.hpp>

namespace visp_tk_tutorials
{

class Rosbag2Player : public rclcpp::Node
{
public:

  Rosbag2Player(const rclcpp::NodeOptions &options);

  bool init();

private:
  void periodic_publication();

  std::string m_path;
  rclcpp::Parameter m_rgb_camera_info_topic_name;
  rclcpp::Parameter m_rgb_stream_name;

  sensor_msgs::msg::CameraInfo m_cam_info;
  sensor_msgs::msg::Image m_rgb_frame;

  rclcpp::Serialization<sensor_msgs::msg::CameraInfo> m_serialization_cam;
  rclcpp::Serialization<sensor_msgs::msg::Image> m_serialization_frame;
  std::unique_ptr<rosbag2_cpp::Reader> m_reader;

  rclcpp::Publisher<sensor_msgs::msg::CameraInfo>::SharedPtr m_rgb_cam_info_pub; //!< RGB camera parameters publisher
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr m_rgb_img_pub; //!< RGB camera parameters publisher

  rclcpp::TimerBase::SharedPtr m_timer;
};
}

#endif
