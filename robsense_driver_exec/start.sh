#!/usr/bin/env sh

#dos2unix Config.yaml
export CM_CONFIG_FILE_PATH=./etc/
export RT_DDS_URI=./etc/dds.xml
export LD_LIBRARY_PATH=/opt/usr/root/lib64/:./lib:$LD_LIBRARY_PATH

#if [ ! -d "etc" ];then
    #cp -r /opt/platform/mdc_platform/manual_service/adsfi/lidar_det_base/etc ./
#fi
chmod +x ./bin/lidar_driver_host
pmupload ./bin/lidar_driver_host --allocGroup=default_dm
