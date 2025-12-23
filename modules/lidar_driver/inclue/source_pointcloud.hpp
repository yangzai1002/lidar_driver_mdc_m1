/**
 * 文件  source_pointcloud_ros.cpp
 * 简介  激光雷达接口驱动模块，用于接收激光雷达数据信息并解析发送给上层模块使用
 * 作者  张金洋
 * 日期  2023-10-21 13：30：55
 * 版本  0.1
 * 版权  中兵智能AT150
 * 邮件  zjybuaa14@163.com
 * 修改说明 :初版
 */
#pragma once
#include <publisher.h>
//#include "RslidarDriverExecutable/executable.h"
#include "ara/log/logging.h"
#include "adsfi/adb/include/core/types.h"
#include "source.hpp"

using namespace mdc::visual;

#include "rs_driver/utility/sync_queue.hpp"

#include "lidar_point_cloud_msg.hpp"
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include "pcie/pcie_task.h"
#include "utils/system_utils.h"
//#include <pcl_conversions/pcl_conversions.h>
#include <pcl/PCLPointCloud2.h>
#include <pcl/conversions.h>

//#include <ros/ros.h>
//#include <sensor_msgs/PointCloud2.h>
//#include "sensor_msgs/point_cloud2_iterator.h"


const int HOST_TO_MINI_SIZE = 4194304;    // 4MB改为1M
const int MINI_TO_HOST_SIZE = 12582912;   // 12MB

namespace robosense
{
namespace lidar
{
	struct PointXYZI
	{
	  float x;
	  float y;
	  float z;
	  float intensity;
	};

//	inline sensor_msgs::PointCloud2 toRosMsg(const LidarPointCloudMsg& rs_msg, const std::string& frame_id, bool send_by_rows)
//	{
//	  sensor_msgs::PointCloud2 ros_msg;
//
//	  int fields = 4;
//	#ifdef POINT_TYPE_XYZIRT
//	  fields = 6;
//	#endif
//	  ros_msg.fields.clear();
//	  ros_msg.fields.reserve(fields);
//
//	  if (send_by_rows)
//	  {
//	    ros_msg.width = rs_msg.width;
//	    ros_msg.height = rs_msg.height;
//	  }
//	  else
//	  {
//	    ros_msg.width = rs_msg.height; // exchange width and height to be compatible with pcl::PointCloud<>
//	    ros_msg.height = rs_msg.width;
//	  }
//
//	  int offset = 0;
//	  offset = addPointField(ros_msg, "x", 1, sensor_msgs::PointField::FLOAT32, offset);
//	  offset = addPointField(ros_msg, "y", 1, sensor_msgs::PointField::FLOAT32, offset);
//	  offset = addPointField(ros_msg, "z", 1, sensor_msgs::PointField::FLOAT32, offset);
//	  offset = addPointField(ros_msg, "intensity", 1, sensor_msgs::PointField::FLOAT32, offset);
//	#ifdef POINT_TYPE_XYZIRT
//	  offset = addPointField(ros_msg, "ring", 1, sensor_msgs::PointField::UINT16, offset);
//	  offset = addPointField(ros_msg, "timestamp", 1, sensor_msgs::PointField::FLOAT64, offset);
//	#endif
//
//	#if 0
//	  std::cout << "off:" << offset << std::endl;
//	#endif
//
//	  ros_msg.point_step = offset;
//	  ros_msg.row_step = ros_msg.width * ros_msg.point_step;
//	  ros_msg.is_dense = rs_msg.is_dense;
//	  ros_msg.data.resize(ros_msg.point_step * ros_msg.width * ros_msg.height);
//
//	  sensor_msgs::PointCloud2Iterator<float> iter_x_(ros_msg, "x");
//	  sensor_msgs::PointCloud2Iterator<float> iter_y_(ros_msg, "y");
//	  sensor_msgs::PointCloud2Iterator<float> iter_z_(ros_msg, "z");
//	  sensor_msgs::PointCloud2Iterator<float> iter_intensity_(ros_msg, "intensity");
//	#ifdef POINT_TYPE_XYZIRT
//	  sensor_msgs::PointCloud2Iterator<uint16_t> iter_ring_(ros_msg, "ring");
//	  sensor_msgs::PointCloud2Iterator<double> iter_timestamp_(ros_msg, "timestamp");
//	#endif
//
//	  if (send_by_rows)
//	  {
//	    for (size_t i = 0; i < rs_msg.height; i++)
//	    {
//	      for (size_t j = 0; j < rs_msg.width; j++)
//	      {
//	        const LidarPointCloudMsg::PointT& point = rs_msg.points[i + j * rs_msg.height];
//
//	        *iter_x_ = point.x;
//	        *iter_y_ = point.y;
//	        *iter_z_ = point.z;
//	        *iter_intensity_ = point.intensity;
//
//	        ++iter_x_;
//	        ++iter_y_;
//	        ++iter_z_;
//	        ++iter_intensity_;
//
//	#ifdef POINT_TYPE_XYZIRT
//	        *iter_ring_ = point.ring;
//	        *iter_timestamp_ = point.timestamp;
//
//	        ++iter_ring_;
//	        ++iter_timestamp_;
//	#endif
//	      }
//	    }
//	  }
//	  else
//	  {
//	    for (size_t i = 0; i < rs_msg.points.size(); i++)
//	    {
//	      const LidarPointCloudMsg::PointT& point = rs_msg.points[i];
//
//	      *iter_x_ = point.x;
//	      *iter_y_ = point.y;
//	      *iter_z_ = point.z;
//	      *iter_intensity_ = point.intensity;
//
//	      ++iter_x_;
//	      ++iter_y_;;
//	      ++iter_z_;
//	      ++iter_intensity_;
//
//	#ifdef POINT_TYPE_XYZIRT
//	      *iter_ring_ = point.ring;
//	      *iter_timestamp_ = point.timestamp;
//
//	      ++iter_ring_;
//	      ++iter_timestamp_;
//	#endif
//	    }
//	  }
//
//	  ros_msg.header.seq = rs_msg.seq;
//	  ros_msg.header.stamp = ros_msg.header.stamp.fromSec(rs_msg.timestamp);
//	  ros_msg.header.frame_id = "base_link"; //frame_id;
//
//	  return ros_msg;
//	}

