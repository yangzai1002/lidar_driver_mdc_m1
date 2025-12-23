/**
 * 文件  node_manager.cpp
 * 简介  激光雷达接口驱动模块，用于接收激光雷达数据信息并解析发送给上层模块使用
 * 作者  张金洋
 * 日期  2023-10-21 13：30：55
 * 版本  0.1
 * 版权  中兵智能AT150
 * 邮件  zjybuaa14@163.com
 * 修改说明 :初版
 */
#include "lidar_driver.hpp"
#include "source_pointcloud.hpp"
#include "source_driver.hpp"
#include <ctime>
#include <sys/time.h>

namespace robosense
{
namespace lidar
{
void NodeManager::init(const YAML::Node& config)
{
  YAML::Node common_config = yamlSubNodeAbort(config, "common");
  int msg_source = 0;
  bool use_mini3 = false;
  yamlRead<int>(common_config, "msg_source", msg_source, 0);
  yamlRead<bool>(common_config,"use_mini3", use_mini3, bool(false));
  YAML::Node lidar_config = yamlSubNodeAbort(config, "lidar");
  for (uint8_t i = 0; i < 1; i++)
  {
    std::shared_ptr<Source> source;
    switch (msg_source)
    {
      case SourceType::MSG_FROM_LIDAR:  // online lidar

        RS_INFO << "------------------------------------------------------" << RS_REND;
        RS_INFO << "Receive Packets From : Online LiDAR" << RS_REND;
        RS_INFO << "Msop Port: " << lidar_config[i]["driver"]["msop_port"].as<uint16_t>() << RS_REND;
        RS_INFO << "Difop Port: " << lidar_config[i]["driver"]["difop_port"].as<uint16_t>() << RS_REND;
        RS_INFO << "------------------------------------------------------" << RS_REND;

        source = std::make_shared<SourceDriver>(SourceType::MSG_FROM_LIDAR);
        source->init(lidar_config[i]);
        break;
      case SourceType::MSG_FROM_PCAP:
    	 RS_INFO << "------------------------------------------------------" << RS_REND;
		   RS_INFO << "Receive Packets From : Pcap" << RS_REND;
		   RS_INFO << "Msop Port: " << lidar_config[i]["driver"]["msop_port"].as<uint16_t>() << RS_REND;
		   RS_INFO << "Difop Port: " << lidar_config[i]["driver"]["difop_port"].as<uint16_t>() << RS_REND;
		   RS_INFO << "------------------------------------------------------" << RS_REND;
		 source = std::make_shared<SourceDriver>(SourceType::MSG_FROM_PCAP);
		 source->init(lidar_config[i]);
		 break;
      default:
        RS_ERROR << "Unsupported LiDAR message source:" << msg_source << "." << RS_REND;
        exit(-1);
    }
      RS_DEBUG << "------------------------------------------------------" << RS_REND;
      RS_DEBUG << "Send PointCloud To : ROS" << RS_REND;
      RS_DEBUG << "PointCloud Topic: " << lidar_config[i]["ros"]["ros_send_point_cloud_topic"].as<std::string>()
               << RS_REND;
      RS_DEBUG << "------------------------------------------------------" << RS_REND;
     std::shared_ptr<DestinationPointCloudRos> dst = std::make_shared<DestinationPointCloudRos>();
     dst->init(lidar_config[i]);
     source->regPointCloudCallback(dst);
     dsts_.emplace_back(dst);
     sources_.emplace_back(source);
  }
//  sendBuffer = malloc(HOST_TO_MINI_SIZE);
//  if (sendBuffer == nullptr)
//	{
//	  std::cout << "[PCIe-Trans]:preparing sendBuffer failed. exit." << std::endl;
//	  return;
//  }
}

void NodeManager::SendLidarMsgToMini()
{
//  while(!to_exit_process_)
//  {
//    for(auto& iter :dsts_)
//    {
//      if (iter != nullptr)
//      {
//         iter->Send(sendBuffer);
//         std::this_thread::sleep_for(std::chrono::milliseconds(2));
//      }
//    }
//   std::this_thread::sleep_for(std::chrono::milliseconds(30));
//  }
} 
void NodeManager::SendLidarMsgToSlam(std::string  lidar_name)
{
	while(!to_exit_process_)
	{
	    for(auto& iter :dsts_)
	    {
	      if (iter != nullptr)
	      {
	    	  if(iter->GetLidarName() == lidar_name)
			  {
				iter->SendCloudPointToSlam();
			  }
	      }
	    }
	  std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}
}
void NodeManager::start()
{
//  cloud_handle_thread_mini = std::thread(std::bind(&NodeManager::SendLidarMsgToMini,this));
//  cloud_handle_thread_slam = std::thread(std::bind(&NodeManager::SendLidarMsgToSlam,  "rslidar3",this));
//  threadPool.emplace_back(&NodeManager::SendLidarMsgToMini, this);
//  for(auto& iter :dsts_)
//  {
//      if (iter != nullptr)
//  	 {
//    	  if(iter->GetLidarName() == "rslidar3")
//    	  {
//    		  threadPool.emplace_back(&NodeManager::SendLidarMsgToSlam,this, "rslidar3");
//    	  }else
//    	  {
//    		  if(iter->GetSendEvent())
//    		  {
//    		   		std::string lidar_name = iter->GetLidarName();
//    		   		 threadPool.emplace_back(&NodeManager::SendLidarMsgToSlam ,this,lidar_name);
//    		   	}
//    	  }
//  	 }
//  }
  for (auto& iter : sources_)
  {
    if (iter != nullptr)
    {
      iter->start();
    }
  }
//  for(auto& iter :dsts_)
//  {
//    if (iter != nullptr)
//	 {
//	   iter->start();
//	 }
//  }
}

void NodeManager::stop()
{
  to_exit_process_ = true;
//  cloud_handle_thread_mini.join();
//  cloud_handle_thread_slam.join();
  for (auto& t : threadPool) {
        if (t.joinable()) {
            t.join();
        }
    }
  for (auto& iter : sources_)
  {
    if (iter != nullptr)
    {
      iter->stop();
    }
  }
  for(auto& iter :dsts_)
  {
    if (iter != nullptr)
    {
      iter->stop();
    }
  }
}

NodeManager::~NodeManager()
{
  //stop();
}

}  // namespace lidar
}  // namespace robosense
