<#
cmake -S . -B build-simulator -G Ninja `
     -DBOARD=simulator `
     -DCMAKE_C_COMPILER=gcc `
     -DCMAKE_BUILD_TYPE=Debug `
     -DCMAKE_PREFIX_PATH=C:/SDK/Npcap `
     -DPCAP_INCLUDE_DIR:PATH=C:/SDK/Npcap/Include `
     -DPCAP_LIBRARY:FILEPATH=C:/SDK/Npcap/Lib/x64/wpcap.lib `
     -Wno-deprecated
#>
#確認 SDL2.dll 是否存在
Test-Path C:\msys64\ucrt64\bin\SDL2.dll

#暫時加入 PATH
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"

cmake -S . -B build-simulator `
     -G Ninja `
     -DBOARD=simulator `
     -DCMAKE_PREFIX_PATH=C:/SDK/Npcap `
     -DPCAP_INCLUDE_DIR:PATH=C:/SDK/Npcap/Include `
     -DPCAP_LIBRARY:FILEPATH=C:/SDK/Npcap/Lib/x64/wpcap.lib `
     -DENABLE_GUI=ON `
     -DENABLE_GUI_DEMOS_EXT=ON `
     -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64

cmake -S . -B build-simulator `
     -G Ninja `
     -DBOARD=simulator `
     -DCMAKE_PREFIX_PATH=C:/SDK/Npcap `
     -DPCAP_INCLUDE_DIR:PATH=C:/SDK/Npcap/Include `
     -DPCAP_LIBRARY:FILEPATH=C:/SDK/Npcap/Lib/x64/wpcap.lib `
     -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64

cmake --build build-simulator --target clean
cmake --build build-simulator --parallel 8
#cmake --build build-simulator --clean-first
.\build-simulator\firmware.exe
.\build-simulator\firmware.exe

Copy-Item C:\msys64\ucrt64\bin\SDL3.dll `
    .\build-simulator\ -Force