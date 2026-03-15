#/bin/bash
set -e

CURRENT_PATH=$(cd $(dirname $0) && pwd)
INSTALL_PREFIX="/work/share/thirdparty/export_libs/"
SOURCE_PATH="/work/share/thirdparty/source_libs"
ARCH=$(uname -m)

function download() {
    URL=$1
    LIB_NAME=$2
    DOWNLOAD_PATH="$SOURCE_PATH/$LIB_NAME/"
    if [ -e $DOWNLOAD_PATH ]
    then
        echo ""
    else
        echo "############### Install $LIB_NAME $URL ################"
        git clone $URL "$DOWNLOAD_PATH"
    fi
}

function init() {
    echo "############### Init. ################"
    if [ -e $INSTALL_PREFIX ]
    then
        echo ""
    else
        mkdir -p $INSTALL_PREFIX
    fi
    chmod a+w $INSTALL_PREFIX
}

function build_setup() {
    echo "############### Build Setup. ################"
    local NAME="setup"
    # download "https://github.com/minhanghuang/setup.git" "$NAME"
    pushd "$SOURCE_PATH/$NAME/"
    mkdir -p build && cd build
    cmake -DCMAKE_INSTALL_PREFIX=$INSTALL_PREFIX -DBUILD_SHARED_LIBS=ON ..
    make install -j$(nproc)
    popd
}

function build_nlohmann_json() {
    echo "############### Build Nlohmann Json. ################"
    local NAME="nlohmann_json"
    # download "git@github.com:nlohmann/json.git" "$NAME"
    pushd "$SOURCE_PATH/$NAME/"
    mkdir -p build && cd build
    cmake -DCMAKE_INSTALL_PREFIX=$INSTALL_PREFIX -DBUILD_SHARED_LIBS=ON ..
    make install -j$(nproc)
    popd
}

function build_boost() {
    echo "############### Build Boost Library. ################"
    local NAME="boost" ## version 1.65.1 or 1.71.1
    # download "git@github.com:boostorg/boost.git" "$NAME"
    pushd "$SOURCE_PATH/$NAME/"
    ./bootstrap.sh --prefix=$INSTALL_PREFIX/
    ./b2
    ./b2 install
    popd
}

function build_fastdds() {
    echo "############### Build Fast-DDS. ################"

    local INSTALL_PATH="$SOURCE_PATH"
    if [[ "${ARCH}" == "x86_64" ]]; then
        PKG_NAME="fast-rtps-1.5.0-1.prebuilt.x86_64.tar.gz"
    elif [ "$ARCH" == "aarch64" ]; then
        PKG_NAME="fast-rtps-1.5.0-1.prebuilt.aarch64.tar.gz"
    else
        echo "not support $ARCH"
    fi
    pushd $INSTALL_PATH
    tar -zxf ${PKG_NAME}
    cp -r fast-rtps-1.5.0-1/* ../install
    cp -r fast-rtps-1.5.0-1/* $INSTALL_PREFIX
    rm -rf fast-rtps-1.5.0-1
    popd
}

function build_cyberrt() {
    echo "############### Build CyberRT. ################"
    local NAME="CyberRT"
    source $INSTALL_PREFIX/setup.bash
    pushd "$SOURCE_PATH/$NAME/"
    mkdir -p build && cd build
    cmake -DCMAKE_INSTALL_PREFIX=$INSTALL_PREFIX -DBUILD_SHARED_LIBS=ON ..
    make install -j$(nproc)
    popd
    source $INSTALL_PREFIX/cyber_setup.bash
}

function build_gfamily() {
    echo "############### Build Google Libs. ################"
#   download "https://github.com/gflags/gflags.git" "gflags"
#   download "https://github.com/google/glog.git" "glog"
#   download "https://github.com/google/googletest.git" "googletest"
#   download "https://github.com/protocolbuffers/protobuf.git" "protobuf"

    # gflags
    pushd "$SOURCE_PATH/gflags/"
    git checkout v2.2.0
    mkdir -p build && cd build
    CXXFLAGS="-fPIC" cmake -DCMAKE_INSTALL_PREFIX=$INSTALL_PREFIX -DBUILD_SHARED_LIBS=ON ..
    make install -j$(nproc)
    popd

    # glog
    pushd "$SOURCE_PATH/glog/"
    git checkout v0.4.0
    mkdir -p build && cd build
    CXXFLAGS="-fPIC" cmake -DCMAKE_INSTALL_PREFIX=$INSTALL_PREFIX -DBUILD_SHARED_LIBS=ON ..
        echo "not support $ARCH"
    fi
    make install -j$(nproc)
    popd
    
    # googletest
    pushd "$SOURCE_PATH/googletest/"
    git checkout release-1.10.0
    mkdir -p build && cd build
    CXXFLAGS="-fPIC" cmake -DCMAKE_CXX_FLAGS="-w" -DCMAKE_INSTALL_PREFIX=$INSTALL_PREFIX -DBUILD_SHARED_LIBS=ON ..
    make install -j$(nproc)
    popd

    # protobuf
    pushd "$SOURCE_PATH/protobuf/"
    cd cmake && mkdir -p build && cd build
    cmake -Dprotobuf_BUILD_SHARED_LIBS=ON -Dprotobuf_BUILD_TESTS=OFF -DCMAKE_INSTALL_PREFIX=$INSTALL_PREFIX ..
    make install -j$(nproc)
    popd
}

function main() {
    echo "############### Install Tanway Third Party Libs. ################"
    init
    build_setup
    build_nlohmann_json
    build_gfamily
    build_fastdds
    # build_boost
    build_cyberrt
    return
}

## Eigen3 Install
## PCL Install
## Flann Install