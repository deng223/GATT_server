# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "D:/ESP_IDF/442/Espressif/frameworks/esp-idf-v4.4.2/components/bootloader/subproject"
  "D:/dgh/dgh/study/gatt_server/build/bootloader"
  "D:/dgh/dgh/study/gatt_server/build/bootloader-prefix"
  "D:/dgh/dgh/study/gatt_server/build/bootloader-prefix/tmp"
  "D:/dgh/dgh/study/gatt_server/build/bootloader-prefix/src/bootloader-stamp"
  "D:/dgh/dgh/study/gatt_server/build/bootloader-prefix/src"
  "D:/dgh/dgh/study/gatt_server/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/dgh/dgh/study/gatt_server/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
