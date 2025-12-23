#include "source_pointcloud.hpp"
#include <pcl/point_types.h>
#include <pcl/PCLPointCloud2.h>
#include <pcl/io/boost.h>
#include <pcl/compression/octree_pointcloud_compression.h>
#include <iostream>
#include <vector>
#include <sstream>
#include "point_cloud_msg.hpp"
namespace robosense
{
namespace lidar
{
SyncQueue<LidarPointCloudMsg>& DestinationPointCloudRos::GetSyncQueueLidarMsg(){return stuffed_cloud_queue_;}
std::string DestinationPointCloudRos::GetLidarName(){return lidar_name;}
bool DestinationPointCloudRos::GetSendEvent( ){return sendMdcEvent;}
void DestinationPointCloudRos::init(const YAML::Node& config)
{
	yamlRead<std::string>(config["ros"],"ros_frame_id", lidar_name, "rslidar1");
	yamlRead<std::string>(config["ros"],"ros_frame_id", frame_id_,  "rslidar");
	yamlRead<bool>(config["ros"],"sendEvent", sendMdcEvent,  true);
	//using namespace ara::com;
	//using namespace ara::core;
	//using Skeleton = ara::rslidar::skeleton::RslidarServiceInterfaceSkeleton;
	//use_mini3 = use_mini3_;
//	if( lidar_name == "rslidar3")
//	{
//		skeleton_host = std::make_shared<Skeleton>(ara::core::InstanceSpecifier("RslidarDriverExecutable/RslidarServer/rslidar3ServerPPortPrototype"),
//									MethodCallProcessingMode::kEvent);
//	}else {
//		if(sendMdcEvent)
//		{
//			if(lidar_name == "rslidar1")
//			{
//			skeleton_host = std::make_shared<Skeleton>(ara::core::InstanceSpecifier("RslidarDriverExecutable/RslidarServer/rslidar1ServerPPortPrototype"),
//												MethodCallProcessingMode::kEvent);
//			}else if(lidar_name == "rslidar2")
//			{
//				skeleton_host = std::make_shared<Skeleton>(ara::core::InstanceSpecifier("RslidarDriverExecutable/RslidarServer/rslidar2ServerPPortPrototype"),
//																				MethodCallProcessingMode::kEvent);
//			}
//			else if(lidar_name == "rslidar4")
//			{
//				skeleton_host = std::make_shared<Skeleton>(ara::core::InstanceSpecifier("RslidarDriverExecutable/RslidarServer/rslidar4ServerPPortPrototype"),
//																								MethodCallProcessingMode::kEvent);
//			}else {
//				;
//			}
//		}
//	}

	// ros
	//nh_ = std::unique_ptr<ros::NodeHandle>(new ros::NodeHandle());
//	pub_ = nh_->advertise<sensor_msgs::PointCloud2>(ara::core::String("lidar_XYZI_")+ ara::core::String(lidar_name), 20);

	// mviz
    pcPointXYZIPub  = mdc::visual::Publisher::Advertise<mdc::visual::PointCloud2>(ara::core::String("lidar_XYZI_") + ara::core::String(lidar_name));
}

void DestinationPointCloudRos::start()
{
//	if( lidar_name == "rslidar3")
//	{
//		skeleton_host->OfferService();
//  }else
//  {
//	  if(sendMdcEvent)
//	  {
//		  skeleton_host->OfferService();
//	  }
//  }
}


void DestinationPointCloudRos::stop()
{
//  if( lidar_name == "rslidar3")
//  {
//	  skeleton_host->StopOfferService();
//  }else
//  {
//	  if(sendMdcEvent)
//	 {
//		  skeleton_host->StopOfferService();
//	 }
//  }
}
const LidarPointCloudMsg DestinationPointCloudRos::GetNewestMsg()
{
  return newestMsg;
}
void DestinationPointCloudRos::sendToMvizProcess(const LidarPointCloudMsg& msg)
{
  //要填充的数据
  mdc::visual::PointCloud<mdc::visual::PointXYZI>  pcPointXYZIData {};
  pcPointXYZIData.header.frameId = "base_link";
  //遍历每一个点
  pcPointXYZIData.header.stamp.sec = (uint32_t)floor(msg.timestamp);
  pcPointXYZIData.header.stamp.nsec = (uint32_t)round((msg.timestamp - pcPointXYZIData.header.stamp.sec) * 1e9);
  //pcPointXYZIData.header.stamp = msg.timestamp;
  for (auto it = msg.points.begin(); it != msg.points.end(); it++)
  {
    mdc::visual::PointXYZI p(it->x, it->y, it->z, (int)it->intensity);
    pcPointXYZIData.points.push_back(p);
  }

  RS_INFO << "*******pcPointXYZIPub: "  << msg.points.size() << RS_REND;

  //
  pcPointXYZIData.isDense = false;
  pcPointXYZIPub.Publish(pcPointXYZIData);
}
void DestinationPointCloudRos::SendCloudPointToSlam()
{
	  std::unique_lock<std::mutex> lockread(LidarMsgMuetx);
	  LidarPointCloudMsg msg = newestMsg;
	  if(!RecvNewMsg )
	  {
		  return;
	  }
	 lockread.unlock();
	  if(msg.points.empty())
	  {
		return;
	  }
//	  auto lidarPointCloud = skeleton_host->rslidarEvent.Allocate();
//	  lidarPointCloud->header.stamp.sec = (uint32_t)floor(msg.timestamp);
//	  lidarPointCloud->header.stamp.nsec = (uint32_t)round((msg.timestamp -  lidarPointCloud->header.stamp.sec) * 1e9);
//	  lidarPointCloud->header.frame_id = "rslidar";
//	  lidarPointCloud->isDense = msg.is_dense;
//	  lidarPointCloud->height = msg.height;
//	  lidarPointCloud->width = msg.width;
//	  for(auto point:msg.points)
//	  {
//		ara::rslidar::Point point_;
//		point_.x = point.x;
//		point_.y = point.y;
//		point_.z = point.z;
//		point_.ring = point.ring;
//		point_.intensity = point.intensity;
//		point_.time = point.timestamp;
//		lidarPointCloud->points.push_back(point_);
//		}
//	  skeleton_host->rslidarEvent.Send(std::move(lidarPointCloud));
	  std::cout << lidar_name<<" send event data"<<std::endl;
	  std::unique_lock<std::mutex> lockread1(LidarMsgMuetx);
	  RecvNewMsg = false;
	  lockread1.unlock();
}

void DestinationPointCloudRos::sendPointCloud(const LidarPointCloudMsg& msg)
{
	  //newestMsg = msg;
	  //RecvNewMsg = true;
	  sendToMvizProcess(msg);

	  //send pc for ros
//	  sensor_msgs::PointCloud2 ros_msg;
	  //toPointCloud2Msg(newestMsg, frame_id_, send_by_rows_, ros_msg);
//	  pub_.publish(ros_msg);
//	  pub_.publish(toRosMsg(newestMsg, frame_id_, send_by_rows_));

}

//void DestinationPointCloudRos::toPointCloud2Msg(const LidarPointCloudMsg& rs_msg, const std::string& frame_id,
//											    bool send_by_rows_, sensor_msgs::PointCloud2& ros_msg)
//{
////	sensor_msgs::PointCloud2 ros_msg;
//
//  int fields = 4;
//#ifdef POINT_TYPE_XYZIRT
//  fields = 6;
//#endif
//  ros_msg.fields.clear();
//  ros_msg.fields.reserve(fields);
//
//  if (send_by_rows_)
//  {
//    ros_msg.width  = rs_msg.width;
//    ros_msg.height = rs_msg.height;
//  } else {
//    ros_msg.width  = rs_msg.height; // exchange width and height to be compatible with pcl::PointCloud<>
//    ros_msg.height = rs_msg.width;
//  }
//
//  int offset = 0;
//  offset = addPointField(ros_msg, "x", 1, sensor_msgs::PointField::FLOAT32, offset);
//  offset = addPointField(ros_msg, "y", 1, sensor_msgs::PointField::FLOAT32, offset);
//  offset = addPointField(ros_msg, "z", 1, sensor_msgs::PointField::FLOAT32, offset);
//  offset = addPointField(ros_msg, "intensity", 1, sensor_msgs::PointField::UINT16, offset);
//
//#ifdef POINT_TYPE_XYZIRT
//  offset = addPointField(ros_msg, "ring", 1, sensor_msgs::PointField::UINT16, offset);
//  offset = addPointField(ros_msg, "timestamp", 1, sensor_msgs::PointField::UINT32, offset);
//#endif
//
//#if 0
//  std::cout << "off:" << offset << std::endl;
//#endif
//
//  ros_msg.point_step = offset;
//  ros_msg.row_step = ros_msg.width * ros_msg.point_step;
//  ros_msg.is_dense = rs_msg.is_dense;
//  ros_msg.data.resize(ros_msg.point_step * ros_msg.width * ros_msg.height);
//
//  sensor_msgs::PointCloud2Iterator<float> iter_x_(ros_msg, "x");
//  sensor_msgs::PointCloud2Iterator<float> iter_y_(ros_msg, "y");
//  sensor_msgs::PointCloud2Iterator<float> iter_z_(ros_msg, "z");
//  sensor_msgs::PointCloud2Iterator<float> iter_intensity_(ros_msg, "intensity");
//
//#ifdef POINT_TYPE_XYZIRT
//  sensor_msgs::PointCloud2Iterator<uint16_t>  iter_ring_(ros_msg, "ring");
//  sensor_msgs::PointCloud2Iterator<double>    iter_timestamp_(ros_msg, "timestamp");
//#endif
//
//  double first_point_time = 0.0;
//  if(rs_msg.points.size() >0)
//	  first_point_time = rs_msg.points[0].timestamp;
//
//  if (send_by_rows_)
//  {
//    for (size_t i = 0; i < rs_msg.height; i++)
//    {
//      for (size_t j = 0; j < rs_msg.width; j++)
//      {
//        const LidarPointCloudMsg::PointT& point = rs_msg.points[i + j * rs_msg.height];
//
//#ifdef POINT_TYPE_XYZIRT
//        *iter_ring_ = point.ring;
//        if(point.timestamp-first_point_time >0.0)
//        {
//        	*iter_timestamp_ = (point.timestamp-first_point_time)*1000000;/*us*/
//        } else {
//			continue;
//		}
//        //std::cout <<"iter_timestamp_"<<*iter_timestamp_<<std::endl;
//		++iter_ring_;
//		++iter_timestamp_;
//#endif
//
//        *iter_x_ = point.x;
//        *iter_y_ = point.y;
//        *iter_z_ = point.z;
//        *iter_intensity_ = point.intensity;
//
//        ++iter_x_;
//        ++iter_y_;
//        ++iter_z_;
//        ++iter_intensity_;
//      }
//    }
//  }else {
//    for (size_t i = 0; i < rs_msg.points.size(); i++)
//    {
//      const LidarPointCloudMsg::PointT& point = rs_msg.points[i];
//
//      *iter_x_ = point.x;
//      *iter_y_ = point.y;
//      *iter_z_ = point.z;
//      *iter_intensity_ = point.intensity;
//
//      ++iter_x_;
//      ++iter_y_;;
//      ++iter_z_;
//      ++iter_intensity_;
//
//#ifdef POINT_TYPE_XYZIRT
//      *iter_ring_ = point.ring;
//      *iter_timestamp_ = point.timestamp;
//      ++iter_ring_;
//      ++iter_timestamp_;
//#endif
//
//    }
//  }
//
//  ros_msg.header.seq = rs_msg.seq;
//  ros_msg.header.stamp.sec  = (uint32_t)floor(rs_msg.timestamp);
//  ros_msg.header.stamp.nsec = (uint32_t)round((rs_msg.timestamp - ros_msg.header.stamp.sec) * 1e9);
//  ros_msg.header.frame_id = frame_id;
//
//}


pcl::PCLPointCloud2 DestinationPointCloudRos::toPointCloud2(const LidarPointCloudMsg& msg)
{
  pcl::PCLPointCloud2 cloud_msg;
  pcl::PointCloud<pcl::PointXYZ> pointCloud;
  //遍历每一个点
  for (auto it = msg.points.begin(); it != msg.points.end(); it++)
  {
    pcl::PointXYZ p(it->x, it->y, it->z);
    pointCloud.points.push_back(p);
  }
  //
  pointCloud.is_dense = false;
  pcl::toPCLPointCloud2(pointCloud, cloud_msg);
  cloud_msg.header.frame_id = "lidar";
  return cloud_msg;
}

void DestinationPointCloudRos::Send(void* sendBuffer )
{
    std::unique_lock<std::mutex> lockread(LidarMsgMuetx);
    LidarPointCloudMsg msg = newestMsg;
    lockread.unlock();
    timeval startTime, endTime;
    gettimeofday(&startTime, nullptr);
    if(msg.points.size() <= 0)
    {
      return;
    }
    memset(sendBuffer, 0x00,HOST_TO_MINI_SIZE);
    u_char * tempPtr = (u_char *)sendBuffer;
    if( lidar_name == "rslidar1" )
    {
      uint32_t lidar_num = 1;
      memcpy(tempPtr,&lidar_num,sizeof(uint32_t));
    }else if( lidar_name == "rslidar2") {
      uint32_t lidar_num = 2;
      memcpy(tempPtr,&lidar_num,sizeof(uint32_t));
    } else if( lidar_name == "rslidar3"){
      uint32_t lidar_num = 3;
      memcpy(tempPtr,&lidar_num,sizeof(uint32_t));
    } else if (lidar_name == "rslidar4") {
      uint32_t lidar_num = 4;
      memcpy(tempPtr,&lidar_num,sizeof(uint32_t));
    }else {
      std::cout <<"lidarnum error"<<std::endl;
      return ;
    }
    tempPtr += sizeof(uint32_t);
    memcpy(tempPtr,&msg.timestamp,sizeof(double));
    tempPtr += sizeof(double);
    memcpy(tempPtr,&msg.seq,sizeof(uint32_t));
    tempPtr += sizeof(uint32_t);
    uint32_t pointSize = msg.points.size();
    memcpy(tempPtr,&pointSize,sizeof(uint32_t));
    tempPtr += sizeof(uint32_t);
    for(auto point:msg.points)
    {
     pcl::PointXYZ point_;
      point_.x = point.x;
      point_.y = point.y;
      point_.z = point.z;
      //point_.intensity = point.intensity;
      memcpy(tempPtr,&point_,sizeof(pcl::PointXYZ ));
      tempPtr +=sizeof(pcl::PointXYZ );
    }
//    if(lidar_name == "rslidar1"   )/*lidar1 和lidar3发送给mini0*/
//    {
//       Pcie::SendTask(0, sendBuffer, HOST_TO_MINI_SIZE);
//    }else if(lidar_name == "rslidar2"  )
//    {
//    	Pcie::SendTask(2, sendBuffer, HOST_TO_MINI_SIZE);/*lidar2和lidar4发送给mini2*/
//    }else if(lidar_name == "rslidar4" || lidar_name == "rslidar3")
//    {
//    	Pcie::SendTask(3, sendBuffer, HOST_TO_MINI_SIZE);/*lidar2和lidar4发送给mini2*/
//    }else
//    {
//    	;
//    }

    gettimeofday(&endTime, nullptr);
    double timeCost = (endTime.tv_sec - startTime.tv_sec) *1000 +
                      (endTime.tv_usec - startTime.tv_usec)/1000;                           // us
    std::cout << "Compute Cost : " <<timeCost<< "ms\n"<<std::endl;;  // ms
}
}  // namespace lidar
}  // namespace robosense



