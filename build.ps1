cmake -S . -B build-simulator -G Ninja `
     -DBOARD=simulator `
     -DCMAKE_C_COMPILER=gcc `
     -DCMAKE_BUILD_TYPE=Debug `
     -DCMAKE_PREFIX_PATH=C:/SDK/Npcap `
     -DPCAP_INCLUDE_DIR:PATH=C:/SDK/Npcap/Include `
     -DPCAP_LIBRARY:FILEPATH=C:/SDK/Npcap/Lib/x64/wpcap.lib `
     -Wno-deprecated


cmake --build build-simulator --target clean
cmake --build build-simulator
#cmake --build build-simulator --clean-first

.\build-simulator\firmware.exe

