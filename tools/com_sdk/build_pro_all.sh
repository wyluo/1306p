#!/bin/bash

COMMAND=$1
set -e

chmod 777 tools/*
chmod 777 tools/com_sdk/*
chmod 777 tools/com_sdk/cust/*

rm -rf out/*
if [[ "$COMMAND" == "gen_lib" ]];
then
rm -rf lib/bes/*
./tools/com_sdk/cust/build_pro_1306p_0013.sh gen_lib1
./tools/com_sdk/cust/build_pro_1306p_0013.sh gen_lib2
./tools/com_sdk/cust/build_pro_1502p_0012.sh best1502p gen_lib headset
./tools/com_sdk/cust/build_pro_1502p_0014.sh gen_lib1
./tools/com_sdk/cust/build_pro_1502p_0014.sh gen_lib2
./tools/com_sdk/cust/build_pro_1502p_0017.sh gen_lib debug
./tools/com_sdk/cust/build_pro_1502p_0017.sh gen_lib release
./tools/com_sdk/cust/build_pro_1502p_0018.sh gen_lib ldac_on
./tools/com_sdk/cust/build_pro_1502p_0018.sh gen_lib ldac_off
fi
./tools/com_sdk/build_cust_cmd.sh best1306p $COMMAND
./tools/com_sdk/build_cust_cmd.sh best1502x $COMMAND
./tools/com_sdk/build_cust_cmd.sh best1502p $COMMAND
./tools/com_sdk/build_cust_cmd.sh best1503 $COMMAND
./tools/com_sdk/build_cust_cmd.sh best1503p $COMMAND
./tools/com_sdk/build_cust_cmd.sh best1307ph $COMMAND
./tools/com_sdk/build_cust_cmd.sh best1307p $COMMAND
./tools/com_sdk/build_cust_cmd.sh best1505 $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0001.sh $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0002.sh best1306p $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0003.sh $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0004.sh $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0006.sh best1306p $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0007.sh $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0008.sh $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0010.sh best1306p $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0011.sh best1306p $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0012.sh $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0013.sh $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0014.sh $COMMAND
./tools/com_sdk/cust/build_pro_1306p_0015.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0001.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0002.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0003.sh $COMMAND
# ./tools/com_sdk/cust/build_pro_1307p_0005.sh $COMMAND //ignore
./tools/com_sdk/cust/build_pro_1307p_0006.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0007.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0008.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0009.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0010.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0011.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307p_0014.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307ph_0001.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307ph_0002.sh $COMMAND
# ./tools/com_sdk/cust/build_pro_1307ph_0003.sh $COMMAND //ignore
./tools/com_sdk/cust/build_pro_1307ph_0004.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307ph_0005.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307ph_0006.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307ph_0008.sh $COMMAND
./tools/com_sdk/cust/build_pro_1307ph_0009.sh $COMMAND
# ./tools/com_sdk/cust/build_pro_1502p_0001.sh $COMMAND //ignore
./tools/com_sdk/cust/build_pro_1502p_0002.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0003.sh best1502p $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0004.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0005.sh best1502p $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0006.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0007.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0008.sh best1502p $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0009.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0010.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0012.sh best1502p " " headset
./tools/com_sdk/cust/build_pro_1502p_0014.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0015.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0016.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0017.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0018.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0019.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0020.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0021.sh best1502p $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0022.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502p_0023.sh $COMMAND
./tools/com_sdk/cust/build_pro_1502x_0001.sh best1502x $COMMAND
./tools/com_sdk/cust/build_pro_1505_0001.sh $COMMAND
./tools/com_sdk/cust/build_pro_1505_0002.sh $COMMAND

