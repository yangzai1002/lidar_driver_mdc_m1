/*********************************************************************************************************************
Copyright (c) 2020 RoboSense
All rights reserved

By downloading, copying, installing or using the software you agree to this license. If you do not agree to this
license, do not download, install, copy or use the software.

License Agreement
For RoboSense LiDAR SDK Library
(3-clause BSD License)

Redistribution and use in source and binary forms, with or without modification, are permitted provided that the
following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following
disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following
disclaimer in the documentation and/or other materials provided with the distribution.

3. Neither the names of the RoboSense, nor Suteng Innovation Technology, nor the names of other contributors may be used
to endorse or promote products derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*********************************************************************************************************************/

#pragma once
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include "source.hpp"
#include <string.h>
#include "source_pointcloud.hpp"
namespace robosense
{
namespace lidar
{

class NodeManager
{
  public:
    ~NodeManager();
    NodeManager() = default;
    void init(const YAML::Node& config);
    void start();
    void stop();
    void SendMvizStart();
    void SendLidarMsgToMini();
    void SendLidarMsgToSlam(std::string  lidar_name);
  private:
    std::vector<Source::Ptr> sources_;
    std::vector<std::shared_ptr<DestinationPointCloudRos>> dsts_;
    void * sendBuffer;/*host 向mini发送数据*/
    bool to_exit_process_ = false;
//    std::thread cloud_handle_thread_mini;
//    std::thread cloud_handle_thread_slam;
    std::vector<std::thread> threadPool;
};

}  // namespace lidar
}  // namespace robosense

