BUILD_DIR="build"

if [ ! -d  $BUILD_DIR ]; then
    mkdir $BUILD_DIR
fi

clear && cd $BUILD_DIR && cmake .. && make && ./prog && rm prog
cd - 1>/dev/null