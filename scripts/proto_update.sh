#/bin/bash
script_path=$(dirname "$(readlink -f "$0")")
root_path=${script_path}/../ # define absolute path
proto_type=.proto
proto_type_extend=.proto3
module_name=protocol

RED='\033[0;31m' # define red color
GREEN='\e[0;32m' # define green color
BLUE='\033[0;34m' # define blue color
BOLD='\033[1m' # define bold font type
NONE='\033[0m' # define reset to default type, close all properties
BLACK='\033[30m'  # define black color

function RemovalProto() {

    find ${root_path}/${module_name} -name "*.pb.cc" -type f | while read proto_src; do
        dir_path=$(dirname "$proto_src")
        base_name=$(basename "$proto_src" .pb.cc)
        
        if [ -f "$dir_path/$base_name.proto" ] || [ -f "$dir_path/$base_name.proto3" ] || [ -f "$dir_path/$base_name" ]; then
            rm -f "$proto_src"
        fi
    done

    find ${root_path}/${module_name} -name "*.pb.h" -type f | while read proto_header; do
        dir_path=$(dirname "$proto_header")
        base_name=$(basename "$proto_header" .pb.h)
        
        if [ -f "$dir_path/$base_name.proto" ] || [ -f "$dir_path/$base_name.proto3" ] || [ -f "$dir_path/$base_name" ]; then
            rm -f "$proto_header"
        fi
    done

    echo -e "${RED}Warning${NONE}: remove proto files!!!"

}

function ProtoReGeneration() {
    
    RemovalProto
    proto_generate $root_path/${module_name}
    echo -e "${GREEN}regenerate all required proto files${NONE}"
}


function proto_generate(){
    for file in `ls $1`
    do
        if [ -d $1"/"$file ]
        then
            proto_generate $1"/"$file
        else
            if [[ "$file" == *"$proto_type" ]] || [[ "$file" == *"$proto_type_extend" ]];then
                root_filename=$1"/"$file
                file_path=${root_filename%/*}
                rel_file=${root_filename#*${module_name}/}
                echo -e "${BLUE} $file_path ${NONE} ${GREEN} $rel_file ${NONE}"
                protoc --proto_path=$root_path --proto_path=$file_path --cpp_out=$root_path ${module_name}/$rel_file
            fi
        fi
    done
}


function print_usage() {

    echo -e "\n${RED}Usage${NONE}:
    ${BOLD}bash modules_update.sh${NONE} [OPTION]"

    echo -e "\n${RED}Options${NONE}:
    ${BLUE}proto_del${NONE}: remove files generated from proto
    ${BLUE}proto_gen${NONE}: remove existing pb file and generate new pb type files
    "
}

function main() {

    local cmd=$1
    shift

    case $cmd in
        proto_del)
            RemovalProto
            ;;
        proto_gen)
            ProtoReGeneration
            ;;
        *)
            print_usage
            ;;
    esac
}

main $@