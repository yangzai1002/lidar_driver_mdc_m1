
#include <csignal>
#include "core/core.h"
#include <signal.h>
#include <publisher.h>
#include "lidar_driver.hpp"
#include "rs_driver/api/lidar_driver.hpp"
#include "rs_driver/macro/version.hpp"
#include "rs_driver/macro/version.hpp"

//#include <ros/ros.h>


using namespace robosense::lidar;
static void sigHandler(int sig)
{
  RS_MSG << "RoboSense-LiDAR-Driver is stopping....." << RS_REND;
}
using namespace mdc::visual;
bool mvizConnect()
{
// 在程序入口处初始化viz_lib本地资源, 向上位机发起连接
   bool result = mdc::visual::Connect();

   if (result) {
	   RS_INFO <<  "The MViz server address is parsed and the visualization client is created successfully." << RS_REND;
   } else {
	   RS_ERROR <<  "Failed to parse the MViz server address, or a visualization client has been created." << RS_REND;
       return false;
   }

   return true;
}

//断开连接
bool mvizDisconnect()
{
	// 在程序退出前调用mdc::visual::Close()接口释放viz_lib占用的资源和断开与上位机之间的连接
	bool result =  mdc::visual::Close();

	if (result) {
		RS_INFO <<  "The MViz server address is parsed and the visualization client is close successfully." << RS_REND;
	} else {
	    RS_ERROR <<  "Failed to parse the MViz server address, or a visualization client has been created." << RS_REND;
	    return false;
	}
	return true;
}
namespace {
sig_atomic_t g_stopFlag = 0;
void INTSigHandler(int32_t num)
{
    g_stopFlag = 1;
    std::cout << "  Signal Interactive attention" << num << "received." << std::endl;
}
}

int main(int argc, char** argv)
{
  signal(SIGINT, INTSigHandler); ///< bind ctrl+c signal with the sigHandler function
 // InitLogging("occ", "occ_interface", LogLevel::kVerbose, LogMode::kConsole | LogMode::kRemote);
  RS_TITLE << "********************************************************" << RS_REND;
  RS_TITLE << "**********                                    **********" << RS_REND;
  RS_TITLE << "**********    RSLidar_SDK Version: v" << RSLIDAR_VERSION_MAJOR
    << "." << RSLIDAR_VERSION_MINOR
    << "." << RSLIDAR_VERSION_PATCH << "     **********" << RS_REND;
  RS_TITLE << "**********                                    **********" << RS_REND;
  RS_TITLE << "********************************************************" << RS_REND;


  // added for ros communication
  //ros::init(argc, argv, "lidar_driver");

  mvizConnect();
  std::string config_path = (std::string)PROJECT_PATH;
  config_path = "config/config.yaml";

  YAML::Node config;
  try{
    config = YAML::LoadFile(config_path);
  }catch (...){
    RS_ERROR << "The format of config file " << config_path
      << " is wrong. Please check (e.g. indentation)." << RS_REND;
    return -1;
  }
  std::shared_ptr<NodeManager> demo_ptr = std::make_shared<NodeManager>();
  demo_ptr->init(config);
  demo_ptr->start();
  RS_MSG << "RoboSense-LiDAR-Driver is running....." << RS_REND;
  while (!g_stopFlag)
  {
	  std::this_thread::sleep_for(std::chrono::microseconds(1));
  }
  demo_ptr->stop();
  //ros::shutdown();
  mvizDisconnect();
  return 0;
}