	class DestinationPointCloudRos : public DestinationPointCloud
	{
		public:
			  virtual void init(const YAML::Node& config);
			  virtual void sendPointCloud(const LidarPointCloudMsg& msg);
			  virtual ~DestinationPointCloudRos() = default;
			  void sendToMvizProcess(const LidarPointCloudMsg& msg);
			  //send to nvidia AGX xavier for pointpillar
			  void sendToRvizProcess(const LidarPointCloudMsg& msg);

			  void start();
			  void stop();
			  void SendCloudPointToSlam();
			  SyncQueue<LidarPointCloudMsg>& GetSyncQueueLidarMsg();
			  std::string GetLidarName();
			  const LidarPointCloudMsg GetNewestMsg();
//			  void toPointCloud2Msg(const LidarPointCloudMsg& rs_msg, const std::string& frame_id, bool send_by_rows_, sensor_msgs::PointCloud2& ros_msg);
			  pcl::PCLPointCloud2 toPointCloud2(const LidarPointCloudMsg& msg);
			  void Send(void* sendBuffer );
			  bool GetSendEvent();

		private:
			  SyncQueue<LidarPointCloudMsg> stuffed_cloud_queue_;
			  std::thread cloud_handle_thread_;
			  bool to_exit_process_ =false;
			  bool use_mini3;

              // for ros
			//  std::shared_ptr<ros::NodeHandle> nh_;
			 // ros::Publisher pub_;
			  std::string frame_id_;
			  bool send_by_rows_ = false;

			  // for mviz
			  mdc::visual::Publisher pcPointXYZIPub;
			  //std::shared_ptr<ara::rslidar::skeleton::RslidarServiceInterfaceSkeleton> skeleton_host;
			  bool sendMdcEvent;
			  std::string lidar_name;
			  LidarPointCloudMsg newestMsg;
			  std::mutex LidarMsgMuetx;
			  bool RecvNewMsg = false;
	};
}
}
