 /*文件  source.cpp
 * 简介  激光雷达接口驱动模块，用于接收激光雷达数据信息并解析发送给上层模块使用
 * 作者  张金洋
 * 日期  2023-10-21 13：30：55
 * 版本  0.1
 * 版权  中兵智能AT150
 * 邮件  zjybuaa14@163.com
 * 修改说明 :初版
 */

#pragma once
#include "lidar_point_cloud_msg.hpp"
#include "rs_driver/msg/packet.hpp"
#include "yaml_reader.hpp"
namespace robosense
{
namespace lidar
{

class DestinationPointCloud
{
public:
  typedef std::shared_ptr<DestinationPointCloud> Ptr;

  virtual void init(const YAML::Node& config){}
  virtual void start() {}
  virtual void stop() {}
  virtual void sendPointCloud(const LidarPointCloudMsg& msg) = 0;
  virtual ~DestinationPointCloud() = default;
};

class DestinationPacket
{
public:
  typedef std::shared_ptr<DestinationPacket> Ptr;

  virtual void init(const YAML::Node& config){}
  virtual void start() {}
  virtual void stop() {}
  virtual void sendPacket(const Packet& msg) = 0;
  virtual ~DestinationPacket() = default;
};

enum SourceType
{
  MSG_FROM_LIDAR = 1,
  MSG_FROM_ROS_PACKET = 2,
  MSG_FROM_PCAP = 3,
  MSG_FROM_PROTO_PACKET = 4,
  MSG_FROM_PROTO_POINTCLOUD = 5
};

class Source
{
public:
  typedef std::shared_ptr<Source> Ptr;

  virtual void init(const YAML::Node& config) {}
  virtual void start() {}
  virtual void stop() {}
  virtual void regPointCloudCallback(DestinationPointCloud::Ptr dst);
  virtual void regPacketCallback(DestinationPacket::Ptr dst);
  virtual ~Source() = default;
  Source(SourceType src_type);

protected:

  void sendPacket(const Packet& msg);
  void sendPointCloud(std::shared_ptr<LidarPointCloudMsg> msg);

  SourceType src_type_;
  std::vector<DestinationPointCloud::Ptr> pc_cb_vec_;
  std::vector<DestinationPacket::Ptr> pkt_cb_vec_;
};

inline Source::Source(SourceType src_type)
  : src_type_(src_type)
{
}

inline void Source::regPacketCallback(DestinationPacket::Ptr dst)
{
  pkt_cb_vec_.emplace_back(dst);
}

inline void Source::regPointCloudCallback(DestinationPointCloud::Ptr dst)
{
  pc_cb_vec_.emplace_back(dst);
}

inline void Source::sendPacket(const Packet& msg)
{
  for (auto iter : pkt_cb_vec_)
  {
    iter->sendPacket(msg);
  }
}

inline void Source::sendPointCloud(std::shared_ptr<LidarPointCloudMsg> msg)
{
  for (auto iter : pc_cb_vec_)
  {
    iter->sendPointCloud(*msg);
  }
}


}  // namespace lidar
}  // namespace robosense
