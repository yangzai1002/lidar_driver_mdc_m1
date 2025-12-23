/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2021. All rights reserved.
 * Description: MDC pcie_trans库 发送与接收调用流程头文件
 * Create: 2021-06-08
 */

#ifndef PCIE_TASK_H
#define PCIE_TASK_H
namespace Pcie
{
void SendTask(const int channelId, const void *sendData, const int sendSize);

void ReceivceTask(const int channelId, const void *receiveData);
}

#endif
