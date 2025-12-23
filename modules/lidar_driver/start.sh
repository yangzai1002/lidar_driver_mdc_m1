#!/usr/bin/env bash

export LD_LIBRARY_PATH=/opt/platform/mdc_platform/lib:./lib:$LD_LIBRARY_PATH
export CM_CONFIG_FILE_PATH=./etc/
export RT_DDS_URI=./etc/dds.xml
if [ ! -d "etc" ];then
    cp -r /opt/platform/mdc_platform/manual_service/adsfi/lidar_det_base/etc ./
fi
chmod +x bin/$1
./bin/$1

