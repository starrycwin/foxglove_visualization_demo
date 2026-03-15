#!/bin/bash
export TANWAY_LOG_LEVEL=1
ROOT_PATH=""

function module_run() {
    echo "############### modules running. ################"
    export LD_LIBRARY_PATH=$ROOT_PATH/lib:$LD_LIBRARY_PATH

    cd $ROOT_PATH
    ./bin/cyber_perception_viz_node
}

function env_check() {
    echo "############### envirnmental libs update. ################"
    if [ -f "$ROOT_PATH/module_launch.sh" ]; then
        THIRDLIBS_ENV=$(grep '^THIRDLIBS_ENV=' $ROOT_PATH/module_launch.sh | cut -d'=' -f2- | tr -d '"')
        CYBER_ENV=$(grep '^CYBER_ENV=' $ROOT_PATH/module_launch.sh | cut -d'=' -f2- | tr -d '"')
        if [ -f "$THIRDLIBS_ENV" ]; then
            source "$THIRDLIBS_ENV"
        fi
        if [ -f "$CYBER_ENV" ]; then
            source "$CYBER_ENV"
        fi
    fi 
}


function path_update() {
    echo "############### path_update. ################"
    SCRIPT_PATH=$( cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
    CURRENT_DIR=$SCRIPT_PATH

    while [ "$CURRENT_DIR" != "/" ]; do
        if [ -d "$CURRENT_DIR/config" ] || [ -d "$CURRENT_DIR/scripts" ]; then
           ROOT_PATH=$CURRENT_DIR
           break
        fi
        CURRENT_DIR=$(dirname "$CURRENT_DIR")
    done

    if [ -z "$ROOT_PATH" ]; then
        ROOT_PATH=$SCRIPT_PATH
    fi
}

function main() {
    echo "############### Run Tanway RoadSide Perception. ################"
    path_update
    env_check
    module_run
}

main $@